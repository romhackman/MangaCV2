.PHONY: all configure build static clean rebuild run run-cli help

BUILD_DIR    = build
DIST_APP_DIR = dist/app
DIST_CLI_DIR = dist/cli
CXX_PATH     = /ucrt64/bin/g++.exe

all: configure build

configure:
	cmake -S . -B $(BUILD_DIR) -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=$(CXX_PATH)

build:
	cmake --build $(BUILD_DIR) --parallel

# Un seul .exe par cible, sans DLL (necessite les bibliotheques statiques MSYS2)
static:
	cmake -S . -B $(BUILD_DIR) -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=$(CXX_PATH) -DSTATIC_LINK=ON
	cmake --build $(BUILD_DIR) --parallel

check:
	g++ --version
	cmake --version
	ninja --version
	pkg-config --modversion sdl2
	pkg-config --modversion SDL2_ttf
	pkg-config --modversion libcurl
	pkg-config --modversion libharu

clean:
	cmake -E rm -rf $(BUILD_DIR)

rebuild: clean all

run: all
	./$(DIST_APP_DIR)/MangaCV2.exe

run-cli: all
	./$(DIST_CLI_DIR)/mangacv2-cli.exe

help:
	@echo "make           configure + compile GUI (dist/app/MangaCV2.exe) et CLI (dist/cli/mangacv2-cli.exe)"
	@echo "make static    exe autonomes, sans DLL"
	@echo "make check     verifie les outils et bibliotheques"
	@echo "make run       compile et lance MangaCV2.exe"
	@echo "make run-cli   compile et lance mangacv2-cli.exe"
	@echo "make clean | rebuild | help"