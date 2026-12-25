#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c820[2];
extern s32 av1_gp_0042c820;
extern u8 av1_g_0043f9a0[];
extern s32 av1_fn_002f04d0(s32 a0, s32 o, s32 *flag);
extern void av1_fn_002f1050(s32 a0, s32 o, s32 flag);

typedef struct {
    u8 v;
} B1;

static __inline__ u8 *GB(u8 *g) {
    return g;
}

#define W(b, o) (*(s32 *)PS2_PTR((b) + (o)))
#define B(b, o) (*(u8 *)PS2_PTR((b) + (o)))
#define F(b, o) (*(f32 *)PS2_PTR((b) + (o)))
#define VT(o, off) W(W(o, 0x30), (off) + 4)
#define VA(o, off) ((o) + *(s16 *)PS2_PTR(W(o, 0x30) + (off)))

void func_002F0250(s32 a0) {
    s32 n = W(a0, 0);
    if (n == 0) return;
    do {
        s32 o = W(n, 0);
        s32 *mp = av1_g_0042c820;
        if ((W(o, 0) & mp[1]) == av1_gp_0042c820) {
            B1 r;
            r.v = 0;
            if (B(o, 0x28b) != 0 || B(o, 0x286) == 0) r.v = 1;
            if (r.v) goto next;
        }
        {
            f32 cur = 0.0f;
            f32 lim = *(f32 *)(GB(av1_g_0043f9a0) + 0x1c);
            f32 step = F(o, 0xa0);
            u8 one = 1;
            do {
                f32 start = cur;
                f32 a, b, d;
                s32 flag;
                f32 zero, eps, half;
                cur = cur + step;
                if (lim < cur) cur = lim;
                a = start;
                b = cur;
                zero = 0.0f;
                eps = 0.01f;
                PS2_CALLFN(void, (s32), VT(o, 0xc8))(VA(o, 0xc8));
                half = 0.5f;
                B(o, 0x1e0) = one;
                while (1) {
                    s32 res;
                    d = cur - start;
                    PS2_CALLFN(void, (s32, f32), VT(o, 0xd0))(VA(o, 0xd0), d);
                    flag = 0;
                    res = 0;
                    if (zero < d) res = av1_fn_002f04d0(a0, o, &flag);
                    if (res & 4) goto bis;
                    if (b <= cur) {
                        B(o, 0x1e0) = 0;
                        goto brk;
                    }
                    if (!(res & 2)) goto bis;
                    B(o, 0x1e0) = 0;
                brk:
                    if (flag != 0) av1_fn_002f1050(a0, o, flag);
                    break;
                bis:
                    if (b - a <= eps) {
                        B(o, 0x1e0) = 0;
                        PS2_CALLFN(void, (s32, f32), VT(o, 0xd8))(VA(o, 0xd8), d);
                        PS2_CALLFN(void, (s32, f32), VT(o, 0xe0))(VA(o, 0xe0), lim - cur);
                        return;
                    }
                    if (res & 4) b = cur;
                    else a = cur;
                    cur = (a + b) * half;
                }
                PS2_CALLFN(void, (s32, f32), VT(o, 0xd8))(VA(o, 0xd8), d);
            } while (cur < lim);
        }
    next:
        n = W(n, 0x14);
    } while (n != 0);
}
