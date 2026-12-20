#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_00440c20[];
typedef struct { u8 v; } B1;
struct G_0028f3c0 { u32 n; u32 pad4; u32 c8; u32 cc; u32 c10; u32 list; u8 pad18[0x14]; u8 b2c; u8 pad2d[7]; u8 b34; };
struct E_0028f3c0 { u32 p; u32 z; };
struct A_0028f3c0 {
    u32 pad0;
    u32 n1; struct E_0028f3c0 l1[2];
    u32 n2; struct E_0028f3c0 l2[2];
    u32 n3; struct E_0028f3c0 l3[3];
    u32 flags;
};
static __inline__ s32 nz(s32 v) { return v != 0; }
static __inline__ u8 act(struct G_0028f3c0 *g) {
    B1 r;
    r.v = 0;
    if (g->b2c != 0) r.v = nz(g->b34);
    return r.v;
}

static __inline__ u32 GL(u8 *g) { return ((struct G_0028f3c0 *)g)->list; }
static __inline__ u32 GN(u8 *g) { return ((struct G_0028f3c0 *)g)->n; }
static __inline__ u32 GC10(u8 *g) { return ((struct G_0028f3c0 *)g)->c10; }
static __inline__ u32 GCC(u8 *g) { return ((struct G_0028f3c0 *)g)->cc; }
static __inline__ u32 GC8(u8 *g) { return ((struct G_0028f3c0 *)g)->c8; }

void func_0028F3C0(struct A_0028f3c0 *a, s32 a1) {
    struct G_0028f3c0 *g = (struct G_0028f3c0 *)av1_g_00440c20;
    u32 i;
    u32 j;
    u32 k;
    u32 e;
    a->flags = 0;
    a->n1 = 0;
    a->n2 = 0;
    a->n3 = 0;
    if (!act(g)) return;
    a->flags = 8;
    if (a1 & 2) {
        if (((struct G_0028f3c0 *)av1_g_00440c20)->c8 >= 3) goto s8;
        for (i = 0; i < GN(av1_g_00440c20); i++) {
            e = ((u32 *)PS2_PTR(GL(av1_g_00440c20)))[i];
            if (*(s32 *)PS2_PTR(e + 0x4c) == 5) {
                a->l1[a->n1].p = e;
                a->l1[a->n1++].z = 0;
            }
        }
        a->flags |= 1;
    } else {
        a->flags |= 1;
    }
s8:
    if (a1 & 8) {
        if (GC10(av1_g_00440c20) >= 3) goto s4;
        for (j = 0; j < GN(av1_g_00440c20); j++) {
            e = ((u32 *)PS2_PTR(GL(av1_g_00440c20)))[j];
            if (*(s32 *)PS2_PTR(e + 0x4c) == 0) {
                a->l2[a->n2].p = e;
                a->l2[a->n2++].z = 0;
            }
        }
    }
    a->flags |= 2;
s4:
    if (a1 & 4) {
        if (GCC(av1_g_00440c20) >= 4) return;
        for (k = 0; k < GN(av1_g_00440c20); k++) {
            e = ((u32 *)PS2_PTR(GL(av1_g_00440c20)))[k];
            if (*(s32 *)PS2_PTR(e + 0x4c) == 4) {
                a->l3[a->n3].p = e;
                a->l3[a->n3++].z = 0;
            }
        }
    }
    a->flags |= 4;
}
