#include "ps2_types.h"

extern const char *av1_s9cln4_002fda10_r_002f4958(u8 *a0, s32 a1);
extern const char *av1_s9cln4_002fda10_r_002f4998(u8 *a0, s32 a1);
extern s32 av1_s9cln4_002fda10_r_00381438(const char *s);
extern void *av1_s9cln4_002fda10_r_0021d208(s32);
extern void av1_s9cln4_002fda10_r_0038131c(char *dst, const char *src);

void av1_s9cln4_002fda10(void *arg0) {
    char **temp_s0;
    char **temp_s0_2;
    s32 temp_a0;
    s32 temp_s1;
    s32 temp_s1_2;
    const char *temp_v0;
    const char *temp_v0_2;
    s32 var_s4;
    u8 *temp_v1;
    u8 *sub;
    u8 *temp_v0_3;

    var_s4 = 0;
    temp_v1 = *(u8 **)((u8 *)(arg0) + 0);
    temp_a0 = *(s32 *)(temp_v1 + 0x18);
    *(s32 *)((u8 *)(arg0) + 0x14) = temp_a0;
    *(s32 *)((u8 *)(arg0) + 0x18) = *(s32 *)(temp_v1 + 0x1C);
    *(void **)((u8 *)(arg0) + 0x1C) = av1_s9cln4_002fda10_r_0021d208(temp_a0 * 4);
    *(void **)((u8 *)(arg0) + 0x20) = av1_s9cln4_002fda10_r_0021d208(*(s32 *)((u8 *)(arg0) + 0x18) * 4);
    if (*(s32 *)((u8 *)(arg0) + 0x14) > 0) {
        do {
            temp_v0 = av1_s9cln4_002fda10_r_002f4958(*(u8 **)((u8 *)(arg0) + 0), var_s4);
            if (temp_v0 != NULL) {
                temp_s1 = var_s4 * 4;
                temp_s0 = (char **)((size_t)temp_s1 + (size_t)*(void **)((u8 *)(arg0) + 0x1C));
                *temp_s0 = (char *)av1_s9cln4_002fda10_r_0021d208(av1_s9cln4_002fda10_r_00381438(temp_v0) + 1);
                av1_s9cln4_002fda10_r_0038131c((*(char ***)((u8 *)(arg0) + 0x1C))[var_s4], temp_v0);
            }
            var_s4 += 1;
        } while (var_s4 < *(s32 *)((u8 *)(arg0) + 0x14));
    }
    var_s4 = 0;
    sub = (u8 *)(arg0) + 0xC;
    if (*(s32 *)((u8 *)(arg0) + 0x18) > 0) {
        do {
            temp_v0_2 = av1_s9cln4_002fda10_r_002f4998(*(u8 **)((u8 *)(arg0) + 0), var_s4);
            if (temp_v0_2 != NULL) {
                temp_s1_2 = var_s4 * 4;
                temp_s0_2 = (char **)((size_t)temp_s1_2 + (size_t)*(void **)((u8 *)(arg0) + 0x20));
                *temp_s0_2 = (char *)av1_s9cln4_002fda10_r_0021d208(av1_s9cln4_002fda10_r_00381438(temp_v0_2) + 1);
                av1_s9cln4_002fda10_r_0038131c((*(char ***)((u8 *)(arg0) + 0x20))[var_s4], temp_v0_2);
            }
            var_s4 += 1;
        } while (var_s4 < *(s32 *)((u8 *)(arg0) + 0x18));
    }
    temp_v0_3 = *(u8 **)((u8 *)(arg0) + 0xC);
    *(s32 *)((u8 *)(arg0) + 0x10) = 0;
    ((void (*)(void *))(size_t)(*(u32 *)(temp_v0_3 + 0x5C)))(sub + *(s16 *)(temp_v0_3 + 0x58));
}
