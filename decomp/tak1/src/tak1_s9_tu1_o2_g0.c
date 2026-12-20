#include "ps2_types.h"

void *av1_tu_001939e8(void *arg0) {
    s32 i = 1;
    do { i -= 1; } while (i != -1);
    i = 1;
    do { i -= 1; } while (i != -1);
    i = 1;
    do { i -= 1; } while (i != -1);
    *(s32 *)((u8 *)arg0 + 0) = 0;
    *(s32 *)((u8 *)arg0 + 4) = 0;
    *(s32 *)((u8 *)arg0 + 8) = 0;
    *(s8 *)((u8 *)arg0 + 0xc) = 0;
    *(s32 *)((u8 *)arg0 + 0x18) = 0;
    return arg0;
}

void av1_tu_0014e498(void *arg0) {
    f32 temp_f0;
    f32 var_f1;
    s32 var_v0;
    void *var_a0;
    void *var_a1;
    void *var_v1;
    var_v1 = *((void **) (((u8 *) arg0) + 0x1C));
    var_a1 = (void *) 0;
    var_f1 = 10000.0f;
    var_v0 = 0;
    if (var_v1 != ((void *) 0)) {
        var_a0 = var_v1;
        do {
            var_v1 = *((void **) (((u8 *) var_v1) + 4));
            temp_f0 = *((f32 *) (((u8 *) var_a0) + 0xDC));
            if (temp_f0 > 0.0f) {
                var_v0 += 1;
                if (temp_f0 < var_f1) {
                    var_f1 = temp_f0;
                    var_a1 = var_a0;
                }
            }
            var_a0 = var_v1;
        } while (var_v1 != ((void *) 0));
    }
    if ((var_v0 >= 0x5B) && (var_a1 != ((void *) 0))) {
        *((s32 *) (((u8 *) var_a1) + 0xDC)) = 0;
        *((f32 *) (((u8 *) var_a1) + 0xD4)) = -1.0f;
    }
}
