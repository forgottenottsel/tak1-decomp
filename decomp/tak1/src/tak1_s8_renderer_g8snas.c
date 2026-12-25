#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 8 Renderer (-O2 -G8 -snas -fno-common). */

typedef struct {
    s32 pat; /* char * */
    s32 rep; /* char * */
} Av1S8RnPair;

typedef struct Av1S8RnNode8440 {
    u32 f0;
    s32 next; /* struct Av1S8RnNode8440 * */
    u32 pad8;
    char name[0x0c];
    s32 f18;
} Av1S8RnNode8440;

typedef struct OPENTAK_PACKED {
    u16 count;
    u16 flags;
    u32 offs[1];
} Av1S8RnRelocTbl8;

typedef struct {
    u16 f0;
    u16 pad2;
    s32 f4; /* u8 * */
    s32 f8; /* u8 * */
    u8 buf[1];
} Av1S8RnObj9408;

typedef struct Av1S8RnNode8DE8 {
    s32 f0;
    s32 child; /* struct Av1S8RnNode8DE8 * */
    s32 next; /* struct Av1S8RnNode8DE8 * */
    u8 padc[8];
    s32 f14;
} Av1S8RnNode8DE8;

extern Av1S8RnPair *av1_s8rn_gp_00429668;
extern Av1S8RnNode8440 *av1_s8rn_gp_00429b78;
extern u8 av1_s8rn_gp_00429bfc;
extern s32 av1_s8rn_gp_00428ae0;
extern s32 av1_s8rn_gp_00428ae8[2];
extern u8 av1_s8rn_gp_00428af8[4];
extern u8 av1_s8rn_gp_00428afb;

extern void *av1_s8rn_c_0021d158_pu(u32 n);
extern void *av1_s8rn_c_00257d70_pi(s32 a0);
extern void av1_s8rn_c_00377398_vp(void *a0);
extern void av1_s8rn_c_00377418_vp(void *a0);
extern void *av1_s8rn_c_002982a8_vp(void *a0);
extern void av1_s8rn_c_002984d0_vppp(void *a0, void *a1, void *a2);
extern s32 av1_s8rn_c_00298878_ipp(void *a0, void *a1);
extern void av1_s8rn_c_002988b0_vpp(void *a0, void *a1);
extern void av1_s8rn_c_00380ef8_vpp(void *a0, void *a1);
extern void av1_s8rn_c_0038131c_vpp(char *dst, const char *src);
extern s32 av1_s8rn_c_00381740_ippi(void *a0, void *a1, s32 a2);
extern void av1_s8rn_c_00385348_vp(void *a0);
extern char *av1_s8rn_c_003854b0_ppp(void *a0, void *a1);
extern s32 av1_s8rn_gp_00428034;
extern void (*av1_s8rn_gp_00428054)(void);
extern void av1_s8rn_c_002227b0_vv(void);

void av1_s8rn_00286dc0(char *dst, char *src) {
    Av1S8RnPair *p = av1_s8rn_gp_00429668;
    av1_s8rn_c_0038131c_vpp(dst, src);
    av1_s8rn_c_00385348_vp(dst);
    if (p != NULL) {
        while (p->pat != 0) {
            char *hit = av1_s8rn_c_003854b0_ppp(dst, (char *)PS2_PTR(p->pat));
            if (hit != NULL) {
                *hit = '\0';
                av1_s8rn_c_00380ef8_vpp(dst, (char *)PS2_PTR(p->rep));
                return;
            }
            p++;
        }
    }
}

s32 av1_s8rn_00299408(Av1S8RnObj9408 *a0, Av1S8RnRelocTbl8 *a1, void **out0, u32 *out1) {
    u32 n = a0->f0;
    u8 *p = a0->buf;
    a0->f4 = PS2_ADDR(p);
    a0->f8 = PS2_ADDR(p + (n * 0x11U));
    if (av1_s8rn_gp_00429bfc != 0U) {
        a1->flags |= 1U;
        *out0 = NULL;
        *out1 = 0U;
    } else {
        a1->flags &= 0xfffeU;
        av1_s8rn_gp_00429bfc = 1U;
        *out0 = a0;
        *out1 = a1->offs[0];
    }
    return 1;
}

Av1S8RnNode8440 *av1_s8rn_00298360(void *a0, void *a1, void *a2) {
    Av1S8RnNode8440 *p = av1_s8rn_gp_00429b78;
    while (p != NULL) {
        if (av1_s8rn_c_00298878_ipp(p, a0) != 0) {
            return p;
        }
        p = (struct Av1S8RnNode8440 *)PS2_PTR(p->next);
    }
    p = av1_s8rn_gp_00429b78;
    while (p != NULL) {
        if (av1_s8rn_c_00381740_ippi(p->name, a1, 9) == 0) {
            av1_s8rn_c_002988b0_vpp(p, a0);
            return p;
        }
        p = (struct Av1S8RnNode8440 *)PS2_PTR(p->next);
    }
    p = (Av1S8RnNode8440 *)av1_s8rn_c_002982a8_vp(av1_s8rn_c_0021d158_pu(0x4cU));
    p->f0 = 0U;
    p->next = PS2_ADDR(av1_s8rn_gp_00429b78);
    av1_s8rn_gp_00429b78 = p;
    av1_s8rn_c_002984d0_vppp(p, a1, a2);
    av1_s8rn_c_002988b0_vpp(p, a0);
    return p;
}

void av1_s8rn_00257cf8(void) {
    s32 idx = av1_s8rn_gp_00428ae0;
    av1_s8rn_gp_00428af8[idx] = 0U;
    av1_s8rn_gp_00428ae8[idx]--;
    if (idx == 0) {
        av1_s8rn_c_00377398_vp(av1_s8rn_c_00257d70_pi(0));
        av1_s8rn_gp_00428afb = 1U;
    } else if (idx == 2) {
        av1_s8rn_c_00377418_vp(av1_s8rn_c_00257d70_pi(2));
    }
}

s32 av1_s8rn_00223478(void) {
#if defined(__mips__)
    av1_s8rn_gp_00428034++;
    av1_s8rn_c_002227b0_vv();
    if (av1_s8rn_gp_00428054 != NULL) {
        av1_s8rn_gp_00428054();
        __asm__ volatile("nop");
    }
    __asm__ volatile("sync\n\tei");
#endif
    return 0;
}
