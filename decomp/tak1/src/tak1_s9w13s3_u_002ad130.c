#include "ps2_types.h"

extern u8 av1_s9w13s3_g_0044112c[];

typedef struct {
    u8 b[4];
} Color4_t;

Color4_t av1_s9w13s3_002ad130(void) {
    Color4_t c = *(Color4_t *)av1_s9w13s3_g_0044112c;
    return c;
}
