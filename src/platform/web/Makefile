PROJECT_ROOT := ../../..
SHORT_NAME := TM3
FULL_NAME := Twisted Metal 3
WEB_EXCLUDE_FILES := SCUS_942.49 orig/SCUS_942.49 DATA/SCUS_942.49 DATA/MOVIE_R.MOD
# keep native pointers outside the guest RAM mirror range
APP_LINK_FLAGS := --emit-symbol-map -sGLOBAL_BASE=8388608 -sSTACK_SIZE=524288
APP_DEFINES := -DXPORT_NATIVE_GPU_CD -D_CRT_SECURE_NO_WARNINGS -DFULL_NAME='"Twisted Metal 3"' -DWND_TITLE='"Twisted Metal 3 (xport)"' -DWND_WIDTH=960 -DWND_HEIGHT=720 -DFIELD_RATE=60
USE_NET := 1
APP_SOURCES := $(PROJECT_ROOT)/src/online.c $(PROJECT_ROOT)/src/online_game.c \
	$(PROJECT_ROOT)/src/ai_recovery.c \
	$(PROJECT_ROOT)/src/assets.c \
	$(PROJECT_ROOT)/src/camera.c \
	$(PROJECT_ROOT)/src/chassis.c \
	$(PROJECT_ROOT)/src/controls.c \
	$(PROJECT_ROOT)/src/driving.c \
	$(PROJECT_ROOT)/src/driving_ai.c \
	$(PROJECT_ROOT)/src/effects.c \
	$(PROJECT_ROOT)/src/fire.c \
	$(PROJECT_ROOT)/src/frame.c \
	$(PROJECT_ROOT)/src/hd.c \
	$(PROJECT_ROOT)/src/game.c \
	$(PROJECT_ROOT)/src/geometry.c \
	$(PROJECT_ROOT)/src/heap.c \
	$(PROJECT_ROOT)/src/hud.c \
	$(PROJECT_ROOT)/src/impact.c \
	$(PROJECT_ROOT)/src/loading.c \
	$(PROJECT_ROOT)/src/match.c \
	$(PROJECT_ROOT)/src/match_flow.c \
	$(PROJECT_ROOT)/src/menu.c \
	$(PROJECT_ROOT)/src/menu_draw.c \
	$(PROJECT_ROOT)/src/menu_options.c \
	$(PROJECT_ROOT)/src/music.c \
	$(PROJECT_ROOT)/src/object.c \
	$(PROJECT_ROOT)/src/pad.c \
	$(PROJECT_ROOT)/src/passwords.c \
	$(PROJECT_ROOT)/src/pause.c \
	$(PROJECT_ROOT)/src/pickup.c \
	$(PROJECT_ROOT)/src/projectile.c \
	$(PROJECT_ROOT)/src/sdk_bindings.c \
	$(PROJECT_ROOT)/src/serial.c \
	$(PROJECT_ROOT)/src/settings.c \
	$(PROJECT_ROOT)/src/sound.c \
	$(PROJECT_ROOT)/src/sound_mix.c \
	$(PROJECT_ROOT)/src/surface.c \
	$(PROJECT_ROOT)/src/sweet_tooth_projectile.c \
	$(PROJECT_ROOT)/src/vehicle_collision.c \
	$(PROJECT_ROOT)/src/vehicle_model.c \
	$(PROJECT_ROOT)/src/weapon.c \
	$(PROJECT_ROOT)/src/weapon_effects.c \
	$(PROJECT_ROOT)/src/world.c \
	$(PROJECT_ROOT)/src/world_collision.c \
	$(PROJECT_ROOT)/src/world_props.c \
	$(PROJECT_ROOT)/src/world_sectors.c

include ../../../../xport/src/platform/web/Makefile
