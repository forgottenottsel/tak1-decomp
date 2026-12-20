#include "ps2_types.h"

extern s32 av1_c1k_fn_00286d38(void *obj, void *dst, s32 len);
extern u8 av1_c1k_g_0040ee38[];
extern void *av1_c1k_fn_0021d208(s32 a0);
extern void *av1_c1k_fn_002867a0(void *a0, s32 a1, s32 a2);
extern void av1_c1k_fn_00209e58(void *a0, s32 a1);
extern void av1_c1k_fn_0021d2b8(void *a0);
extern void av1_c1k_fn_0021d348(void *a0);
extern void av1_c1k_fn_00286720(void *a0, s32 a1);
extern void av1_c1k_fn_002fdfb8(void *a0, s32 a1);

void av1_c1k_0020c8a8(u8 *arg0, s32 arg1) {
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    s32 temp_v1;
    u32 temp_v1_3;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v1_2;

    *(u8 **)(arg0 + 0x30) = av1_c1k_g_0040ee38;
    if (*(u8 *)(arg0 + 0x44) != 0) {
        temp_s0 = *(u8 **)(arg0 + 0x40);
        if (temp_s0 != NULL) {
            if (*(u8 **)(temp_s0 + 0) != NULL) {
                temp_v0 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0 + 0xC))(temp_s0 + *(s16 *)(temp_v0 + 8), 2);
                temp_a2 = *(u8 **)(temp_s0 + 0);
                if (*(s32 *)(temp_s0 + 0xC) == *(s32 *)(temp_a2 + 0xC)) {
                    temp_a0_2 = *(u32 *)(temp_s0 + 4);
                    *(u32 *)(temp_a2 + 0x10) = temp_a0_2;
                    if (temp_a0_2 == 0xFFFFFFFFU) {
                        *(s32 *)(temp_a2 + 0xC) = 0;
                    } else {
                        temp_v0_2 = *(u8 **)(temp_a2 + 0) + temp_a0_2;
                        temp_v1 = *(s32 *)(temp_v0_2 + 0xC);
                        *(s32 *)(temp_a2 + 0xC) = temp_v1;
                        *(s32 *)(temp_v0_2 + 8) = temp_v1;
                    }
                } else {
                    *(u32 *)(*(u8 **)(temp_a2 + 0) + *(u32 *)(temp_s0 + 8) + 4) = *(u32 *)(temp_s0 + 4);
                    temp_a0 = *(u32 *)(temp_s0 + 4);
                    if (temp_a0 != 0xFFFFFFFFU) {
                        *(u32 *)(*(u8 **)(temp_a2 + 0) + temp_a0 + 8) = *(u32 *)(temp_s0 + 8);
                    }
                }
            } else {
                temp_v0_3 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0_3 + 0xC))(temp_s0 + *(s16 *)(temp_v0_3 + 8), 3);
            }
        }
    }
    temp_v0_4 = *(u8 **)(arg0 + 0x48);
    temp_s1 = arg0 + 0x48;
    if (temp_v0_4 != NULL) {
        temp_s0_2 = *(u8 **)(temp_v0_4 + 0);
        if (temp_s1 == *(u8 **)(temp_s0_2 + 0x2C)) {
            *(u8 **)(temp_s0_2 + 0x2C) = *(u8 **)(temp_s1 + 4);
        }
        *(u8 **)(*(u8 **)(temp_s1 + 4) + 8) = *(u8 **)(temp_s1 + 8);
        temp_v1_2 = *(u8 **)(temp_s1 + 8);
        if (temp_v1_2 != NULL) {
            *(u8 **)(temp_v1_2 + 4) = *(u8 **)(temp_s1 + 4);
        }
        temp_a2_2 = *(u8 **)(arg0 + 0x48);
        temp_v0_5 = *(u8 **)(temp_a2_2 + 0x10);
        (*(void (**)(u8 *, s32))(temp_v0_5 + 0xC))(temp_a2_2 + *(s16 *)(temp_v0_5 + 8), 2);
        temp_a2_3 = *(u8 **)(arg0 + 0x48);
        if (*(s32 *)(temp_a2_3 + 0xC) == *(s32 *)(temp_s0_2 + 0xC)) {
            temp_v1_3 = *(u32 *)(temp_a2_3 + 4);
            *(u32 *)(temp_s0_2 + 0x10) = temp_v1_3;
            if (temp_v1_3 == 0xFFFFFFFFU) {
                *(s32 *)(temp_s0_2 + 0xC) = 0;
            } else {
                u8 *v0 = *(u8 **)(temp_s0_2 + 0) + temp_v1_3;
                s32 v1 = *(s32 *)(v0 + 0xC);
                *(s32 *)(temp_s0_2 + 0xC) = v1;
                *(s32 *)(v0 + 8) = v1;
            }
        } else {
            *(u32 *)(*(u8 **)(temp_s0_2 + 0) + *(u32 *)(temp_a2_3 + 8) + 4) = *(u32 *)(temp_a2_3 + 4);
            temp_a0_3 = *(u32 *)(temp_a2_3 + 4);
            if (temp_a0_3 != 0xFFFFFFFFU) {
                *(u32 *)(*(u8 **)(temp_s0_2 + 0) + temp_a0_3 + 8) = *(u32 *)(temp_a2_3 + 8);
            }
        }
        *(u32 *)(temp_s1 + 4) = 0;
        *(u32 *)(temp_s1 + 8) = 0;
        *(u32 *)(temp_s1 + 0xC) = 0;
        *(u32 *)(temp_s1 + 0x10) = 0xFFFFFFFFU;
        *(u32 *)(temp_s1 + 0) = 0;
    }
    if (arg1 & 1) {
        av1_c1k_fn_0021d2b8(arg0);
    }
}
void av1_c1k_0020cac8(u8 *arg0, s32 arg1) {
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    s32 temp_v1;
    u32 temp_v1_3;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v1_2;

    *(u8 **)(arg0 + 0x30) = av1_c1k_g_0040ee38;
    if (*(u8 *)(arg0 + 0x44) != 0) {
        temp_s0 = *(u8 **)(arg0 + 0x40);
        if (temp_s0 != NULL) {
            if (*(u8 **)(temp_s0 + 0) != NULL) {
                temp_v0 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0 + 0xC))(temp_s0 + *(s16 *)(temp_v0 + 8), 2);
                temp_a2 = *(u8 **)(temp_s0 + 0);
                if (*(s32 *)(temp_s0 + 0xC) == *(s32 *)(temp_a2 + 0xC)) {
                    temp_a0_2 = *(u32 *)(temp_s0 + 4);
                    *(u32 *)(temp_a2 + 0x10) = temp_a0_2;
                    if (temp_a0_2 == 0xFFFFFFFFU) {
                        *(s32 *)(temp_a2 + 0xC) = 0;
                    } else {
                        temp_v0_2 = *(u8 **)(temp_a2 + 0) + temp_a0_2;
                        temp_v1 = *(s32 *)(temp_v0_2 + 0xC);
                        *(s32 *)(temp_a2 + 0xC) = temp_v1;
                        *(s32 *)(temp_v0_2 + 8) = temp_v1;
                    }
                } else {
                    *(u32 *)(*(u8 **)(temp_a2 + 0) + *(u32 *)(temp_s0 + 8) + 4) = *(u32 *)(temp_s0 + 4);
                    temp_a0 = *(u32 *)(temp_s0 + 4);
                    if (temp_a0 != 0xFFFFFFFFU) {
                        *(u32 *)(*(u8 **)(temp_a2 + 0) + temp_a0 + 8) = *(u32 *)(temp_s0 + 8);
                    }
                }
            } else {
                temp_v0_3 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0_3 + 0xC))(temp_s0 + *(s16 *)(temp_v0_3 + 8), 3);
            }
        }
    }
    temp_v0_4 = *(u8 **)(arg0 + 0x48);
    temp_s1 = arg0 + 0x48;
    if (temp_v0_4 != NULL) {
        temp_s0_2 = *(u8 **)(temp_v0_4 + 0);
        if (temp_s1 == *(u8 **)(temp_s0_2 + 0x2C)) {
            *(u8 **)(temp_s0_2 + 0x2C) = *(u8 **)(temp_s1 + 4);
        }
        *(u8 **)(*(u8 **)(temp_s1 + 4) + 8) = *(u8 **)(temp_s1 + 8);
        temp_v1_2 = *(u8 **)(temp_s1 + 8);
        if (temp_v1_2 != NULL) {
            *(u8 **)(temp_v1_2 + 4) = *(u8 **)(temp_s1 + 4);
        }
        temp_a2_2 = *(u8 **)(arg0 + 0x48);
        temp_v0_5 = *(u8 **)(temp_a2_2 + 0x10);
        (*(void (**)(u8 *, s32))(temp_v0_5 + 0xC))(temp_a2_2 + *(s16 *)(temp_v0_5 + 8), 2);
        temp_a2_3 = *(u8 **)(arg0 + 0x48);
        if (*(s32 *)(temp_a2_3 + 0xC) == *(s32 *)(temp_s0_2 + 0xC)) {
            temp_v1_3 = *(u32 *)(temp_a2_3 + 4);
            *(u32 *)(temp_s0_2 + 0x10) = temp_v1_3;
            if (temp_v1_3 == 0xFFFFFFFFU) {
                *(s32 *)(temp_s0_2 + 0xC) = 0;
            } else {
                u8 *v0 = *(u8 **)(temp_s0_2 + 0) + temp_v1_3;
                s32 v1 = *(s32 *)(v0 + 0xC);
                *(s32 *)(temp_s0_2 + 0xC) = v1;
                *(s32 *)(v0 + 8) = v1;
            }
        } else {
            *(u32 *)(*(u8 **)(temp_s0_2 + 0) + *(u32 *)(temp_a2_3 + 8) + 4) = *(u32 *)(temp_a2_3 + 4);
            temp_a0_3 = *(u32 *)(temp_a2_3 + 4);
            if (temp_a0_3 != 0xFFFFFFFFU) {
                *(u32 *)(*(u8 **)(temp_s0_2 + 0) + temp_a0_3 + 8) = *(u32 *)(temp_a2_3 + 8);
            }
        }
        *(u32 *)(temp_s1 + 4) = 0;
        *(u32 *)(temp_s1 + 8) = 0;
        *(u32 *)(temp_s1 + 0xC) = 0;
        *(u32 *)(temp_s1 + 0x10) = 0xFFFFFFFFU;
        *(u32 *)(temp_s1 + 0) = 0;
    }
    if (arg1 & 1) {
        av1_c1k_fn_0021d2b8(arg0);
    }
}
void av1_c1k_0020cee0(u8 *arg0, s32 arg1) {
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    s32 temp_v1;
    u32 temp_v1_3;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v1_2;

    *(u8 **)(arg0 + 0x30) = av1_c1k_g_0040ee38;
    if (*(u8 *)(arg0 + 0x44) != 0) {
        temp_s0 = *(u8 **)(arg0 + 0x40);
        if (temp_s0 != NULL) {
            if (*(u8 **)(temp_s0 + 0) != NULL) {
                temp_v0 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0 + 0xC))(temp_s0 + *(s16 *)(temp_v0 + 8), 2);
                temp_a2 = *(u8 **)(temp_s0 + 0);
                if (*(s32 *)(temp_s0 + 0xC) == *(s32 *)(temp_a2 + 0xC)) {
                    temp_a0_2 = *(u32 *)(temp_s0 + 4);
                    *(u32 *)(temp_a2 + 0x10) = temp_a0_2;
                    if (temp_a0_2 == 0xFFFFFFFFU) {
                        *(s32 *)(temp_a2 + 0xC) = 0;
                    } else {
                        temp_v0_2 = *(u8 **)(temp_a2 + 0) + temp_a0_2;
                        temp_v1 = *(s32 *)(temp_v0_2 + 0xC);
                        *(s32 *)(temp_a2 + 0xC) = temp_v1;
                        *(s32 *)(temp_v0_2 + 8) = temp_v1;
                    }
                } else {
                    *(u32 *)(*(u8 **)(temp_a2 + 0) + *(u32 *)(temp_s0 + 8) + 4) = *(u32 *)(temp_s0 + 4);
                    temp_a0 = *(u32 *)(temp_s0 + 4);
                    if (temp_a0 != 0xFFFFFFFFU) {
                        *(u32 *)(*(u8 **)(temp_a2 + 0) + temp_a0 + 8) = *(u32 *)(temp_s0 + 8);
                    }
                }
            } else {
                temp_v0_3 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0_3 + 0xC))(temp_s0 + *(s16 *)(temp_v0_3 + 8), 3);
            }
        }
    }
    temp_v0_4 = *(u8 **)(arg0 + 0x48);
    temp_s1 = arg0 + 0x48;
    if (temp_v0_4 != NULL) {
        temp_s0_2 = *(u8 **)(temp_v0_4 + 0);
        if (temp_s1 == *(u8 **)(temp_s0_2 + 0x2C)) {
            *(u8 **)(temp_s0_2 + 0x2C) = *(u8 **)(temp_s1 + 4);
        }
        *(u8 **)(*(u8 **)(temp_s1 + 4) + 8) = *(u8 **)(temp_s1 + 8);
        temp_v1_2 = *(u8 **)(temp_s1 + 8);
        if (temp_v1_2 != NULL) {
            *(u8 **)(temp_v1_2 + 4) = *(u8 **)(temp_s1 + 4);
        }
        temp_a2_2 = *(u8 **)(arg0 + 0x48);
        temp_v0_5 = *(u8 **)(temp_a2_2 + 0x10);
        (*(void (**)(u8 *, s32))(temp_v0_5 + 0xC))(temp_a2_2 + *(s16 *)(temp_v0_5 + 8), 2);
        temp_a2_3 = *(u8 **)(arg0 + 0x48);
        if (*(s32 *)(temp_a2_3 + 0xC) == *(s32 *)(temp_s0_2 + 0xC)) {
            temp_v1_3 = *(u32 *)(temp_a2_3 + 4);
            *(u32 *)(temp_s0_2 + 0x10) = temp_v1_3;
            if (temp_v1_3 == 0xFFFFFFFFU) {
                *(s32 *)(temp_s0_2 + 0xC) = 0;
            } else {
                u8 *v0 = *(u8 **)(temp_s0_2 + 0) + temp_v1_3;
                s32 v1 = *(s32 *)(v0 + 0xC);
                *(s32 *)(temp_s0_2 + 0xC) = v1;
                *(s32 *)(v0 + 8) = v1;
            }
        } else {
            *(u32 *)(*(u8 **)(temp_s0_2 + 0) + *(u32 *)(temp_a2_3 + 8) + 4) = *(u32 *)(temp_a2_3 + 4);
            temp_a0_3 = *(u32 *)(temp_a2_3 + 4);
            if (temp_a0_3 != 0xFFFFFFFFU) {
                *(u32 *)(*(u8 **)(temp_s0_2 + 0) + temp_a0_3 + 8) = *(u32 *)(temp_a2_3 + 8);
            }
        }
        *(u32 *)(temp_s1 + 4) = 0;
        *(u32 *)(temp_s1 + 8) = 0;
        *(u32 *)(temp_s1 + 0xC) = 0;
        *(u32 *)(temp_s1 + 0x10) = 0xFFFFFFFFU;
        *(u32 *)(temp_s1 + 0) = 0;
    }
    if (arg1 & 1) {
        av1_c1k_fn_0021d2b8(arg0);
    }
}
void av1_c1k_0020d1c8(u8 *arg0, s32 arg1) {
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    s32 temp_v1;
    u32 temp_v1_3;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v1_2;

    *(u8 **)(arg0 + 0x30) = av1_c1k_g_0040ee38;
    if (*(u8 *)(arg0 + 0x44) != 0) {
        temp_s0 = *(u8 **)(arg0 + 0x40);
        if (temp_s0 != NULL) {
            if (*(u8 **)(temp_s0 + 0) != NULL) {
                temp_v0 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0 + 0xC))(temp_s0 + *(s16 *)(temp_v0 + 8), 2);
                temp_a2 = *(u8 **)(temp_s0 + 0);
                if (*(s32 *)(temp_s0 + 0xC) == *(s32 *)(temp_a2 + 0xC)) {
                    temp_a0_2 = *(u32 *)(temp_s0 + 4);
                    *(u32 *)(temp_a2 + 0x10) = temp_a0_2;
                    if (temp_a0_2 == 0xFFFFFFFFU) {
                        *(s32 *)(temp_a2 + 0xC) = 0;
                    } else {
                        temp_v0_2 = *(u8 **)(temp_a2 + 0) + temp_a0_2;
                        temp_v1 = *(s32 *)(temp_v0_2 + 0xC);
                        *(s32 *)(temp_a2 + 0xC) = temp_v1;
                        *(s32 *)(temp_v0_2 + 8) = temp_v1;
                    }
                } else {
                    *(u32 *)(*(u8 **)(temp_a2 + 0) + *(u32 *)(temp_s0 + 8) + 4) = *(u32 *)(temp_s0 + 4);
                    temp_a0 = *(u32 *)(temp_s0 + 4);
                    if (temp_a0 != 0xFFFFFFFFU) {
                        *(u32 *)(*(u8 **)(temp_a2 + 0) + temp_a0 + 8) = *(u32 *)(temp_s0 + 8);
                    }
                }
            } else {
                temp_v0_3 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0_3 + 0xC))(temp_s0 + *(s16 *)(temp_v0_3 + 8), 3);
            }
        }
    }
    temp_v0_4 = *(u8 **)(arg0 + 0x48);
    temp_s1 = arg0 + 0x48;
    if (temp_v0_4 != NULL) {
        temp_s0_2 = *(u8 **)(temp_v0_4 + 0);
        if (temp_s1 == *(u8 **)(temp_s0_2 + 0x2C)) {
            *(u8 **)(temp_s0_2 + 0x2C) = *(u8 **)(temp_s1 + 4);
        }
        *(u8 **)(*(u8 **)(temp_s1 + 4) + 8) = *(u8 **)(temp_s1 + 8);
        temp_v1_2 = *(u8 **)(temp_s1 + 8);
        if (temp_v1_2 != NULL) {
            *(u8 **)(temp_v1_2 + 4) = *(u8 **)(temp_s1 + 4);
        }
        temp_a2_2 = *(u8 **)(arg0 + 0x48);
        temp_v0_5 = *(u8 **)(temp_a2_2 + 0x10);
        (*(void (**)(u8 *, s32))(temp_v0_5 + 0xC))(temp_a2_2 + *(s16 *)(temp_v0_5 + 8), 2);
        temp_a2_3 = *(u8 **)(arg0 + 0x48);
        if (*(s32 *)(temp_a2_3 + 0xC) == *(s32 *)(temp_s0_2 + 0xC)) {
            temp_v1_3 = *(u32 *)(temp_a2_3 + 4);
            *(u32 *)(temp_s0_2 + 0x10) = temp_v1_3;
            if (temp_v1_3 == 0xFFFFFFFFU) {
                *(s32 *)(temp_s0_2 + 0xC) = 0;
            } else {
                u8 *v0 = *(u8 **)(temp_s0_2 + 0) + temp_v1_3;
                s32 v1 = *(s32 *)(v0 + 0xC);
                *(s32 *)(temp_s0_2 + 0xC) = v1;
                *(s32 *)(v0 + 8) = v1;
            }
        } else {
            *(u32 *)(*(u8 **)(temp_s0_2 + 0) + *(u32 *)(temp_a2_3 + 8) + 4) = *(u32 *)(temp_a2_3 + 4);
            temp_a0_3 = *(u32 *)(temp_a2_3 + 4);
            if (temp_a0_3 != 0xFFFFFFFFU) {
                *(u32 *)(*(u8 **)(temp_s0_2 + 0) + temp_a0_3 + 8) = *(u32 *)(temp_a2_3 + 8);
            }
        }
        *(u32 *)(temp_s1 + 4) = 0;
        *(u32 *)(temp_s1 + 8) = 0;
        *(u32 *)(temp_s1 + 0xC) = 0;
        *(u32 *)(temp_s1 + 0x10) = 0xFFFFFFFFU;
        *(u32 *)(temp_s1 + 0) = 0;
    }
    if (arg1 & 1) {
        av1_c1k_fn_0021d2b8(arg0);
    }
}
void av1_c1k_0020f148(u8 *arg0, s32 arg1) {
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    s32 temp_v1;
    u32 temp_v1_3;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v1_2;

    *(u8 **)(arg0 + 0x30) = av1_c1k_g_0040ee38;
    if (*(u8 *)(arg0 + 0x44) != 0) {
        temp_s0 = *(u8 **)(arg0 + 0x40);
        if (temp_s0 != NULL) {
            if (*(u8 **)(temp_s0 + 0) != NULL) {
                temp_v0 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0 + 0xC))(temp_s0 + *(s16 *)(temp_v0 + 8), 2);
                temp_a2 = *(u8 **)(temp_s0 + 0);
                if (*(s32 *)(temp_s0 + 0xC) == *(s32 *)(temp_a2 + 0xC)) {
                    temp_a0_2 = *(u32 *)(temp_s0 + 4);
                    *(u32 *)(temp_a2 + 0x10) = temp_a0_2;
                    if (temp_a0_2 == 0xFFFFFFFFU) {
                        *(s32 *)(temp_a2 + 0xC) = 0;
                    } else {
                        temp_v0_2 = *(u8 **)(temp_a2 + 0) + temp_a0_2;
                        temp_v1 = *(s32 *)(temp_v0_2 + 0xC);
                        *(s32 *)(temp_a2 + 0xC) = temp_v1;
                        *(s32 *)(temp_v0_2 + 8) = temp_v1;
                    }
                } else {
                    *(u32 *)(*(u8 **)(temp_a2 + 0) + *(u32 *)(temp_s0 + 8) + 4) = *(u32 *)(temp_s0 + 4);
                    temp_a0 = *(u32 *)(temp_s0 + 4);
                    if (temp_a0 != 0xFFFFFFFFU) {
                        *(u32 *)(*(u8 **)(temp_a2 + 0) + temp_a0 + 8) = *(u32 *)(temp_s0 + 8);
                    }
                }
            } else {
                temp_v0_3 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0_3 + 0xC))(temp_s0 + *(s16 *)(temp_v0_3 + 8), 3);
            }
        }
    }
    temp_v0_4 = *(u8 **)(arg0 + 0x48);
    temp_s1 = arg0 + 0x48;
    if (temp_v0_4 != NULL) {
        temp_s0_2 = *(u8 **)(temp_v0_4 + 0);
        if (temp_s1 == *(u8 **)(temp_s0_2 + 0x2C)) {
            *(u8 **)(temp_s0_2 + 0x2C) = *(u8 **)(temp_s1 + 4);
        }
        *(u8 **)(*(u8 **)(temp_s1 + 4) + 8) = *(u8 **)(temp_s1 + 8);
        temp_v1_2 = *(u8 **)(temp_s1 + 8);
        if (temp_v1_2 != NULL) {
            *(u8 **)(temp_v1_2 + 4) = *(u8 **)(temp_s1 + 4);
        }
        temp_a2_2 = *(u8 **)(arg0 + 0x48);
        temp_v0_5 = *(u8 **)(temp_a2_2 + 0x10);
        (*(void (**)(u8 *, s32))(temp_v0_5 + 0xC))(temp_a2_2 + *(s16 *)(temp_v0_5 + 8), 2);
        temp_a2_3 = *(u8 **)(arg0 + 0x48);
        if (*(s32 *)(temp_a2_3 + 0xC) == *(s32 *)(temp_s0_2 + 0xC)) {
            temp_v1_3 = *(u32 *)(temp_a2_3 + 4);
            *(u32 *)(temp_s0_2 + 0x10) = temp_v1_3;
            if (temp_v1_3 == 0xFFFFFFFFU) {
                *(s32 *)(temp_s0_2 + 0xC) = 0;
            } else {
                u8 *v0 = *(u8 **)(temp_s0_2 + 0) + temp_v1_3;
                s32 v1 = *(s32 *)(v0 + 0xC);
                *(s32 *)(temp_s0_2 + 0xC) = v1;
                *(s32 *)(v0 + 8) = v1;
            }
        } else {
            *(u32 *)(*(u8 **)(temp_s0_2 + 0) + *(u32 *)(temp_a2_3 + 8) + 4) = *(u32 *)(temp_a2_3 + 4);
            temp_a0_3 = *(u32 *)(temp_a2_3 + 4);
            if (temp_a0_3 != 0xFFFFFFFFU) {
                *(u32 *)(*(u8 **)(temp_s0_2 + 0) + temp_a0_3 + 8) = *(u32 *)(temp_a2_3 + 8);
            }
        }
        *(u32 *)(temp_s1 + 4) = 0;
        *(u32 *)(temp_s1 + 8) = 0;
        *(u32 *)(temp_s1 + 0xC) = 0;
        *(u32 *)(temp_s1 + 0x10) = 0xFFFFFFFFU;
        *(u32 *)(temp_s1 + 0) = 0;
    }
    if (arg1 & 1) {
        av1_c1k_fn_0021d2b8(arg0);
    }
}
void av1_c1k_0032fed0(u8 *arg0, s32 arg1) {
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    s32 temp_v1;
    u32 temp_v1_3;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v1_2;

    *(u8 **)(arg0 + 0x30) = av1_c1k_g_0040ee38;
    if (*(u8 *)(arg0 + 0x44) != 0) {
        temp_s0 = *(u8 **)(arg0 + 0x40);
        if (temp_s0 != NULL) {
            if (*(u8 **)(temp_s0 + 0) != NULL) {
                temp_v0 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0 + 0xC))(temp_s0 + *(s16 *)(temp_v0 + 8), 2);
                temp_a2 = *(u8 **)(temp_s0 + 0);
                if (*(s32 *)(temp_s0 + 0xC) == *(s32 *)(temp_a2 + 0xC)) {
                    temp_a0_2 = *(u32 *)(temp_s0 + 4);
                    *(u32 *)(temp_a2 + 0x10) = temp_a0_2;
                    if (temp_a0_2 == 0xFFFFFFFFU) {
                        *(s32 *)(temp_a2 + 0xC) = 0;
                    } else {
                        temp_v0_2 = *(u8 **)(temp_a2 + 0) + temp_a0_2;
                        temp_v1 = *(s32 *)(temp_v0_2 + 0xC);
                        *(s32 *)(temp_a2 + 0xC) = temp_v1;
                        *(s32 *)(temp_v0_2 + 8) = temp_v1;
                    }
                } else {
                    *(u32 *)(*(u8 **)(temp_a2 + 0) + *(u32 *)(temp_s0 + 8) + 4) = *(u32 *)(temp_s0 + 4);
                    temp_a0 = *(u32 *)(temp_s0 + 4);
                    if (temp_a0 != 0xFFFFFFFFU) {
                        *(u32 *)(*(u8 **)(temp_a2 + 0) + temp_a0 + 8) = *(u32 *)(temp_s0 + 8);
                    }
                }
            } else {
                temp_v0_3 = *(u8 **)(temp_s0 + 0x10);
                (*(void (**)(u8 *, s32))(temp_v0_3 + 0xC))(temp_s0 + *(s16 *)(temp_v0_3 + 8), 3);
            }
        }
    }
    temp_v0_4 = *(u8 **)(arg0 + 0x48);
    temp_s1 = arg0 + 0x48;
    if (temp_v0_4 != NULL) {
        temp_s0_2 = *(u8 **)(temp_v0_4 + 0);
        if (temp_s1 == *(u8 **)(temp_s0_2 + 0x2C)) {
            *(u8 **)(temp_s0_2 + 0x2C) = *(u8 **)(temp_s1 + 4);
        }
        *(u8 **)(*(u8 **)(temp_s1 + 4) + 8) = *(u8 **)(temp_s1 + 8);
        temp_v1_2 = *(u8 **)(temp_s1 + 8);
        if (temp_v1_2 != NULL) {
            *(u8 **)(temp_v1_2 + 4) = *(u8 **)(temp_s1 + 4);
        }
        temp_a2_2 = *(u8 **)(arg0 + 0x48);
        temp_v0_5 = *(u8 **)(temp_a2_2 + 0x10);
        (*(void (**)(u8 *, s32))(temp_v0_5 + 0xC))(temp_a2_2 + *(s16 *)(temp_v0_5 + 8), 2);
        temp_a2_3 = *(u8 **)(arg0 + 0x48);
        if (*(s32 *)(temp_a2_3 + 0xC) == *(s32 *)(temp_s0_2 + 0xC)) {
            temp_v1_3 = *(u32 *)(temp_a2_3 + 4);
            *(u32 *)(temp_s0_2 + 0x10) = temp_v1_3;
            if (temp_v1_3 == 0xFFFFFFFFU) {
                *(s32 *)(temp_s0_2 + 0xC) = 0;
            } else {
                u8 *v0 = *(u8 **)(temp_s0_2 + 0) + temp_v1_3;
                s32 v1 = *(s32 *)(v0 + 0xC);
                *(s32 *)(temp_s0_2 + 0xC) = v1;
                *(s32 *)(v0 + 8) = v1;
            }
        } else {
            *(u32 *)(*(u8 **)(temp_s0_2 + 0) + *(u32 *)(temp_a2_3 + 8) + 4) = *(u32 *)(temp_a2_3 + 4);
            temp_a0_3 = *(u32 *)(temp_a2_3 + 4);
            if (temp_a0_3 != 0xFFFFFFFFU) {
                *(u32 *)(*(u8 **)(temp_s0_2 + 0) + temp_a0_3 + 8) = *(u32 *)(temp_a2_3 + 8);
            }
        }
        *(u32 *)(temp_s1 + 4) = 0;
        *(u32 *)(temp_s1 + 8) = 0;
        *(u32 *)(temp_s1 + 0xC) = 0;
        *(u32 *)(temp_s1 + 0x10) = 0xFFFFFFFFU;
        *(u32 *)(temp_s1 + 0) = 0;
    }
    if (arg1 & 1) {
        av1_c1k_fn_0021d2b8(arg0);
    }
}
struct Vt209FD0 {
    u8 pad00[0x58];
    s16 d58;
    s16 pad5a;
    void (*fn5c)(void *self);
    u8 pad60[0x10];
    s16 d70;
    s16 pad72;
    void (*fn74)(void *self, void *f, u8 *dst, s32 a3, s32 a4);
};

struct S209FD0 {
    struct Vt209FD0 *vt;
    u8 *f04;
    s32 f08;
    s32 f0c;
    void **f10;
    void **f14;
    void *f18;
};

s32 av1_c1k_00209fd0(void *a0_in, s32 a1) {
    struct S209FD0 *s2 = (struct S209FD0 *)a0_in;
    s32 i0;
    s32 i1;
    s32 j;
    s32 stack0;
    s32 stack4;
    void *s4;

    for (i0 = 0; i0 < s2->f08; i0++) {
        av1_c1k_fn_0021d2b8(s2->f10[i0]);
    }
    if (s2->f10 != NULL) {
        av1_c1k_fn_0021d348(s2->f10);
    }
    s2->f10 = NULL;
    s2->f08 = 0;

    for (i0 = 0; i0 < s2->f0c; i0++) {
        av1_c1k_fn_0021d2b8(s2->f14[i0]);
    }
    if (s2->f14 != NULL) {
        av1_c1k_fn_0021d348(s2->f14);
    }
    s2->f14 = NULL;
    s2->f0c = 0;

    if (s2->f04 != NULL) {
        av1_c1k_fn_0021d348(s2->f04);
        s2->f04 = NULL;
    }

    av1_c1k_fn_00209e58(s2, a1);
    s4 = av1_c1k_fn_002867a0(s2->f18, 0, 0);
    if (s4 == NULL) {
        s2->f0c = 0;
        s2->f08 = 0;
        s2->vt->fn5c((u8 *)s2 + s2->vt->d58);
        return 1;
    }
    av1_c1k_fn_00286d38(s4, &stack0, 4);
    av1_c1k_fn_00286d38(s4, &s2->f08, 4);
    av1_c1k_fn_00286d38(s4, &s2->f0c, 4);
    s2->f10 = (void **)av1_c1k_fn_0021d208(s2->f08 * 4);
    s2->f14 = (void **)av1_c1k_fn_0021d208(s2->f0c * 4);
    for (i1 = 0; i1 < s2->f08; i1++) {
        void **slot;
        u32 off = (u32)i1 * 4U;
        av1_c1k_fn_00286d38(s4, &stack4, 4);
#if defined(__mips__)
        slot = (void **)(off + (u32)s2->f10);
#else
        slot = (void **)((u8 *)s2->f10 + off);
#endif
        *slot = av1_c1k_fn_0021d208(stack4);
        av1_c1k_fn_00286d38(s4, s2->f10[i1], stack4);
    }
    for (i1 = 0; i1 < s2->f0c; i1++) {
        void **slot;
        u32 off = (u32)i1 * 4U;
        av1_c1k_fn_00286d38(s4, &stack4, 4);
#if defined(__mips__)
        slot = (void **)(off + (u32)s2->f14);
#else
        slot = (void **)((u8 *)s2->f14 + off);
#endif
        *slot = av1_c1k_fn_0021d208(stack4);
        av1_c1k_fn_00286d38(s4, s2->f14[i1], stack4);
    }
    s2->f04 = (u8 *)av1_c1k_fn_0021d208(s2->f08 * s2->f0c * 0x28);
    av1_c1k_fn_00286d38(s4, &stack4, 4);
    for (i1 = 0; i1 < s2->f08; i1++) {
        for (j = 0; j < s2->f0c; j++) {
            s2->vt->fn74((u8 *)s2 + s2->vt->d70, s4,
                         s2->f04 + (i1 * s2->f0c + j) * 0x28, stack4, stack0);
        }
    }
    if (s4 != NULL) {
        av1_c1k_fn_00286720(s4, 3);
    }
    s2->vt->fn5c((u8 *)s2 + s2->vt->d58);
    return 1;
}
struct Vt2FE0B0 {
    u8 pad00[0x58];
    s16 d58;
    s16 pad5a;
    void (*fn5c)(void *self);
    u8 pad60[0x10];
    s16 d70;
    s16 pad72;
    void (*fn74)(void *self, void *f, u8 *dst, s32 a3, s32 a4);
};

struct S2FE0B0 {
    struct Vt2FE0B0 *vt;
    u8 *f04;
    s32 f08;
    s32 f0c;
    void **f10;
    void **f14;
    void *f18;
};

s32 av1_c1k_002fe0b0(void *a0_in, s32 a1) {
    struct S2FE0B0 *s2 = (struct S2FE0B0 *)a0_in;
    s32 i0;
    s32 i1;
    s32 j;
    s32 stack0;
    s32 stack4;
    void *s4;

    for (i0 = 0; i0 < s2->f08; i0++) {
        av1_c1k_fn_0021d2b8(s2->f10[i0]);
    }
    if (s2->f10 != NULL) {
        av1_c1k_fn_0021d348(s2->f10);
    }
    s2->f10 = NULL;
    s2->f08 = 0;

    for (i0 = 0; i0 < s2->f0c; i0++) {
        av1_c1k_fn_0021d2b8(s2->f14[i0]);
    }
    if (s2->f14 != NULL) {
        av1_c1k_fn_0021d348(s2->f14);
    }
    s2->f14 = NULL;
    s2->f0c = 0;

    if (s2->f04 != NULL) {
        av1_c1k_fn_0021d348(s2->f04);
        s2->f04 = NULL;
    }

    av1_c1k_fn_002fdfb8(s2, a1);
    s4 = av1_c1k_fn_002867a0(s2->f18, 0, 0);
    if (s4 == NULL) {
        s2->f0c = 0;
        s2->f08 = 0;
        s2->vt->fn5c((u8 *)s2 + s2->vt->d58);
        return 1;
    }
    av1_c1k_fn_00286d38(s4, &stack0, 4);
    av1_c1k_fn_00286d38(s4, &s2->f08, 4);
    av1_c1k_fn_00286d38(s4, &s2->f0c, 4);
    s2->f10 = (void **)av1_c1k_fn_0021d208(s2->f08 * 4);
    s2->f14 = (void **)av1_c1k_fn_0021d208(s2->f0c * 4);
    for (i1 = 0; i1 < s2->f08; i1++) {
        void **slot;
        u32 off = (u32)i1 * 4U;
        av1_c1k_fn_00286d38(s4, &stack4, 4);
#if defined(__mips__)
        slot = (void **)(off + (u32)s2->f10);
#else
        slot = (void **)((u8 *)s2->f10 + off);
#endif
        *slot = av1_c1k_fn_0021d208(stack4);
        av1_c1k_fn_00286d38(s4, s2->f10[i1], stack4);
    }
    for (i1 = 0; i1 < s2->f0c; i1++) {
        void **slot;
        u32 off = (u32)i1 * 4U;
        av1_c1k_fn_00286d38(s4, &stack4, 4);
#if defined(__mips__)
        slot = (void **)(off + (u32)s2->f14);
#else
        slot = (void **)((u8 *)s2->f14 + off);
#endif
        *slot = av1_c1k_fn_0021d208(stack4);
        av1_c1k_fn_00286d38(s4, s2->f14[i1], stack4);
    }
    s2->f04 = (u8 *)av1_c1k_fn_0021d208(s2->f08 * s2->f0c * 0xc);
    av1_c1k_fn_00286d38(s4, &stack4, 4);
    for (i1 = 0; i1 < s2->f08; i1++) {
        for (j = 0; j < s2->f0c; j++) {
            s2->vt->fn74((u8 *)s2 + s2->vt->d70, s4,
                         s2->f04 + (i1 * s2->f0c + j) * 0xc, stack4, stack0);
        }
    }
    if (s4 != NULL) {
        av1_c1k_fn_00286720(s4, 3);
    }
    s2->vt->fn5c((u8 *)s2 + s2->vt->d58);
    return 1;
}
