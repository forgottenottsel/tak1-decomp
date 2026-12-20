#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct { u8 v; } B1;
static __inline__ s32 le0(s32 v) { return v < 1; }
static __inline__ u8 dead(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0xad) != 0) r.v = le0(*(s32 *)PS2_PTR(p + 0xb0));
    return r.v;
}

typedef void (*F_df280)(s32, s32);
void func_002DF280(s32 a0) {
    s32 n = *(s32 *)PS2_PTR(a0);
    while (n != 0) {
        s32 p = *(s32 *)PS2_PTR(n);
        n = *(s32 *)PS2_PTR(n + 0x14);
        if (dead(p) && p != 0) {
            s32 vt = *(s32 *)PS2_PTR(p + 0x30);
            PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x3c))(p + *(s16 *)PS2_PTR(vt + 0x38), 3);
        }
    }
}
