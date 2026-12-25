#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0022d810(void *self, s8 ch, s32 allow_hex, s32 *out_val);

s32 func_0022D6C0(u8 *self, const char *str) {
    const char *s;
    s32 digit[4];
    s32 total;
    s32 base;
    s32 hex;
    s32 neg;

    if (str == 0) return 0;
    s = str;
    while (*s == ' ' || *s == '\t') s++;
    if (*s == 0) return 0;
    neg = 0;
    if (*s == '-') {
        if (self[0x40] != 0) return 0;
        neg = 1;
        s++;
    } else if (*s == '+') {
        s++;
    }
    hex = self[0x41];
    if (*s == '0') {
        s++;
        if (*s == 0) return 0;
        if (*s == 'x' || *s == 'X') {
            hex = 1;
            s++;
        }
    }
    base = hex ? 16 : 10;
    total = 0;
    while (av1_fn_0022d810(self, *s, hex, digit) != 0) {
        s++;
        total = total * base + digit[0];
    }
    if (neg) total = -(total & 0x7fffffff);
    return total;
}
