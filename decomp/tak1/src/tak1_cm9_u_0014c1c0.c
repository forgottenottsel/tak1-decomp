#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ad84;
extern u32 av1_arr_0042c890[];
extern u32 av1_g_0042c890;

extern void av1_fn_002dc8b8(s32 self, f32 dt);

typedef struct { u8 v; } B1;

static inline u8 dead(s32 o) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(o + 0xad)) r.v = *(s32 *)PS2_PTR(o + 0xb0) < 1;
    return r.v;
}

void func_0014C1C0(s32 a0, s32 a1) {
    s32 g = av1_g_0042ad84;
    s32 head;
    s32 n;
    s32 o;
    u32 *tbl;
    (void)a0;
    if (g == 0) return;
    head = g + 0x2c;
    n = *(s32 *)PS2_PTR(head);
    if (n == 0) return;
    tbl = av1_arr_0042c890;
    do {
        o = *(s32 *)PS2_PTR(n);
        if ((*(u32 *)PS2_PTR(o) & tbl[1]) == av1_g_0042c890 && *(s32 *)PS2_PTR(o + 0x444) == a1) {
            *(s32 *)PS2_PTR(o + 0x444) = 0;
            *(s32 *)PS2_PTR(o + 0x28) = 0;
            av1_fn_002dc8b8(o, 0.0f);
            if (dead(o) && o != 0) {
                s32 vt = *(s32 *)PS2_PTR(o + 0x30);
                PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x3c))(o + *(s16 *)PS2_PTR(vt + 0x38), 3);
            }
        }
        if (n) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(head);
    } while (n != 0);
}
