#include "ps2_types.h"

s32 func_001FC760(void *a0) {
    void *ptr = *(void **)a0;
    if (*(s32 *)((u8 *)ptr + 0x3E3C) != 0) {
        s32 temp = *(s32 *)((u8 *)a0 + 0x9C) + 0x18;
        *(void **)((u8 *)a0 + 8) = (u8 *)a0 + 0xB8;
        *(s32 *)((u8 *)a0 + 0xC) = 0;
        *(s32 *)((u8 *)a0 + 0x10) = temp;
        *(s32 *)((u8 *)a0 + 0x14) = 0;
        *(s32 *)((u8 *)a0 + 0x30) = temp;
        *(s32 *)((u8 *)a0 + 0xFC) = 0;
        return 1;
    }
    return 0;
}
