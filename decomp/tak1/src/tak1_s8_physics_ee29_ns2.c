#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 C++ Builtin RTTI Unit (ee-gcc -O2 -G0 -fno-schedule-insns2). */

#if defined(__mips__)
#define AV1_S8PH_NS2_RD_PTR32(b, o)      (*(void *const *)((const u8 *)(b) + (o)))
#define AV1_S8PH_NS2_WR_PTR32(b, o, v)   (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#else
#include <stddef.h>
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S8PH_NS2_UNUSED __attribute__((unused))
#else
#define AV1_S8PH_NS2_UNUSED
#endif
extern void av1_s8ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s8ph_ptr32_read(const void *base, s32 off);
#define AV1_S8PH_NS2_RD_PTR32(b, o)      av1_s8ph_ptr32_read((b), (o))
#define AV1_S8PH_NS2_WR_PTR32(b, o, v)   av1_s8ph_ptr32_write((b), (o), (v))
#endif

typedef struct {
    const void *name;
    const void *vt;
} Av1S8PhNs2TypeInfo;

#if defined(__mips__)
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4ec0;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4ec8;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4ed0;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4ed8;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4ee0;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4ee8;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4ef0;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4ef8;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4f00;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4f08;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4f10;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4f18;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4f20;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4f28;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4f30;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4f38;
extern Av1S8PhNs2TypeInfo av1_s8ph_g_003e4f40;
#else
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ec0[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ec8[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ed0[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ed8[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ee0[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ee8[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ef0[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ef8[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f00[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f08[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f10[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f18[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f20[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f28[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f30[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f38[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f40[8];
#endif

extern const u8 av1_s8ph_ro_0040d4d0[];
extern const u8 av1_s8ph_ro_0040d4d8[];
extern const u8 av1_s8ph_ro_0040d4e0[];
extern const u8 av1_s8ph_ro_0040d4e8[];
extern const u8 av1_s8ph_ro_0040d4f0[];
extern const u8 av1_s8ph_ro_0040d4f8[];
extern const u8 av1_s8ph_ro_0040d500[];
extern const u8 av1_s8ph_ro_0040d508[];
extern const u8 av1_s8ph_ro_0040d510[];
extern const u8 av1_s8ph_ro_0040d518[];
extern const u8 av1_s8ph_ro_0040d520[];
extern const u8 av1_s8ph_ro_0040d528[];
extern const u8 av1_s8ph_ro_0040d530[];
extern const u8 av1_s8ph_ro_0040d538[];
extern const u8 av1_s8ph_ro_0040d540[];
extern const u8 av1_s8ph_ro_0040d548[];
extern const u8 av1_s8ph_ro_0040d550[];
extern const u8 av1_s8ph_ro_0040d598[];

#if defined(__mips__)
static __inline__ Av1S8PhNs2TypeInfo *av1_s8ph_ns2_ti_ptr(Av1S8PhNs2TypeInfo *p) { return p; }
#define AV1_S8PH_BUILTIN_TI(gvar, ro_name) \
    { \
        Av1S8PhNs2TypeInfo *p = &(gvar); \
        if (p->name == NULL) { \
            if (av1_s8ph_ns2_ti_ptr(p) != NULL) { \
                p->name = (ro_name); \
                p->vt = av1_s8ph_ro_0040d598; \
            } \
        } \
        return &(gvar); \
    }
#else
#define AV1_S8PH_BUILTIN_TI(gvar, ro_name) \
    { \
        if (AV1_S8PH_NS2_RD_PTR32((gvar), 0) == NULL) { \
            AV1_S8PH_NS2_WR_PTR32((gvar), 4, av1_s8ph_ro_0040d598); \
            AV1_S8PH_NS2_WR_PTR32((gvar), 0, (ro_name)); \
        } \
        return (gvar); \
    }
#endif

/* 0x00216bb0 (52B) */
void *av1_s8ph_00216bb0(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4ec0, av1_s8ph_ro_0040d4d0); }
/* 0x00216be8 (52B) */
void *av1_s8ph_00216be8(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4ec8, av1_s8ph_ro_0040d4d8); }
/* 0x00216c20 (52B) */
void *av1_s8ph_00216c20(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4ed0, av1_s8ph_ro_0040d4e0); }
/* 0x00216c58 (52B) */
void *av1_s8ph_00216c58(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4ed8, av1_s8ph_ro_0040d4e8); }
/* 0x00216c90 (52B) */
void *av1_s8ph_00216c90(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4ee0, av1_s8ph_ro_0040d4f0); }
/* 0x00216cc8 (52B) */
void *av1_s8ph_00216cc8(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4ee8, av1_s8ph_ro_0040d4f8); }
/* 0x00216d00 (52B) */
void *av1_s8ph_00216d00(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4ef0, av1_s8ph_ro_0040d500); }
/* 0x00216d38 (52B) */
void *av1_s8ph_00216d38(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4ef8, av1_s8ph_ro_0040d508); }
/* 0x00216d70 (52B) */
void *av1_s8ph_00216d70(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4f00, av1_s8ph_ro_0040d510); }
/* 0x00216da8 (52B) */
void *av1_s8ph_00216da8(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4f08, av1_s8ph_ro_0040d518); }
/* 0x00216de0 (52B) */
void *av1_s8ph_00216de0(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4f10, av1_s8ph_ro_0040d520); }
/* 0x00216e18 (52B) */
void *av1_s8ph_00216e18(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4f18, av1_s8ph_ro_0040d528); }
/* 0x00216e50 (52B) */
void *av1_s8ph_00216e50(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4f20, av1_s8ph_ro_0040d530); }
/* 0x00216e88 (52B) */
void *av1_s8ph_00216e88(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4f28, av1_s8ph_ro_0040d538); }
/* 0x00216ec0 (52B) */
void *av1_s8ph_00216ec0(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4f30, av1_s8ph_ro_0040d540); }
/* 0x00216ef8 (52B) */
void *av1_s8ph_00216ef8(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4f38, av1_s8ph_ro_0040d548); }
/* 0x00216f30 (52B) */
void *av1_s8ph_00216f30(void) { AV1_S8PH_BUILTIN_TI(av1_s8ph_g_003e4f40, av1_s8ph_ro_0040d550); }
