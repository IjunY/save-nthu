OUT := game
CC := g++

CXXFLAGS := -Wall -std=c++17 -O2 -MMD -MP
SOURCE := $(wildcard src/*.cpp src/*/*.cpp)
# Objects all go into build/, so every .cpp file needs a unique name.
OBJ_DEBUG := $(patsubst %.cpp, build/debug-%.o, $(notdir $(SOURCE)))
OBJ_RELEASE := $(patsubst %.cpp, build/release-%.o, $(notdir $(SOURCE)))
vpath %.cpp $(sort $(dir $(SOURCE)))

ifeq ($(OS), Windows_NT) # Windows OS
	ALLEGRO_PATH ?= ../allegro
	export Path := ../MinGW/bin;$(Path)

	ALLEGRO_CFLAGS := -I$(ALLEGRO_PATH)/include
	ALLEGRO_LIBS_RELEASE := $(ALLEGRO_PATH)/lib/liballegro_monolith.dll.a
	ALLEGRO_LIBS_DEBUG := $(ALLEGRO_PATH)/lib/liballegro_monolith-debug.dll.a

	CLEAN := rmdir /S /Q build & del $(OUT).exe
else # Mac OS / Linux
	ALLEGRO_LIB_PATH ?= /usr/local/lib
	ALLEGRO_PKGCONFIG_PATH ?= /usr/local/lib/pkgconfig
	export PKG_CONFIG_PATH := $(ALLEGRO_PKGCONFIG_PATH):$(PKG_CONFIG_PATH)

	ALLEGRO_LIBRARIES := allegro-5 allegro_image-5 allegro_font-5 allegro_ttf-5 allegro_primitives-5 allegro_audio-5 allegro_acodec-5
	ALLEGRO_CFLAGS := $(shell PKG_CONFIG_PATH="$(PKG_CONFIG_PATH)" pkg-config --cflags $(ALLEGRO_LIBRARIES))
	ALLEGRO_LIBS_RELEASE := $(shell PKG_CONFIG_PATH="$(PKG_CONFIG_PATH)" pkg-config --libs $(ALLEGRO_LIBRARIES)) -Wl,-rpath,$(ALLEGRO_LIB_PATH)
	ALLEGRO_LIBS_DEBUG := $(ALLEGRO_LIBS_RELEASE)

	CLEAN := rm -rf build $(OUT)
endif

debug: $(OBJ_DEBUG)
	$(CC) -o $(OUT) $^ $(ALLEGRO_LIBS_DEBUG)

release: $(OBJ_RELEASE)
	$(CC) -o $(OUT) $^ $(ALLEGRO_LIBS_RELEASE)

build/debug-%.o: %.cpp | build
	$(CC) -c -g $(CXXFLAGS) $(ALLEGRO_CFLAGS) -D DEBUG -o $@ $<

build/release-%.o: %.cpp | build
	$(CC) -c $(CXXFLAGS) $(ALLEGRO_CFLAGS) -o $@ $<

build:
	mkdir build

clean:
	$(CLEAN)

.PHONY: debug release clean

-include $(OBJ_DEBUG:.o=.d) $(OBJ_RELEASE:.o=.d)
