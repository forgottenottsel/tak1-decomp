#include "ps2_types.h"

#define BASE 65521U
#define NMAX 5552

#define DO1(buf,i)  {s1 += (buf)[i]; s2 += s1;}
#define DO2(buf,i)  DO1(buf,i); DO1(buf,i+1);
#define DO4(buf,i)  DO2(buf,i); DO2(buf,i+2);
#define DO8(buf,i)  DO4(buf,i); DO4(buf,i+4);
#define DO16(buf)   DO8(buf,0); DO8(buf,8);

u32 av1_s9w7s4_002c6f40(u32 adler, const u8 *buf, u32 len) {
    u32 s1 = adler & 0xffff;
    u32 s2 = (adler >> 16) & 0xffff;
    s32 k;

    if (buf == 0) {
        return 1U;
    }

    while (len > 0) {
        if (len > (u32)NMAX) {
            k = NMAX;
        } else {
            k = (s32)len;
        }
        len -= (u32)k;
        while (k >= 16) {
            DO16(buf);
            buf += 16;
            k -= 16;
        }
        if (k != 0) {
            do {
                s1 += *buf++;
                s2 += s1;
            } while (--k);
        }
        s1 %= BASE;
        s2 %= BASE;
    }
    return (s2 << 16) | s1;
}
