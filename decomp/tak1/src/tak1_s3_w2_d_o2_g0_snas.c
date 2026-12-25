#include "ps2_types.h"

u8 *func_00382F78(u8 *tab, const char *fmt) {
    s32 c;
    s32 n;
    s32 v;
    u8 *p;

    c = *fmt++;
    if (c == '^') {
        v = 1;
        c = *fmt++;
    } else {
        v = 0;
    }
    n = 255;
    p = tab + 255;
    do {
        *p-- = (u8)v;
        n--;
    } while (n >= 0);
    if (c == 0) {
        return (u8 *)(fmt - 1);
    }
    v = 1 - v;
    for (;;) {
        tab[c] = (u8)v;
doswitch:
        n = *fmt++;
        switch (n) {
            case 0:
                return (u8 *)(fmt - 1);
            case '-':
                n = *fmt;
                if (n == ']' || n < c) {
                    c = '-';
                    break;
                }
                fmt++;
                do {
                    tab[++c] = (u8)v;
                } while (c < n);
                goto doswitch;
            case ']':
                return (u8 *)fmt;
            default:
                c = n;
                break;
        }
    }
}
