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

# ---- dossiers de sortie ----
set(DIST_APP_DIR "${CMAKE_SOURCE_DIR}/dist/app")
set(DIST_CLI_DIR "${CMAKE_SOURCE_DIR}/dist/cli")

foreach(CONFIG DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG} "${DIST_APP_DIR}")
endforeach()
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${DIST_APP_DIR}")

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

# ---- sources communes (core) ----
set(CORE_SOURCES
    src/core/http.cpp
    src/core/storage.cpp
    src/core/domain.cpp
    src/core/sitemap.cpp
    src/core/search.cpp
    src/core/scraper.cpp
    src/core/downloader.cpp
    src/core/pdf_builder.cpp
    src/core/pipeline.cpp
    src/core/platform.cpp
    src/core/task.cpp
    src/core/utils.cpp
    src/core/update.cpp
)

# ---- sources APP (GUI) ----
file(GLOB_RECURSE GUI_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/app/*.cpp"
)

if(NOT GUI_SOURCES)
    message(FATAL_ERROR "Aucune source GUI trouvee dans ${CMAKE_SOURCE_DIR}/src/app")
endif()

set(APP_SOURCES
    ${GUI_SOURCES}
    ${CORE_SOURCES}
)

# ---- sources CLI ----
set(CLI_SOURCES
    src/cli/main.cpp
    src/cli/c_help.cpp
    src/cli/c_domain.cpp
    src/cli/c_sitemap.cpp
    src/cli/c_search.cpp
    src/cli/c_chapter.cpp
    src/cli/c_download.cpp
    src/cli/c_storage.cpp
    src/cli/c_update.cpp
    ${CORE_SOURCES}
)

# ---- Icones Windows ----

# APP
set(APP_RC "${CMAKE_SOURCE_DIR}/resources/app.rc")
set(APP_ICON "${CMAKE_SOURCE_DIR}/resources/app.ico")

if(EXISTS "${APP_RC}" AND EXISTS "${APP_ICON}")
    set_source_files_properties("${APP_RC}" PROPERTIES
        OBJECT_DEPENDS "${APP_ICON}"
        COMPILE_OPTIONS "--include-dir=${CMAKE_SOURCE_DIR}/resources"
    )
    list(APPEND APP_SOURCES "${APP_RC}")
else()
    message(STATUS "Pas d'icone APP : exe sans icone.")
endif()

# ---- Icone Windows CLI ----
set(CLI_RC "${CMAKE_SOURCE_DIR}/resources/cli.rc")
set(CLI_ICON "${CMAKE_SOURCE_DIR}/resources/cli.ico")

if(EXISTS "${CLI_RC}" AND EXISTS "${CLI_ICON}")
    set_source_files_properties("${CLI_RC}" PROPERTIES
        OBJECT_DEPENDS "${CLI_ICON}"
        COMPILE_OPTIONS "--include-dir=${CMAKE_SOURCE_DIR}/resources"
    )
    list(APPEND CLI_SOURCES "${CLI_RC}")
else()
    message(STATUS "Pas d'icone CLI : exe sans icone.")
endif()

# ---- cibles ----
add_executable(MangaCV2 ${APP_SOURCES})
add_executable(mangacv2-cli ${CLI_SOURCES})

set_target_properties(MangaCV2 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${DIST_APP_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${DIST_APP_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${DIST_APP_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${DIST_APP_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${DIST_APP_DIR}"
)

set_target_properties(mangacv2-cli PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${DIST_CLI_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${DIST_CLI_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${DIST_CLI_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${DIST_CLI_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${DIST_CLI_DIR}"
)

if(HPDF_FOUND)
    set(HPDF_TARGET PkgConfig::HPDF)
else()
    set(HPDF_TARGET "${HPDF_LIBRARY}")
endif()

if(STATIC_LINK)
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

    set(STATIC_PKG_CFLAGS_LIST "")
    if(STATIC_PKG_CFLAGS)
        separate_arguments(STATIC_PKG_CFLAGS_LIST NATIVE_COMMAND "${STATIC_PKG_CFLAGS}")
    endif()

    set(STATIC_PKG_LIBS_LIST "")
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
endif()

function(configure_common_target TARGET_NAME)
    target_include_directories(${TARGET_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/include")
    target_compile_definitions(${TARGET_NAME} PRIVATE UNICODE _UNICODE)
    target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra $<$<CONFIG:Release>:-O2>)

    if(NOT HPDF_FOUND)
        target_include_directories(${TARGET_NAME} PRIVATE "${HPDF_INCLUDE_DIR}")
    endif()

    if(STATIC_LINK)
        if(STATIC_PKG_CFLAGS_LIST)
            target_compile_options(${TARGET_NAME} PRIVATE ${STATIC_PKG_CFLAGS_LIST})
        endif()
        target_compile_definitions(${TARGET_NAME} PRIVATE CURL_STATICLIB)
        target_link_libraries(${TARGET_NAME} PRIVATE
            ${STATIC_PKG_LIBS_LIST}
            ${STATIC_HPDF_LIBS_LIST}
            ${HPDF_TARGET}
        )
        target_link_options(${TARGET_NAME} PRIVATE -static -static-libgcc -static-libstdc++)
    else()
        target_link_libraries(${TARGET_NAME} PRIVATE
            PkgConfig::SDL2_TTF PkgConfig::SDL2 PkgConfig::CURL ${HPDF_TARGET}
        )
    endif()

    target_link_libraries(${TARGET_NAME} PRIVATE ole32 shell32 shlwapi uuid comdlg32)
endfunction()

configure_common_target(MangaCV2)
configure_common_target(mangacv2-cli)

# Specifique GUI : SDL_MAIN_HANDLED et aucune fenetre console
target_compile_definitions(MangaCV2 PRIVATE SDL_MAIN_HANDLED)
target_link_options(MangaCV2 PRIVATE -mwindows)

# Specifique CLI : application console standard (-mconsole)
target_link_options(mangacv2-cli PRIVATE -mconsole)

# Copie libhpdf.dll si necessaire pour chaque cible
if(STATIC_LINK AND NOT HPDF_STATIC_FOUND)
    get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    set(HPDF_DLL "${MINGW_BIN_DIR}/libhpdf.dll")
    if(EXISTS "${HPDF_DLL}")
        add_custom_command(TARGET MangaCV2 POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${HPDF_DLL}"
                "${DIST_APP_DIR}/libhpdf.dll"
        )
        add_custom_command(TARGET mangacv2-cli POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${HPDF_DLL}"
                "${DIST_CLI_DIR}/libhpdf.dll"
        )
    endif()
endif()

file(MAKE_DIRECTORY "${DIST_APP_DIR}/data/font")
file(MAKE_DIRECTORY "${DIST_CLI_DIR}")

message(STATUS "Sortie GUI : ${DIST_APP_DIR}/MangaCV2.exe (STATIC_LINK=${STATIC_LINK})")
message(STATUS "Sortie CLI : ${DIST_CLI_DIR}/mangacv2-cli.exe (STATIC_LINK=${STATIC_LINK})")