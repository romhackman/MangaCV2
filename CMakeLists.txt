cmake_minimum_required(VERSION 3.20)
project(MangaCV2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MINGW OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(FATAL_ERROR "Utilise GCC de MSYS2 UCRT64.")
endif()

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

option(STATIC_LINK "Lier statiquement les bibliotheques tierces quand possible" ON)

# ---- sortie : dist/app/MangaCV2.exe ----
set(DIST_DIR "${CMAKE_SOURCE_DIR}/dist/app")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${DIST_DIR}")
foreach(CONFIG DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG} "${DIST_DIR}")
endforeach()

# ---- bibliotheques ----
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2     REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)
pkg_check_modules(CURL     REQUIRED IMPORTED_TARGET libcurl)

# libharu : pkg-config d'abord, sinon recherche manuelle
pkg_check_modules(HPDF IMPORTED_TARGET libharu)
set(HPDF_STATIC_FOUND FALSE)
if(NOT HPDF_FOUND)
    find_path(HPDF_INCLUDE_DIR hpdf.h)
    if(STATIC_LINK)
        set(_ORIG_SUFFIXES "${CMAKE_FIND_LIBRARY_SUFFIXES}")
        set(CMAKE_FIND_LIBRARY_SUFFIXES ".a")
        find_library(HPDF_STATIC_LIB NAMES hpdf libhpdf)
        set(CMAKE_FIND_LIBRARY_SUFFIXES "${_ORIG_SUFFIXES}")
        if(HPDF_STATIC_LIB)
            set(HPDF_LIBRARY "${HPDF_STATIC_LIB}")
            set(HPDF_STATIC_FOUND TRUE)
        else()
            find_library(HPDF_LIBRARY NAMES hpdf libhpdf)
        endif()
    else()
        find_library(HPDF_LIBRARY NAMES hpdf libhpdf)
    endif()
    if(NOT HPDF_INCLUDE_DIR OR NOT HPDF_LIBRARY)
        message(FATAL_ERROR "libharu introuvable : pacman -S mingw-w64-ucrt-x86_64-libharu")
    endif()
endif()

# ---- sources ----
set(SOURCES
    # Application
    src/app/main.cpp
    src/app/app.cpp
    src/app/gfx.cpp
    src/app/platform.cpp
    src/app/task.cpp
    src/app/utils.cpp
    src/app/settings.cpp
    src/app/screens.cpp
    src/app/screen_home.cpp
    src/app/screen_search.cpp
    src/app/screen_progress.cpp

    # Core
    src/core/http.cpp
    src/core/storage.cpp
    src/core/domain.cpp
    src/core/sitemap.cpp
    src/core/search.cpp
    src/core/scraper.cpp
    src/core/downloader.cpp
    src/core/pdf_builder.cpp
    src/core/pipeline.cpp
)

# Icone Windows (facultative : resources/app.ico + resources/app.rc)
set(APP_RC "${CMAKE_SOURCE_DIR}/resources/app.rc")
if(EXISTS "${APP_RC}" AND EXISTS "${CMAKE_SOURCE_DIR}/resources/app.ico")
    set_source_files_properties("${APP_RC}" PROPERTIES OBJECT_DEPENDS "${CMAKE_SOURCE_DIR}/resources/app.ico")
    list(APPEND SOURCES "${APP_RC}")
else()
    message(STATUS "Pas d'icone (resources/app.rc ou app.ico absent) : exe sans icone.")
endif()

add_executable(MangaCV2 ${SOURCES})

target_include_directories(MangaCV2 PRIVATE "${CMAKE_SOURCE_DIR}/include")
target_compile_definitions(MangaCV2 PRIVATE SDL_MAIN_HANDLED UNICODE _UNICODE)
target_compile_options(MangaCV2 PRIVATE -Wall -Wextra $<$<CONFIG:Release>:-O2>)

if(HPDF_FOUND)
    set(HPDF_TARGET PkgConfig::HPDF)
else()
    target_include_directories(MangaCV2 PRIVATE "${HPDF_INCLUDE_DIR}")
    set(HPDF_TARGET "${HPDF_LIBRARY}")
endif()

if(STATIC_LINK)
    # Force pkg-config a resoudre les dependances transitives statiques
    set(PKG_CONFIG_EXECUTABLE "${PKG_CONFIG_EXECUTABLE}")
    execute_process(
        COMMAND "${PKG_CONFIG_EXECUTABLE}" --static --cflags sdl2 SDL2_ttf libcurl
        OUTPUT_VARIABLE STATIC_PKG_CFLAGS
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    execute_process(
        COMMAND "${PKG_CONFIG_EXECUTABLE}" --static --libs SDL2_ttf sdl2 libcurl
        OUTPUT_VARIABLE STATIC_PKG_LIBS
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )

    if(STATIC_PKG_CFLAGS)
        separate_arguments(STATIC_PKG_CFLAGS_LIST NATIVE_COMMAND "${STATIC_PKG_CFLAGS}")
        target_compile_options(MangaCV2 PRIVATE ${STATIC_PKG_CFLAGS_LIST})
    endif()

    target_compile_definitions(MangaCV2 PRIVATE CURL_STATICLIB)

    if(STATIC_PKG_LIBS)
        separate_arguments(STATIC_PKG_LIBS_LIST NATIVE_COMMAND "${STATIC_PKG_LIBS}")
    endif()

    set(STATIC_HPDF_LIBS_LIST "")
    if(HPDF_FOUND)
        execute_process(
            COMMAND "${PKG_CONFIG_EXECUTABLE}" --static --libs libharu
            OUTPUT_VARIABLE STATIC_HPDF_LIBS
            OUTPUT_STRIP_TRAILING_WHITESPACE
        )
        if(STATIC_HPDF_LIBS)
            separate_arguments(STATIC_HPDF_LIBS_LIST NATIVE_COMMAND "${STATIC_HPDF_LIBS}")
        endif()
    endif()

    target_link_libraries(MangaCV2 PRIVATE
        ${STATIC_PKG_LIBS_LIST}
        ${STATIC_HPDF_LIBS_LIST}
        ${HPDF_TARGET}
    )
    target_link_options(MangaCV2 PRIVATE -static -static-libgcc -static-libstdc++)

    # Copie libhpdf.dll dans dist/ si seule la version dynamique existe dans MSYS2
    if(NOT HPDF_STATIC_FOUND)
        get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
        set(HPDF_DLL "${MINGW_BIN_DIR}/libhpdf.dll")
        if(EXISTS "${HPDF_DLL}")
            add_custom_command(TARGET MangaCV2 POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${HPDF_DLL}"
                    "${DIST_DIR}/libhpdf.dll"
            )
        endif()
    endif()
else()
    target_link_libraries(MangaCV2 PRIVATE
        PkgConfig::SDL2_TTF PkgConfig::SDL2 PkgConfig::CURL ${HPDF_TARGET})
endif()

target_link_libraries(MangaCV2 PRIVATE ole32 shell32 shlwapi uuid comdlg32)

# Application graphique : aucune fenetre de terminal
target_link_options(MangaCV2 PRIVATE -mwindows)

file(MAKE_DIRECTORY "${DIST_DIR}/data/font")
message(STATUS "Sortie : ${DIST_DIR}/MangaCV2.exe (STATIC_LINK=${STATIC_LINK})")