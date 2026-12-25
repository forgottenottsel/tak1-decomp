#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const char av1_c1k_g_0041a4a8[];
extern s32 av1_c1k_fn_0021c360(void);
extern s32 av1_c1k_fn_0034f688(void *self);
extern s32 av1_c1k_fn_0035d9e8(s32 a0);
extern s32 av1_c1k_fn_0035f780(void);
extern s32 av1_c1k_fn_00360d60(void);
extern void *av1_c1k_fn_00359ad8(void *a0);
extern void av1_c1k_fn_0034ce68(void *self);
extern void av1_c1k_fn_0034fa28(void *self, u32 flags);
extern void av1_c1k_fn_00357d80(s32 a0);
extern void av1_c1k_fn_00359b10(void *a0, void *a1);
extern void av1_c1k_fn_0035bed0(s32 a0, s32 a1);
extern void av1_c1k_fn_00381fe8(const char *fmt, ...);

struct Vt356BD8 {
    s16 delta;
    s16 pad02;
    s32 fn;
};

struct Elem356BD8 {
    u8 f00[0x20];
    s32 count;
    u8 f24;
    u8 pad25[3];
};

struct Node356BD8 {
    u8 pad00[0x28];
    s32 next; /* struct Node356BD8 * */
};

struct S356BD8 {
    u8 pad00[0x20];
    s32 vt; /* struct Vt356BD8 * */
    u8 pad24[0x08];
    u8 f2c;
    u8 pad2d[0x1b];
    u8 f48[0x10];
    u32 f58;
    u8 pad5c[0x4c0];
    struct Elem356BD8 elems[0x30];
};

void av1_c1k_00356bd8(register struct S356BD8 *a0) {
    s32 r0;

    if (a0->f2c != 0) {
        return;
    }
    r0 = av1_c1k_fn_0021c360();
    if (r0 > 0) {
        av1_c1k_fn_0035bed0(-1, 0);
    } else {
        s32 id = av1_c1k_fn_00360d60();
        if (id >= 0) {
            av1_c1k_fn_0035bed0(id, 0);
        }
        av1_c1k_fn_0035f780();
    }
    av1_c1k_fn_00357d80(0);
    av1_c1k_fn_0034ce68(a0);
    {
        register struct Vt356BD8 *vt = &((struct Vt356BD8 *)PS2_PTR(a0->vt))[9];
        if (PS2_CALLFN(u32, (void *self), vt->fn)((u8 *)a0 + vt->delta) >= a0->f58) {
            struct Node356BD8 *p = (struct Node356BD8 *)av1_c1k_fn_00359ad8(a0->f48);
            struct Node356BD8 *next;
            while (p != NULL) {
                next = (struct Node356BD8 *)PS2_PTR(p->next);
                if (av1_c1k_fn_0034f688(p) == 0) {
                    av1_c1k_fn_00359b10(a0->f48, p);
                    if (p != NULL) {
                        av1_c1k_fn_0034fa28(p, 3);
                    } else {
                    }
                }
                p = next;
            }
        }
    }
    {
        s32 i;
        s32 val;
        for (i = 0; i < 0x30; i++) {
            val = av1_c1k_fn_0035d9e8(i);
            if (val != 4) {
                a0->elems[i].count = 0;
            } else {
                a0->elems[i].count++;
                if (a0->elems[i].f24 == 0 && a0->elems[i].count >= 9) {
                    av1_c1k_fn_00381fe8(av1_c1k_g_0041a4a8, i, a0->elems[i].f00);
                }
            }
        }
    }
    if (1) {
        return;
    }
    return;
}
