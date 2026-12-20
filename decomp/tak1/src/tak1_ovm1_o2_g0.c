#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

extern u8 * av1_ovm1_fn_001dc768(u8 *arg0, s32 arg1, s32 arg2);
extern u8 av1_ovm1_g_00401620[];
extern u8 av1_ovm1_g_00403e70[];
extern void * av1_ovm1_fn_00208d90(void *a0, s32 a1, s32 a2);

void *av1_ovm1_001dc720(void *arg0, s32 arg1) {
    (*(s32 *)((u8 *)(arg0) + (0))) = arg1;
    (*(s32 **)((u8 *)(arg0) + (4))) = (s32 *)(av1_ovm1_g_00401620);
    av1_ovm1_fn_001dc768(((u8 *)(arg0)) + 0x10, arg1, OPENTAK_P2I(s32, arg0));
    return arg0;
}
void *av1_ovm1_00207a98(void *arg0, s32 arg1) {
    (*(s32 *)((u8 *)(arg0) + (0))) = arg1;
    (*(s32 **)((u8 *)(arg0) + (4))) = (s32 *)(av1_ovm1_g_00403e70);
    av1_ovm1_fn_00208d90(((u8 *)(arg0)) + 0x74, arg1, OPENTAK_P2I(s32, arg0));
    (*(s32 *)((u8 *)(arg0) + (0xC))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x10))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x14))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x18))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x50))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x54))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x70))) = 0;
    return arg0;
}
