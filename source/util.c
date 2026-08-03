/* util.c -- misc utility functions
 *
 * Copyright (C) 2021 fgsfds, Andy Nguyen
 *
 * This software may be modified and distributed under the terms
 * of the MIT license.  See the LICENSE file for details.
 */

#include <switch.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>

#include "util.h"
#include "config.h"

#if DEBUG_LOG

// One persistent log handle, flushed after every line so the last messages
// survive a crash. Reopening the file per call (the old behaviour) is far too
// slow on SD when the engine logs thousands of lines during boot.
static FILE *s_log = NULL;
static Mutex s_log_lock;

void userAppInit(void) {
  mutexInit(&s_log_lock);
}

void userAppExit(void) {
  // The process closes the handle. Keeping it alive avoids teardown races when
  // libc++ emits one final abort/exception message from another thread.
  debugPrintf("yoyo_nx: userAppExit\n");
}

#endif

void debug_log_init(const char *path) {
#if DEBUG_LOG
  mutexLock(&s_log_lock);
  if (s_log) fclose(s_log);
  s_log = fopen(path ? path : LOG_NAME, "w");
  if (s_log) {
    fprintf(s_log, "=== How Many Dudes NX debug log ===\n");
    fflush(s_log);
  }
  mutexUnlock(&s_log_lock);
#else
  (void)path;
#endif
}

void debug_log_close(void) {
#if DEBUG_LOG
  mutexLock(&s_log_lock);
  if (s_log) fclose(s_log);
  s_log = NULL;
  mutexUnlock(&s_log_lock);
#endif
}

int debugPrintf(const char *text, ...) {
#if DEBUG_LOG
  mutexLock(&s_log_lock);
  if (!s_log) {
    s_log = fopen(LOG_NAME, "a");
    if (!s_log) { mutexUnlock(&s_log_lock); return 0; }
  }
  va_list list;
  va_start(list, text);
  vfprintf(s_log, text, list);
  va_end(list);
  fflush(s_log);
  mutexUnlock(&s_log_lock);
#else
  (void)text;
#endif
  return 0;
}

// boost the CPU to 1785MHz while loading
void cpu_boost(int on) {
  appletSetCpuBoostMode(on ? ApmCpuBoostMode_FastLoad : ApmCpuBoostMode_Normal);
}

int ret0(void) { return 0; }

int retm1(void) { return -1; }
