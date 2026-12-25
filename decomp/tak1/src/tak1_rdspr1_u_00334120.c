#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_003ec450[8];

#define REG_VIF0_CHCR (*(volatile u32 *)0x10008000u)
#define REG_VIF0_QWC  (*(volatile u32 *)0x10008020u)
#define REG_VIF0_TADR (*(volatile u32 *)0x10008030u)

void func_00334120(void) {
    if ((REG_VIF0_CHCR & 0x100u) != 0u) {
        do {
        } while ((REG_VIF0_CHCR & 0x100u) != 0u);
    }
    REG_VIF0_TADR = (u32)(unsigned long)av1_g_003ec450;
    REG_VIF0_QWC = 0u;
    PS2_EE_SYNC();
    PS2_EE_SYNC_P();
    REG_VIF0_CHCR = 0x104u;
    if ((REG_VIF0_CHCR & 0x100u) != 0u) {
        do {
        } while ((REG_VIF0_CHCR & 0x100u) != 0u);
    }
}
