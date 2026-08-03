#ifndef HMD_COMPAT_H
#define HMD_COMPAT_H

#include <time.h>

void hmd_assert2(const char *file, int line, const char *function,
                 const char *expression);
char *hmd_if_indextoname(unsigned int ifindex, char *ifname);
char *hmd_strcasestr(const char *haystack, const char *needle);
time_t hmd_timegm(struct tm *value);
int hmd_scandir64(const char *path, void ***namelist,
                  int (*filter)(const void *),
                  int (*compar)(const void *, const void *));

#endif
