#include "ps2_types.h"

extern void av1_fn_0038131c(char *dst, const char *src);

void func_001C3050(char *dst, const char *dir, const char *file) {
    char *p = dst;
    *dst = '\0';
    if (file == 0 || *file == '\0') {
        return;
    }
    if (dir != 0 && *dir != '\0') {
        const char *s = file;
        if (*s != '/' && *s != '\\') {
            do {
                s++;
            } while (*s != '\0' && *s != '/' && *s != '\\');
        }
        if (*s != '\\' && *s != '/') {
            s = dir;
            while (*s != '\0') {
                *p++ = *s++;
            }
            if (p > dst && p[-1] != '/' && p[-1] != '\\') {
                *p++ = '\\';
            }
        }
    }
    av1_fn_0038131c(p, file);
}
