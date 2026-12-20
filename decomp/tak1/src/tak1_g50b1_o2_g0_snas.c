#include "ps2_types.h"

s32 av1_g50_00387758(s8 *buf, s32 len) {
    if (len > 0) {
        len--;
        if (buf[len] >= '5') {
            do {
                buf[len] = '0';
                len--;
            } while (len > 0 && buf[len] == '9');
            if (buf[len] == '9') {
                return 0;
            }
            buf[len]++;
        }
    }
    return 1;
}
