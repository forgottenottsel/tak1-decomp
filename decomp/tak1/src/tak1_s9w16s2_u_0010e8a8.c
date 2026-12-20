#include "ps2_types.h"

typedef struct {
    f32 x;
    f32 y;
} Av1S9W16S2Vec2;

u8 * av1_s9w16s2_0010e8a8(u8 *a0, u8 *a1) {
    Av1S9W16S2Vec2 tmp;
    f32 x = ((*(f32 *)(a1 + 0x10) - 0.5f) / (2.0f * (*(f32 *)(a1 + 0x8) - 0.5f))) + 0.5f;
    f32 y = ((*(f32 *)(a1 + 0x14) - 0.5f) / (2.0f * (*(f32 *)(a1 + 0xc) - 0.5f))) + 0.5f;
    tmp.x = x;
    tmp.y = y;
    *(Av1S9W16S2Vec2 *)a0 = tmp;
    return a0;
}
