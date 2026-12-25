#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_c1k_fn_00104b30(f32 a0);
extern s32 av1_c1k_fn_002218b0(s32 *a0);
extern s32 av1_c1k_g_0042cae0[];
extern s32 av1_c1k_g_0042caf0[];
extern s32 av1_c1k_g_0042cb00[];
extern u32 av1_c1k_fn_00105130(void *a0);
extern u8 av1_c1k_g_0042cb30[];
extern void *av1_c1k_fn_00221988(s32 *a0);
extern void *av1_c1k_g_0042cb10;
extern void av1_c1k_fn_00101d98(void *a0, f32 dt, void *a2, s32 a3, s32 a4, s32 a5);
extern void av1_c1k_fn_00102f60(void *a0, s32 a1, s32 a2, void *a3);
extern void av1_c1k_fn_002173c8(void *a0, void *a1);
extern void av1_c1k_fn_0021d098(s32 a0);
extern void av1_c1k_fn_002218f0(s32 *a0, void *a1);
extern void av1_c1k_fn_002219c0(s32 *l, void *n);
extern void av1_c1k_fn_00380e38(void *dst, s32 val, u32 len);

struct S21F9D8 {
    s32 f00;
    s32 pad04;
    s32 next;
    s32 pad0c[3];
    s32 f18;
    s32 pad1c[2];
    u32 flags;
    f32 f28;
    u8 f2c[4];
};

void av1_c1k_0021f9d8(f32 f12, f32 f13, u8 a2) {
    struct S21F9D8 *next;

    av1_c1k_g_0042cb10 = av1_c1k_fn_00221988(av1_c1k_g_0042cae0);
    while (av1_c1k_g_0042cb10 != NULL) {
        next = (struct S21F9D8 *)PS2_PTR(((struct S21F9D8 *)av1_c1k_g_0042cb10)->next);
        if (((a2 != 0) & ((((struct S21F9D8 *)av1_c1k_g_0042cb10)->flags ^ 1) & 1)) & 0xff) {
            av1_c1k_g_0042cb10 = next;
            continue;
        }
        if (((struct S21F9D8 *)av1_c1k_g_0042cb10)->flags & 0x80000000) {
            ((struct S21F9D8 *)av1_c1k_g_0042cb10)->f18--;
            if (((struct S21F9D8 *)av1_c1k_g_0042cb10)->f18 <= 0) {
                ((struct S21F9D8 *)av1_c1k_g_0042cb10)->f18 = 0;
                av1_c1k_fn_002173c8(((struct S21F9D8 *)av1_c1k_g_0042cb10)->f2c, av1_c1k_g_0042cb30);
            }
        } else {
            if (((struct S21F9D8 *)av1_c1k_g_0042cb10)->flags & 2) {
                ((struct S21F9D8 *)av1_c1k_g_0042cb10)->f28 -= f12;
            } else {
                ((struct S21F9D8 *)av1_c1k_g_0042cb10)->f28 -= f13;
            }
            if (((struct S21F9D8 *)av1_c1k_g_0042cb10)->f28 <= 0.0f) {
                ((struct S21F9D8 *)av1_c1k_g_0042cb10)->f28 = 0.0f;
                av1_c1k_fn_002173c8(((struct S21F9D8 *)av1_c1k_g_0042cb10)->f2c, av1_c1k_g_0042cb30);
            }
        }
        av1_c1k_g_0042cb10 = next;
    }
    while (!av1_c1k_fn_002218b0(av1_c1k_g_0042cb00)) {
        av1_c1k_g_0042cb10 = av1_c1k_fn_00221988(av1_c1k_g_0042cb00);
        av1_c1k_fn_0021d098(((struct S21F9D8 *)av1_c1k_g_0042cb10)->f00);
        ((struct S21F9D8 *)av1_c1k_g_0042cb10)->f00 = 0;
        av1_c1k_fn_002219c0(av1_c1k_g_0042cb00, av1_c1k_g_0042cb10);
        av1_c1k_fn_002218f0(av1_c1k_g_0042caf0, av1_c1k_g_0042cb10);
    }
    av1_c1k_g_0042cb10 = NULL;
}
struct Vt102500 {
    s16 delta;
    s16 pad02;
    s32 fn;
};

struct Obj102500 {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x18c];
    s32 vt; /* struct Vt102500 * */
};

struct S102500 {
    u8 pad00[0x14];
    f32 f14;
    f32 f18;
    f32 f1c;
    s32 f20;
    s32 pad24;
    s32 f28; /* struct Obj102500 * */
    s32 f2c; /* struct Obj102500 * */
    f32 f30;
    u8 pad34[0x1c];
    u8 f50;
    u8 pad51[0x13];
    s32 f64; /* struct Obj102500 * */
    u8 pad68[0x104];
    s32 f16c;
};

void av1_c1k_00102500(register struct S102500 *a0, f32 dt, void *a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2) {
    register struct Vt102500 *vt1;
    register struct Vt102500 *vt2;
    u8 flag = 0;

    (void)a3;
    (void)t0;
    (void)t1;
    (void)t2;
    av1_c1k_fn_00380e38(a1, 0, 0x14);
    if (a0->f50 != 0) {
        if (a0->f64 != 0 && (av1_c1k_fn_00105130(a0) == 2 || ((struct Obj102500 *)PS2_PTR(a0->f64))->f10 != 5)) {
            av1_c1k_fn_00102f60(a0, 1, 0, a1);
        }
        if (a0->f64 != 0 && ((struct Obj102500 *)PS2_PTR(a0->f64))->f10 == 5) {
            flag = 1;
        }
        if ((a0->f16c == 0 &&
             !(av1_c1k_fn_00104b30(a0->f14) > 90.0f) &&
             !(av1_c1k_fn_00104b30(a0->f18) > 90.0f) &&
             !(av1_c1k_fn_00104b30(a0->f1c) > 90.0f)) ||
            flag) {
            av1_c1k_fn_00101d98(a0, dt, a1, a2, a0->f20, 7);
        }
    }
    a0->f30 += dt;
    if (a0->f30 > 5.0f) {
        if (a0->f28 != 0) {
            vt1 = &((struct Vt102500 *)PS2_PTR(((struct Obj102500 *)PS2_PTR(a0->f28))->vt))[1];
            PS2_CALLFN(void, (void *self, s32 arg1), vt1->fn)((u8 *)PS2_PTR(a0->f28) + vt1->delta, 3);
        } else {
        }
        if (a0->f2c != 0) {
            if (a0->f2c != 0) {
                vt2 = &((struct Vt102500 *)PS2_PTR(((struct Obj102500 *)PS2_PTR(a0->f2c))->vt))[1];
                PS2_CALLFN(void, (void *self, s32 arg1), vt2->fn)((u8 *)PS2_PTR(a0->f2c) + vt2->delta, 3);
            } else {
            }
        }
        a0->f28 = 0;
        a0->f2c = 0;
        a0->f30 = 0.0f;
    }
}
struct Item1009F8 {
    s32 f00;
    s32 f04;
};

struct Arg1009F8 {
    u8 pad00[0x10];
    s32 f10;
    s32 pad14;
    struct Item1009F8 arr[8];
    u8 pad58[0x10];
    f32 f68;
    s32 f6c; /* struct Arg1009F8 * */
};

struct Obj1009F8 {
    u8 pad00[0x20];
    s32 f20; /* struct Arg1009F8 * */
};

void av1_c1k_001009f8(register struct Obj1009F8 *a0, struct Arg1009F8 *a1) {
    struct Arg1009F8 *p = a1;
    s32 found;
    s32 i;

    p->f68 = 1.0f;
    if (p->f10 == 0) {
        found = -1;
        for (i = 0; i < 8; i++) {
            if (p->arr[i].f04 == 1 || p->arr[i].f04 == 3 ||
                (p->arr[i].f04 == 0 && p->arr[i].f00 != 0x13)) {
                found = i;
                break;
            }
        }
        if (found == -1) {
        } else {
            for (i = found; i < 8; i++) {
                if (p->arr[i].f04 == 4) {
                }
            }
        }
    }
    p->f6c = a0->f20;
    a0->f20 = PS2_ADDR(p);
}
