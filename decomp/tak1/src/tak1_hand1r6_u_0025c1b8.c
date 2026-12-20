#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

s32 func_0025C1B8(u32 psm) {
    switch (psm & 0x38) {
    case 0:
        if ((psm & 7) == 2) {
            return 2;
        }
        break;
    case 0x18:
        switch (psm & 7) {
        case 2:
            return 2;
        case 4:
            return 0;
        }
        break;
    case 8:
        switch (psm & 7) {
        case 0:
            return 0x14;
        case 1:
            return 0x13;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
        break;
    }
    return 0;
}
