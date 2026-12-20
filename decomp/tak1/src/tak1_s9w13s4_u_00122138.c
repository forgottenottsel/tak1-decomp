#include "ps2_types.h"

typedef struct Av1S9W13S4_4 {
    u8 b[4];
} Av1S9W13S4_4;

extern u8 av1_s9w13s4_g_00421b58[];
extern void av1_s9w13s4_fn_00250320(f32 val);
extern void av1_s9w13s4_fn_00250330(f32 val);
extern void av1_s9w13s4_fn_00250350(f32 val);
extern void av1_s9w13s4_fn_00250360(f32 val);
extern void av1_s9w13s4_fn_00250370(u8 val);
extern void av1_s9w13s4_fn_00250380();
extern void av1_s9w13s4_fn_002503a8(u32 val);
extern void av1_s9w13s4_fn_002503b8(f32 val);
extern void av1_s9w13s4_fn_002503c8();

s32 av1_s9w13s4_00122138(void) {
    Av1S9W13S4_4 col;

    col = *(Av1S9W13S4_4 *)av1_s9w13s4_g_00421b58;
    av1_s9w13s4_fn_00250320(0.05f);
    av1_s9w13s4_fn_00250330(500.0f);
    {
        Av1S9W13S4_4 c;
        c = col;
        av1_s9w13s4_fn_002503c8(c);
    }
    av1_s9w13s4_fn_00250370(1);
    av1_s9w13s4_fn_00250350(200.0f);
    av1_s9w13s4_fn_00250360(500.0f);
    av1_s9w13s4_fn_002503a8(0);
    av1_s9w13s4_fn_002503b8(0.8f);
    {
        Av1S9W13S4_4 c;
        c = col;
        av1_s9w13s4_fn_00250380(c);
    }
    return 1;
}
