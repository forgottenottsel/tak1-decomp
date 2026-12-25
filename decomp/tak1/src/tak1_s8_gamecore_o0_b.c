#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 8 GameCore (-O0 -snas -G0 -mno-split-addresses -mno-check-zero-division -fno-common). */

typedef struct Av1S8O0BNode {
    u8 pad0[0x24];
    s32 f24; /* struct Av1S8O0BNode * */
} Av1S8O0BNode;

typedef struct Av1S8O0BSubEntry {
    u32 f00;
    u32 f04;
} Av1S8O0BSubEntry;

typedef struct Av1S8O0BSub64 {
    u8 pad0[0x10];
    u32 f10;
    u8 pad14[4];
    Av1S8O0BSubEntry entries[8];
    u8 pad58[0x10];
    f32 f68;
    s32 f6c;
} Av1S8O0BSub64;

typedef struct Av1S8O0BObj28 {
    u8 pad0[0x1a0];
    s32 f1a0; /* u8 * */
} Av1S8O0BObj28;

typedef struct Av1S8O0BHead {
    u8 pad0[0x08];
    f32 f08[3];
    f32 f14[3];
    s32 f20;
    u8 pad24[0x04];
    s32 f28; /* Av1S8O0BObj28 * */
    u8 pad2c[0x24];
    u8 f50;
    u8 pad51[0x03];
    u32 f54;
    u8 pad58[0x0c];
    s32 f64; /* Av1S8O0BSub64 * */
    u32 f68;
    Av1S8O0BSubEntry f6c[32];
    s32 f16c; /* Av1S8O0BNode * */
    f32 f170[3];
    u32 f17c;
    u32 f180;
    u32 f184;
} Av1S8O0BHead;

#if defined(__mips__)
typedef int Av1S8O0BTi __attribute__((mode(TI)));
#else
typedef struct {
    u64 lo;
    u64 hi;
} OPENTAK_ALIGNED(16) Av1S8O0BTi;
#endif

#if !defined(__mips__)
#include <string.h>

#define AV1_S8O0B_WR_TI(b, o, v) do { if ((b) != NULL) memcpy((u8 *)(b) + (o), &(v), sizeof(v)); } while (0)
#define AV1_S8O0B_RD_TI(b, o, dst) do { if ((b) != NULL) memcpy(&(dst), (const u8 *)(b) + (o), sizeof(dst)); } while (0)
#else
#define AV1_S8O0B_WR_TI(b, o, v) (*(Av1S8O0BTi *)((u8 *)(b) + (o)) = (v))
#define AV1_S8O0B_RD_TI(b, o, dst) ((dst) = *(const Av1S8O0BTi *)((const u8 *)(b) + (o)))
#endif

extern u32 av1_s8gc_ro_003ea100[];

extern void av1_s8gc_c_00101060_vpf(void *a0, f32 a1);
extern s32 av1_s8gc_c_00101800_vpi(void *a0, s32 a1);
extern s32 av1_s8gc_c_00104460_ip(void *a0);
extern f32 av1_s8gc_c_00104d30_ff(f32 a0);
extern void av1_s8gc_c_00105100_vpuu(void *a0, u32 a1, u32 a2);
extern s32 av1_s8gc_c_001c29c0_ipu(s32 a0, u32 a1);
extern s32 av1_s8gc_c_001c2a08_ipu(s32 a0, u32 a1);
extern void av1_s8gc_c_0021d2b8_vp(void *a0);

void av1_s8gc_00100798(register Av1S8O0BHead *a0, f32 a1, u8 a2) {
    f32 diff = 0.0f;
    f32 step = a1 * 300.0f;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (a2 != 0U) {
            f32 r0 = av1_s8gc_c_00104d30_ff(a0->f08[i]);
            f32 r1 = av1_s8gc_c_00104d30_ff(a0->f14[i]);
            diff = av1_s8gc_c_00104d30_ff(r1 - r0);
        } else {
            diff = a0->f14[i] - a0->f08[i];
        }
        if (-step <= diff && diff <= step) {
            a0->f08[i] = a0->f14[i];
        } else if (diff < 0.0f) {
            a0->f08[i] -= step;
        } else if (0.0f < diff) {
            a0->f08[i] += step;
        }
    }
}

void av1_s8gc_00100db8(register Av1S8O0BHead *a0, f32 a1, s32 a2, u8 a3) {
    if (a3 != 0U) {
        av1_s8gc_c_00101060_vpf(a0, a1);
    } else if (a0->f16c != 0) {
        Av1S8O0BNode *tail = NULL;
        Av1S8O0BNode *prev = NULL;
        tail = (Av1S8O0BNode *)PS2_PTR(a0->f16c);
        if (tail != NULL) {
            while (tail->f24 != 0) {
                tail = (struct Av1S8O0BNode *)PS2_PTR(tail->f24);
            }
        }
        prev = (Av1S8O0BNode *)PS2_PTR(a0->f16c);
        if (prev != NULL) {
            while (prev->f24 != 0 && ((struct Av1S8O0BNode *)PS2_PTR(prev->f24)) != tail) {
                prev = (struct Av1S8O0BNode *)PS2_PTR(prev->f24);
            }
        }
        if (prev == tail) {
            prev = NULL;
        }
        if (((Av1S8O0BNode *)PS2_PTR(a0->f16c)) == tail) {
            a0->f16c = 0;
        } else {
            prev->f24 = 0;
        }
        av1_s8gc_c_0021d2b8_vp(tail);
    }
    a0->f64 = 0;
    av1_s8gc_c_00105100_vpuu(a0, 0U, 0U);
    av1_s8gc_c_00101800_vpi(a0, a2);
}

void av1_s8gc_00101988(register Av1S8O0BHead *a0, s32 a1) {
    s32 i;
    s32 j;
    s32 k;
    u32 val;
    for (i = 0; av1_s8gc_ro_003ea100[i] != 0x13U; i++) {
        val = av1_s8gc_ro_003ea100[i];
        if (av1_s8gc_c_001c29c0_ipu(a1, val) != 0) {
            a0->f6c[a0->f68].f00 = val;
            a0->f6c[a0->f68].f04 = 1U;
            a0->f68++;
            if ((s32)a0->f68 >= 0x20) {
                a0->f68 = 0U;
            }
        }
        if (av1_s8gc_c_001c2a08_ipu(a1, val) != 0) {
            for (j = (s32)a0->f68 - 1; j >= (s32)a0->f68 - 0x20; j--) {
                k = j;
                if (k < 0) {
                    k += 0x20;
                }
                if (a0->f6c[k].f00 == val && a0->f6c[k].f04 == 1U) {
                    a0->f6c[k].f04 = 4U;
                    break;
                }
                if (a0->f6c[k].f00 == 0x13U) {
                    break;
                }
            }
        }
    }
}

typedef struct Av1S8O0BSaveState {
    f32 f00[3];
    f32 f0c[3];
    u8 pad18[8];
    Av1S8O0BTi f20;
    u32 f30;
    f32 f34[3];
    u32 f40;
    u32 f44;
    u32 f48;
} Av1S8O0BSaveState;

typedef struct Av1S8O0BSaveObj {
    u8 pad0[0x08];
    f32 f08[3];
    f32 f14[3];
    u8 pad20[0x20];
    Av1S8O0BTi f40;
    u8 pad50[0x04];
    u32 f54;
    u8 pad58[0x118];
    f32 f170[3];
    u32 f17c;
    u32 f180;
    u32 f184;
} Av1S8O0BSaveObj;

s32 av1_s8gc_001044a8(register Av1S8O0BSaveObj *a0, void *a1, u8 a2) {
    s32 sz = av1_s8gc_c_00104460_ip(a0);
    if (a2 != 0U) {
        Av1S8O0BSaveState *s = (Av1S8O0BSaveState *)a1;
        s->f00[0] = a0->f08[0];
        s->f00[1] = a0->f08[1];
        s->f00[2] = a0->f08[2];
        s->f0c[0] = a0->f14[0];
        s->f0c[1] = a0->f14[1];
        s->f0c[2] = a0->f14[2];
        AV1_S8O0B_WR_TI(s, 0x20, a0->f40);
        s->f30 = a0->f54;
        s->f34[0] = a0->f170[0];
        s->f34[1] = a0->f170[1];
        s->f34[2] = a0->f170[2];
        s->f40 = a0->f17c;
        s->f44 = a0->f180;
        s->f48 = a0->f184;
    } else {
        Av1S8O0BSaveState *s = (Av1S8O0BSaveState *)a1;
        a0->f08[0] = s->f00[0];
        a0->f08[1] = s->f00[1];
        a0->f08[2] = s->f00[2];
        a0->f14[0] = s->f0c[0];
        a0->f14[1] = s->f0c[1];
        a0->f14[2] = s->f0c[2];
        AV1_S8O0B_RD_TI(s, 0x20, a0->f40);
        a0->f54 = s->f30;
        a0->f170[0] = s->f34[0];
        a0->f170[1] = s->f34[1];
        a0->f170[2] = s->f34[2];
        a0->f17c = s->f40;
        a0->f180 = s->f44;
        a0->f184 = s->f48;
    }
    return sz;
}

typedef struct Av1S8O0BGridF32 {
    s32 w;
    s32 h;
    u8 pad8[0x0c];
    s32 data; /* f32 * */
} Av1S8O0BGridF32;

typedef struct Av1S8O0BGridU8 {
    s32 w;
    s32 h;
    u8 pad8[0x0c];
    s32 data; /* u8 * */
} Av1S8O0BGridU8;

f32 av1_s8gc_00104688(register const Av1S8O0BGridF32 *a0, f32 u, f32 v) {
    s32 x0 = (s32)((f32)a0->h * u);
    s32 y0 = (s32)((f32)a0->h * v);
    s32 x1 = x0 + 1;
    s32 y1 = y0 + 1;
    f32 fx = (f32)a0->h * u - (f32)x0;
    f32 fy = (f32)a0->h * v - (f32)y0;
    f32 ix = 1.0f - fx;
    f32 iy = 1.0f - fy;
    return ((f32 *)PS2_PTR(a0->data))[y0 * a0->w + x0] * (ix * iy) +
           ((f32 *)PS2_PTR(a0->data))[y0 * a0->w + x1] * (fx * iy) +
           ((f32 *)PS2_PTR(a0->data))[y1 * a0->w + x1] * (fx * fy) +
           ((f32 *)PS2_PTR(a0->data))[y1 * a0->w + x0] * (ix * fy);
}

u8 av1_s8gc_00104860(register const Av1S8O0BGridU8 *a0, f32 u, f32 v) {
    s32 x0 = (s32)((f32)a0->h * u);
    s32 y0 = (s32)((f32)a0->h * v);
    s32 x1 = x0 + 1;
    s32 y1 = y0 + 1;
    f32 fx = (f32)a0->h * u - (f32)x0;
    f32 fy = (f32)a0->h * v - (f32)y0;
    f32 ix = 1.0f - fx;
    f32 iy = 1.0f - fy;
    return (u8)((f32)((u8 *)PS2_PTR(a0->data))[y0 * a0->w + x0] * (ix * iy) +
                (f32)((u8 *)PS2_PTR(a0->data))[y0 * a0->w + x1] * (fx * iy) +
                (f32)((u8 *)PS2_PTR(a0->data))[y1 * a0->w + x1] * (fx * fy) +
                (f32)((u8 *)PS2_PTR(a0->data))[y1 * a0->w + x0] * (ix * fy));
}

void av1_s8gc_00105100(register u32 *a0, register u32 a1, register u32 a2) {
    a0[0] = a1;
    a0[1] = a2;
}

void av1_s8gc_00105200(register Av1S8O0BTi *a0, register Av1S8O0BTi a1) {
    *a0 = a1;
}

Av1S8O0BTi *av1_s8gc_00105818(register Av1S8O0BTi *a0, register Av1S8O0BTi a1) {
    *a0 = a1;
    return a0;
}

Av1S8O0BTi av1_s8gc_00105710(register const Av1S8O0BTi *a0) {
    Av1S8O0BTi res;
    av1_s8gc_00105818(&res, *a0);
    return res;
}

Av1S8O0BTi av1_s8gc_00105538(register const Av1S8O0BTi *a0) {
    Av1S8O0BTi res = av1_s8gc_00105710(a0);
    return res;
}
