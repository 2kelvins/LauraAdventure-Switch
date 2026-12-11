
.SUFFIXES:

ifeq ($(strip $(DEVKITPRO)),)
$(error DEVKITPRO is not set)
endif

include $(DEVKITPRO)/libnx/switch_rules

TARGET := LauraAdventure

CXX := $(DEVKITPRO)/devkitA64/bin/aarch64-none-elf-g++

ARCH := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE

GAME_VERSION := $(strip $(shell cat VERSION))
NRO := $(TARGET)-v$(GAME_VERSION).nro

CXXFLAGS := -DLAURA_VERSION='"$(GAME_VERSION)"' -O2 -g -Wall -std=gnu++17 \
             -fno-rtti -fno-exceptions $(ARCH) \
             -I$(PORTLIBS)/include \
             -I$(PORTLIBS)/include/SDL2 \
             -I$(LIBNX)/include

LDFLAGS := -specs=$(DEVKITPRO)/libnx/switch.specs \
           $(ARCH) \
           -L$(PORTLIBS)/lib \
           -L$(LIBNX)/lib

LIBS := -lSDL2 -lEGL -lGLESv2 -lglapi -ldrm_nouveau -lnx

.PHONY: all clean

all: $(NRO)

source/pause_assets_generated.h: Laura_Adventure_Assets_v2.zip tools/generate_pause_assets.py
	python3 tools/generate_pause_assets.py

source/complete_assets_generated.h: Laura_Adventure_Conclusao_Assets_V3.zip tools/generate_complete_assets.py
	python3 tools/generate_complete_assets.py

source/terrain_assets_generated.h: Laura_Adventure_Texturas_Fase1_V1.zip tools/generate_terrain_assets.py tools/png_pixels.py
	python3 tools/generate_terrain_assets.py

source/travel_generated.h: assets/embarque.zip tools/generate_travel_assets.py tools/png_pixels.py
	python3 tools/generate_travel_assets.py

source/dance_generated.h: assets/dance.zip tools/generate_dance_assets.py tools/png_pixels.py
	python3 tools/generate_dance_assets.py

source/marica_breeze.h source/dance_starlight.h &: tools/generate_marica_music.py
	python3 tools/generate_marica_music.py

source/trike_generated.h: assets/trike.zip tools/generate_trike_assets.py tools/png_pixels.py
	python3 tools/generate_trike_assets.py

source/sunny_cordeirinho.h: assets/sunny_cordeirinho.pcm tools/generate_sunny_music.py
	python3 tools/generate_sunny_music.py

source/jetski_generated.h: assets/jetski.zip tools/generate_jetski_assets.py tools/png_pixels.py
	python3 tools/generate_jetski_assets.py

source/hoverboard_generated.h: assets/hoverboard_crouch.png assets/hoverboard.zip tools/generate_hoverboard_assets.py tools/png_pixels.py
	python3 tools/generate_hoverboard_assets.py

source/reference_geometry.h: assets/reference/stage4-collision.json tools/trace_reference_geometry.py
	python3 tools/trace_reference_geometry.py

source/reference_map_generated.h: assets/reference/stage4-layout.png assets/reference/stage4-collision.json tools/generate_reference_map.py
	python3 tools/generate_reference_map.py

source/hover_sunrise.h: tools/generate_hover_music.py
	python3 tools/generate_hover_music.py

source/hover_sounds.h: tools/generate_hover_sounds.py
	python3 tools/generate_hover_sounds.py

main.o: source/dev_stage_menu.h source/reference_collectibles.h source/reference_enemies.h source/hover_sounds.h source/hover_sunrise.h source/reference_scene.h source/reference_motion.h source/reference_geometry.h source/reference_map_generated.h source/hoverboard_trail.h source/hoverboard_scene.h source/hoverboard_motion.h source/hoverboard_generated.h source/jetski_scene.h source/jetski_generated.h source/trike_scene.h source/trike_generated.h source/sunny_cordeirinho.h source/dance_scene.h source/dance_game.h source/dance_generated.h source/dance_starlight.h source/travel_scene.h source/travel_generated.h source/main.cpp VERSION source/level2.h source/level3.h source/mamae_frames.h source/lauras_cloud_hop.h source/pause_assets_generated.h source/complete_assets_generated.h source/terrain_assets_generated.h
	$(CXX) $(CXXFLAGS) -c source/main.cpp -o $@

$(TARGET).elf: main.o
	$(CXX) $(LDFLAGS) $< $(LIBS) -o $@

$(NRO): $(TARGET).elf
	elf2nro $< $@

clean:
	rm -f source/hover_sounds.h source/hover_sunrise.h source/reference_map_generated.h source/hoverboard_generated.h main.o $(TARGET).elf $(TARGET).nro $(TARGET)-v*.nro source/pause_assets_generated.h source/complete_assets_generated.h source/terrain_assets_generated.h source/travel_generated.h source/dance_generated.h source/marica_breeze.h source/dance_starlight.h source/trike_generated.h source/sunny_cordeirinho.h source/jetski_generated.h

