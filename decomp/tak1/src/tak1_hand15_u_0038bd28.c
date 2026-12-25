/* Kernel support library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define PAGE 0xfffff000U
#define LINE 64
#define LINES_END 4096

/* Drops the cached lines from first to last without writing them back, both ways of the cache. */
void func_0038BD28(u32 first, u32 last) {
    s32 index;

    for (index = 0; index < LINES_END; index += LINE) {
        u32 tag;
        u32 address;

        PS2_EE_SYNC();
        PS2_EE_DCACHE(0x10, 0, index);
        PS2_EE_SYNC();
        PS2_EE_MFC0_TAGLO(tag);
        address = (tag & PAGE) + index;
        if (address >= first && address <= last) {
            PS2_EE_SYNC();
            PS2_EE_DCACHE(0x16, 0, index);
            PS2_EE_SYNC();
        }
        PS2_EE_SYNC();
        PS2_EE_DCACHE(0x10, 1, index);
        PS2_EE_SYNC();
        PS2_EE_MFC0_TAGLO(tag);
        address = (tag & PAGE) + index;
        if (address >= first && address <= last) {
            PS2_EE_SYNC();
            PS2_EE_DCACHE(0x16, 1, index);
            PS2_EE_SYNC();
        }
        PS2_EE_SYNC();
    }
}
