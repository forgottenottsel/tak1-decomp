#include "ps2_types.h"

extern void av1_fn_001e5fb0(u8 *p0);
extern void av1_fn_001e6080(u8 *self);
extern void av1_fn_001e62a8(u8 *p0);

static void call_exit(u8 *self) {
    u8 *cur = *((u8 **)(self + 0x314));
    u8 *vt = *((u8 **)(cur + 4));
    (*((void (**)(void *))(vt + 0x3c)))(cur + *((s16 *)(vt + 0x38)));
}

void func_001F1A68(u8 *self, s32 state) {
    u8 *next;
    switch (state) {
        case 0:
            av1_fn_001e5fb0(self);
            return;
        case 1:
            call_exit(self);
            next = self + 0x510;
            break;
        case 2:
            call_exit(self);
            next = self + 0x650;
            break;
        case 3:
            call_exit(self);
            av1_fn_001e6080(self);
            *((u8 **)(self + 0x314)) = *((u8 **)(self + 0x318));
            return;
        case 4:
            call_exit(self);
            next = self + 0x958;
            break;
        case 5:
            call_exit(self);
            next = self + 0xa40;
            break;
        case 6:
            av1_fn_001e62a8(self);
            return;
        case 7:
            call_exit(self);
            next = self + 0xc5c;
            break;
        case 8:
            call_exit(self);
            next = self + 0xdd4;
            break;
        case 9:
            call_exit(self);
            next = self + 0xed4;
            break;
        default:
            return;
    }
    *((u8 **)(self + 0x314)) = next;
    *((u8 **)(self + 0x318)) = next;
}
