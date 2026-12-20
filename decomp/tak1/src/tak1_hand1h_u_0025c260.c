#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

s32 func_0025C260(u32 psm, u32 w, u32 h) {
    u32 bh = 0;
    u32 bw = 0;
    s32 off = 0;
    s32 fl = 0;
    switch (psm) {
    case 0:
        bw = w >> 6;
        bh = h >> 5;
        break;
    case 2:
    case 10:
        bw = w >> 6;
        bh = h >> 6;
        break;
    case 19:
        if (w == 64) {
            bw = 1;
            bh = (h >> 6) - 1;
            off = 0x10;
        } else {
            bw = w >> 7;
            bh = h >> 6;
        }
        fl = 4;
        break;
    case 20:
        if (w == 64) {
            if (h == w) {
                off = 8;
            } else {
                bw = 1;
                bh = (h >> 7) - 1;
                off = 0x18;
            }
        } else if (h == 64) {
            bh = 1;
            bw = (w >> 7) - 1;
            off = 0x10;
        } else {
            bw = w >> 7;
            bh = h >> 7;
        }
        fl = 1;
        break;
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        break;
    }
    return (((bw * bh) << 5) + off) | fl;
}
