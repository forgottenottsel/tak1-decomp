#include "ps2_types.h"

extern s32 av1_s9w17s1_fn_0028b9a8(void *a0);
extern u8 av1_s9w17s1_g_0044117c[];
extern void *av1_s9w17s1_g_00441188;
extern void av1_s9w17s1_fn_0021f1c8(void *a0, void *a1);
extern void av1_s9w17s1_fn_0021f390(void *a0, void *a1);
extern void av1_s9w17s1_fn_0028b8c8(s32 a0, s32 a1);

void av1_s9w17s1_0028b818(s32 arg0) {
    void *var_s1;
    u8 *p;

    var_s1 = av1_s9w17s1_g_00441188;
    while (var_s1 != NULL && arg0 != *(s32 *)((u8 *)var_s1 + 4)) {
        var_s1 = *(void **)var_s1;
    }
    if (var_s1 != NULL) {
        if (*(void **)((u8 *)var_s1 + 0xC) != NULL) {
            do {
                av1_s9w17s1_fn_0028b8c8(arg0, *(s32 *)((u8 *)(*(void **)((u8 *)var_s1 + 0xC)) + 4));
            } while (*(void **)((u8 *)var_s1 + 0xC) != NULL);
        }
        av1_s9w17s1_fn_0028b9a8(var_s1);
        p = av1_s9w17s1_g_0044117c + 0xC;
        av1_s9w17s1_fn_0021f1c8(p, var_s1);
        av1_s9w17s1_fn_0021f390(p - 0xC, var_s1);
    }
}
