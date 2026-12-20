#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.1 Physics / Engine Core (-O2 -G0 -mno-split-addresses -fno-common). */

#if !defined(__mips__)
#include <string.h>
static inline u8 *av1_s7pr_rd_ptr64(const void *base, s32 off) {
    u8 *v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline s16 av1_s7pr_rd_s16(const void *base, s32 off) {
    s16 v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
#define AV1_S7PR_RD_PTR64(b, o) av1_s7pr_rd_ptr64((b), (o))
#define AV1_S7PR_RD_S16(b, o)   av1_s7pr_rd_s16((b), (o))
#endif

extern void *av1_s7pr_c_0022cf20_ppp(void *, void *);
extern void av1_s7pr_c_0022f380_vppp(void *, void *, void *);
extern s32 av1_s7pr_g_004285bc;
extern void *av1_s7pr_c_0021d158_pi(s32);
extern void *av1_s7pr_c_0022da10_ppppuppp(void *, void *, void *, void *, u32, void *, void *, void *);
extern void *av1_s7pr_c_0022dbd0_ppppuppp(void *, void *, void *, void *, u32, void *, void *, void *);
extern void *av1_s7pr_c_0022dcf0_pppppppp(void *, void *, void *, void *, void *, void *, void *);
extern void *av1_s7pr_c_0022e288_pppppppp(void *, void *, void *, void *, void *, void *, void *);
extern s32 av1_s7pr_c_0022f070_ipp(void *, void *);

typedef void (*Av1S7PrDtorVFn)(void *, s32);

#if !defined(__mips__)
#define AV1_S7PR_VCALL_DTOR(inst) { \
    u8 *vt = AV1_S7PR_RD_PTR64((inst), 4); \
    if (vt != NULL) { \
        s16 d = AV1_S7PR_RD_S16(vt, 8); \
        (void)d; \
    } \
}
#else
#define AV1_S7PR_VCALL_DTOR(inst) { \
    const u8 *vt = *(const u8 **)((inst) + 4); \
    (*(const Av1S7PrDtorVFn *)(vt + 12))((inst) + *(const s16 *)(vt + 8), 3); \
}
#endif

#define AV1_S7PR_DEF_FAC9(addr, cfn) \
    s32 av1_s7pr_##addr(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1, u32 t2, void *t3, void *sp0) { \
        void *obj = av1_s7pr_c_0022cf20_ppp(a0, a1); \
        u8 *inst; \
        if (obj == NULL) { return 0; } \
        av1_s7pr_c_0022f380_vppp(obj, a3, a2); \
        if (av1_s7pr_g_004285bc != 0) { return 1; } \
        inst = (u8 *)cfn(av1_s7pr_c_0021d158_pi(72), t1, a2, a3, t2 ^ 1U, t0, t3, sp0); \
        if (inst == NULL) { return 0; } \
        if (av1_s7pr_c_0022f070_ipp(obj, inst) != 0) { return 1; } \
        AV1_S7PR_VCALL_DTOR(inst); \
        return 0; \
    }

#define AV1_S7PR_DEF_FAC8(addr, cfn) \
    s32 av1_s7pr_##addr(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1, void *t2, void *t3) { \
        void *obj = av1_s7pr_c_0022cf20_ppp(a0, a1); \
        u8 *inst; \
        if (obj == NULL) { return 0; } \
        av1_s7pr_c_0022f380_vppp(obj, a3, a2); \
        if (av1_s7pr_g_004285bc != 0) { return 1; } \
        inst = (u8 *)cfn(av1_s7pr_c_0021d158_pi(72), t1, a2, a3, t0, t2, t3); \
        if (inst == NULL) { return 0; } \
        if (av1_s7pr_c_0022f070_ipp(obj, inst) != 0) { return 1; } \
        AV1_S7PR_VCALL_DTOR(inst); \
        return 0; \
    }

AV1_S7PR_DEF_FAC9(0022b298, av1_s7pr_c_0022da10_ppppuppp)
AV1_S7PR_DEF_FAC9(0022b3a8, av1_s7pr_c_0022dbd0_ppppuppp)
AV1_S7PR_DEF_FAC8(0022bbe8, av1_s7pr_c_0022dcf0_pppppppp)
AV1_S7PR_DEF_FAC8(0022bcd8, av1_s7pr_c_0022e288_pppppppp)

/* ---- Wave 3: 0x00255b68 (64B) ---- */
extern s32 av1_s7pr_g_0042cc40;
extern void av1_s7pr_00253a48(s32 a0);

s32 av1_s7pr_00255b68(s32 a0) {
    av1_s7pr_g_0042cc40 -= a0;
#if !defined(__mips__)
    av1_s7pr_00253a48(16384 - (s32)((u32)av1_s7pr_g_0042cc40 << 5));
#else
    av1_s7pr_00253a48(16384 - (av1_s7pr_g_0042cc40 << 5));
#endif
    return av1_s7pr_g_0042cc40;
}
