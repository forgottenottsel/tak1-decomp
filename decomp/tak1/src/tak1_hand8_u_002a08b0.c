#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Vec3_2a08b0 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_2a08b0;

typedef struct Light_2a08b0 {
    s32 flags;          /* 0x00 */
    s32 pad04[5];
    Vec3_2a08b0 color;  /* 0x18 */
    s32 pad24[7];
} Light_2a08b0;

typedef struct Node_2a08b0 {
    s32 next;           /* 0x00 */
    s32 pad04[3];
    Light_2a08b0 light; /* 0x10 */
} Node_2a08b0;

typedef struct Lights_2a08b0 {
    s32 pad00[5];
    s32 head;           /* 0x14 */
    s32 pad18[14];
    s32 brightest;      /* 0x50 */
} Lights_2a08b0;

typedef struct Block_2a08b0 {
    ps2_u128 q[4];
} Block_2a08b0;

extern u8 av1_g_00440cd0[];
extern u8 av1_g_00441308[];

#define LIGHTS ((Lights_2a08b0 *)(void *)av1_g_00441308)

static __inline__ f32 vec3_len2(const Vec3_2a08b0 *v) {
    Vec3_2a08b0 sq;
    f32 x = v->x * v->x;
    f32 y = v->y * v->y;
    f32 z = v->z * v->z;
    sq.x = x;
    sq.y = y;
    sq.z = z;
    return sq.x + sq.y + sq.z;
}

/* Finds the brightest active light and copies it to the global light block. */
void func_002A08B0(void) {
    f32 best = 0.0f;
    Node_2a08b0 *node;
    LIGHTS->brightest = 0;
    for (node = (Node_2a08b0 *)PS2_PTR(LIGHTS->head); node != 0; node = (Node_2a08b0 *)PS2_PTR(node->next)) {
        if ((node->light.flags & 5) == 5) {
            f32 power = vec3_len2(&node->light.color);
            if (best < power) {
                best = power;
                LIGHTS->brightest = PS2_ADDR(&node->light);
            }
        }
    }
    if (LIGHTS->brightest != 0) *(Block_2a08b0 *)(void *)av1_g_00440cd0 = *(Block_2a08b0 *)PS2_PTR(LIGHTS->brightest);
}
