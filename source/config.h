/* config.h -- How Many Dudes Switch wrapper configuration
 *
 * This software may be modified and distributed under the terms
 * of the MIT license. See the LICENSE file for details.
 */

#ifndef __CONFIG_H__
#define __CONFIG_H__

// libyoyo.so occupies roughly 51 MiB of virtual image space in build 100.0.890.
// Keep room for alignment/future builds while leaving most memory to the runner.
#define SO_HEAP_RESERVE_MB 128

// This runner statically carries its C++ runtime; only libyoyo.so is loaded.
#define SO_NAME "libyoyo.so"
#define APK_NAME "game.apk"

// Loose game assets (the APK's assets/ folder), served via the fake AAssetManager.
#define ASSETS_DIR "assets"

#define CONFIG_NAME "config.txt"
#define LOG_NAME    "debug.log"

#define GAME_PACKAGE "com.bscotch.hmd"
#define GAME_VERSION "100.0.890"
#define GAME_VERSION_CODE 10000890

#define DEBUG_LOG 1

extern int screen_width;
extern int screen_height;

// Default UI language (see lang_index in main.c for the supported codes).
#define LANG_DEFAULT "en"

typedef struct {
  int screen_width;
  int screen_height;
  char language[8];
} Config;

extern Config config;

int read_config(const char *file);
int write_config(const char *file);

#endif
