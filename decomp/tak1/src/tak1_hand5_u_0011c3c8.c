#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0033c3e0(s32 a0);
extern f32 av1_fn_003499a0(s32 a0);
extern f32 av1_fn_00349948(s32 a0);
extern void av1_fn_00349a88(s32 a0, s32 a1);
extern s32 av1_g_00421628;
extern s32 av1_g_00421f38;
extern s32 av1_g_0042a8fc;
extern s32 av1_g_0042b988;
extern void av1_fn_00340200(s32 self, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_fn_003492e8(s32 a0, s32 a1);
extern void av1_fn_003493a0(s32 o, s32 flag);

#define W(b, o) (*(s32 *)PS2_PTR((b) + (o)))
#define B(b, o) (*(u8 *)PS2_PTR((b) + (o)))
#define F(b, o) (*(f32 *)PS2_PTR((b) + (o)))

typedef struct {
    u8 pad[0x28];
    f32 a;
    f32 b;
} Sub_0011c3c8;

static __inline__ Sub_0011c3c8 *SUB(s32 g) {
    return (Sub_0011c3c8 *)PS2_PTR(g + 0xc8);
}

typedef union {
    f32 f;
    s32 i;
} U_0011c3c8;

void func_0011C3C8(s32 a0) {
    switch (av1_fn_0033c3e0(a0 + 0xb340)) {
    case 0x106: {
        s32 p = a0 + 0x18000;
        s32 g;
        B(p, 0x3270) = 1;
        B(p, 0x3271) = 1;
        ((U_0011c3c8 *)PS2_PTR(p + 0x3280))->f = 0.7f;
        g = av1_g_0042b988;
        F(p, 0x327c) = 0.7f;
        av1_fn_00349a88(g, 1);
        av1_fn_00340200(a0 + 0x16830, 0x32, 0, 1, 1);
        av1_fn_00340200(a0 + 0x169e0, 0x35, 0, 1, 1);
        av1_fn_00340200(a0 + 0x16b90, 0x2d, 0, 1, 1);
        av1_fn_00340200(a0 + 0x16d40, 0x2b, 0, 1, 1);
        {
            s32 vt = W(a0, 0x1a0);
            PS2_CALLFN(void, (s32), W(vt, 0x514))(a0 + *(s16 *)PS2_PTR(vt + 0x510));
        }
        break;
    }
    case 0x102:
    case 0x103:
    case 0x104:
    case 0x105:
        break;
    case (s32)0x80000001: {
        s32 q;
        {
            s32 vt = W(a0, 0x1a0);
            PS2_CALLFN(void, (s32, s32, f32), W(vt, 0x334))(a0 + *(s16 *)PS2_PTR(vt + 0x330), 0, 0.2f);
        }
        q = a0 + 0x18000;
        B(av1_g_00421628, 0xf8) = B(q, 0x3270);
        SUB(av1_g_00421628)->a = av1_fn_00349948(av1_g_0042b988);
        SUB(av1_g_00421628)->b = av1_fn_003499a0(av1_g_0042b988);
        {
            s32 o = av1_g_0042a8fc;
            s32 vt = W(o, 0);
            s32 r = PS2_CALLFN(s32, (s32, s32), W(vt, 0x2c))(o + *(s16 *)PS2_PTR(vt + 0x28), 0);
            B(r, 0x6e) = B(q, 0x3271);
        }
        B(av1_g_00421628, 0xf9) = B(q, 0x3271);
        if (B(av1_g_00421628, 0xb9) != 0) {
            s32 g = av1_g_0042b988;
            W(av1_g_00421628, 0xac) = 0;
            av1_fn_003493a0(g, 1);
            {
                s32 h = W(av1_g_00421f38, 0x38c8);
                s32 vt = W(h, 8);
                PS2_CALLFN(void, (s32), W(vt, 0x14))(h + *(s16 *)PS2_PTR(vt + 0x10));
            }
        } else {
            av1_fn_003492e8(av1_g_0042b988, 1);
            {
                s32 h = W(av1_g_00421f38, 0x38d8);
                s32 vt = W(h, 0x1a0);
                PS2_CALLFN(void, (s32), W(vt, 0x3a4))(h + *(s16 *)PS2_PTR(vt + 0x3a0));
            }
        }
        break;
    }
    }
}
