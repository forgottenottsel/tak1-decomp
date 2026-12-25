#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A number that can be set from text; addresses are 32-bit game addresses. */
typedef struct {
    u32 is_locked : 1;
    u8 pad04[0x3c];
    s32 value;      /* 0x40: where the number is kept */
    s32 reciprocal; /* 0x44: where one divided by it is kept */
    f32 scale;      /* 0x48 */
} Setting;

#define VALUE(setting) (*(f32 *)PS2_PTR((setting)->value))
#define RECIPROCAL(setting) (*(f32 *)PS2_PTR((setting)->reciprocal))

/* atof */
extern f64 av1_fn_00383178(const char *text);

/* Sets the number from a text; returns 0 if it may not be changed. */
s32 func_0022E130(Setting *setting, const char *text) {
    if (setting->is_locked) return 0;
    if (setting->scale == 1.0f) {
        VALUE(setting) = (f32)av1_fn_00383178(text);
    } else {
        VALUE(setting) = (f32)av1_fn_00383178(text) * setting->scale;
    }
    RECIPROCAL(setting) = 1.0f / VALUE(setting);
    return 1;
}
