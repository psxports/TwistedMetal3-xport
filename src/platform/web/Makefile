PROJECT_ROOT := ../../..
SHORT_NAME := TM3
FULL_NAME := Twisted Metal 3
WEB_PACKAGER_FLAGS := --extra-file $(PROJECT_ROOT)/orig/SCUS_942.49 orig/SCUS_942.49
WEB_EXCLUDE_FILES := DATA/MOVIE_R.MOD
# keep native pointers outside the guest RAM mirror range
APP_LINK_FLAGS := --emit-symbol-map -sGLOBAL_BASE=8388608
APP_DEFINES := -D_CRT_SECURE_NO_WARNINGS -DFULL_NAME='"Twisted Metal 3"' -DWND_TITLE='"Twisted Metal 3 (xport)"' -DWND_WIDTH=960 -DWND_HEIGHT=720 -DFIELD_RATE=60
APP_SOURCES := \
	$(PROJECT_ROOT)/src/batch_1.c \
	$(PROJECT_ROOT)/src/batch_2.c \
	$(PROJECT_ROOT)/src/batch_3.c \
	$(PROJECT_ROOT)/src/batch_4.c \
	$(PROJECT_ROOT)/src/batch_5.c \
	$(PROJECT_ROOT)/src/batch_6.c \
	$(PROJECT_ROOT)/src/batch_7.c \
	$(PROJECT_ROOT)/src/batch_8.c \
	$(PROJECT_ROOT)/src/batch_9.c \
	$(PROJECT_ROOT)/src/draft_gpu_000.c \
	$(PROJECT_ROOT)/src/draft_gpu_001.c \
	$(PROJECT_ROOT)/src/draft_gpu_002.c \
	$(PROJECT_ROOT)/src/draft_gpu_003.c \
	$(PROJECT_ROOT)/src/draft_gpu_004.c \
	$(PROJECT_ROOT)/src/draft_gpu_005.c \
	$(PROJECT_ROOT)/src/draft_gpu_006.c \
	$(PROJECT_ROOT)/src/draft_gpu_007.c \
	$(PROJECT_ROOT)/src/draft_gpu_008.c \
	$(PROJECT_ROOT)/src/draft_gpu_009.c \
	$(PROJECT_ROOT)/src/draft_gpu_010.c \
	$(PROJECT_ROOT)/src/draft_main_000.c \
	$(PROJECT_ROOT)/src/draft_main_001.c \
	$(PROJECT_ROOT)/src/draft_main_002.c \
	$(PROJECT_ROOT)/src/draft_main_003.c \
	$(PROJECT_ROOT)/src/draft_main_004.c \
	$(PROJECT_ROOT)/src/draft_main_005.c \
	$(PROJECT_ROOT)/src/draft_main_006.c \
	$(PROJECT_ROOT)/src/draft_main_007.c \
	$(PROJECT_ROOT)/src/draft_main_008.c \
	$(PROJECT_ROOT)/src/draft_main_009.c \
	$(PROJECT_ROOT)/src/draft_main_010.c \
	$(PROJECT_ROOT)/src/draft_main_011.c \
	$(PROJECT_ROOT)/src/draft_main_012.c \
	$(PROJECT_ROOT)/src/draft_main_013.c \
	$(PROJECT_ROOT)/src/draft_main_014.c \
	$(PROJECT_ROOT)/src/draft_main_015.c \
	$(PROJECT_ROOT)/src/draft_main_016.c \
	$(PROJECT_ROOT)/src/draft_main_017.c \
	$(PROJECT_ROOT)/src/draft_main_018.c \
	$(PROJECT_ROOT)/src/draft_main_019.c \
	$(PROJECT_ROOT)/src/draft_main_020.c \
	$(PROJECT_ROOT)/src/draft_main_021.c \
	$(PROJECT_ROOT)/src/draft_main_022.c \
	$(PROJECT_ROOT)/src/draft_pad_1.c \
	$(PROJECT_ROOT)/src/draft_pad_2.c \
	$(PROJECT_ROOT)/src/draft_pad_3.c \
	$(PROJECT_ROOT)/src/draft_pad_4.c \
	$(PROJECT_ROOT)/src/draft_pad_5.c \
	$(PROJECT_ROOT)/src/draft_pad_6.c \
	$(PROJECT_ROOT)/src/draft_pad_7.c \
	$(PROJECT_ROOT)/src/draft_pad_8.c \
	$(PROJECT_ROOT)/src/game_ai_callbacks.c \
	$(PROJECT_ROOT)/src/game_frame.c \
	$(PROJECT_ROOT)/src/game_camera.c \
	$(PROJECT_ROOT)/src/game_object.c \
	$(PROJECT_ROOT)/src/game_music.c \
	$(PROJECT_ROOT)/src/game_pickup.c \
	$(PROJECT_ROOT)/src/game_contacts.c \
	$(PROJECT_ROOT)/src/game_sound.c \
	$(PROJECT_ROOT)/src/game_heap.c \
	$(PROJECT_ROOT)/src/game_assets.c \
	$(PROJECT_ROOT)/src/game_world.c \
	$(PROJECT_ROOT)/src/game_settings.c \
	$(PROJECT_ROOT)/src/game_match.c \
	$(PROJECT_ROOT)/src/game_pad.c \
	$(PROJECT_ROOT)/src/game_main.c \
	$(PROJECT_ROOT)/src/game_movie.c \
	$(PROJECT_ROOT)/src/game_native_adapters.c \
	$(PROJECT_ROOT)/src/game_pickup_callbacks.c \
	$(PROJECT_ROOT)/src/game_pickup_special.c \
	$(PROJECT_ROOT)/src/game_sdk_bindings.c \
	$(PROJECT_ROOT)/src/game_serial_control.c \
	$(PROJECT_ROOT)/src/game_serial_game.c \
	$(PROJECT_ROOT)/src/game_weapon16.c

include ../../../../xport/src/platform/web/Makefile
