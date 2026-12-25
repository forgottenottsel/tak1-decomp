#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* {value, mask} pairs: an object is of a class when (flags & mask) == value. */
extern s32 av1_gp_0042c840[2];
extern s32 av1_gp_0042c900[2];
extern s32 av1_gp_0042c8c0[2];
extern s32 av1_g_0042c820[2];
extern s32 av1_g_0042ae8c;    /* the surface type table */
extern const u8 av1_g_004256e8[]; /* "CamNoCollide" */
extern s32 av1_fn_002c6370(s32 table, const void *name, s32 len); /* index of a name in a table, or -1 */

typedef struct {
    u8 pad00[0x10];
    s32 owner;      /* 0x10 */
    u8 pad14[0xe8];
    s32 no_collide; /* 0xfc: index of the "CamNoCollide" surface type, -1 until looked up */
} Camera;

typedef struct {
    s32 flags;
    u8 pad004[0xa0];
    s32 body;       /* 0x0a4 */
    u8 pad0a8[0x1c0];
    u32 kind;       /* 0x268 */
} Object;

typedef struct {
    u8 pad00[0x32];
    u8 surface;     /* 0x32 */
} Hit;

static __inline__ s32 is_in_state(s32 state, s32 wanted) { return state == wanted; }

/* Whether the player's word at 0x318 or 0x320 is 0x1f, or the one at 0x18c is set. */
static __inline__ s32 passes_through(s32 player) {
    s32 r = 0;

    if (is_in_state(*(s32 *)PS2_PTR(player + 0x318), 0x1f) ||
        is_in_state(*(s32 *)PS2_PTR(player + 0x320), 0x1f) ||
        *(s32 *)PS2_PTR(player + 0x18c) != 0) {
        r = 1;
    }
    return r & 0xff;
}

/* Collision filter of the camera: returns 1 when it should ignore this hit. */
s32 func_001AFF38(Camera *self, const Object *obj, const Hit *hit) {
    if (passes_through(*(s32 *)PS2_PTR(self->owner + 0x3e48))) return 1;
    if (self->no_collide != -1) {
        if (hit->surface == self->no_collide) return 1;
    } else {
        self->no_collide = av1_fn_002c6370(av1_g_0042ae8c, av1_g_004256e8, -1);
    }
    if (obj == 0) return 0;
    if ((obj->flags & av1_gp_0042c840[1]) == av1_gp_0042c840[0]) return 1;
    if ((obj->flags & av1_gp_0042c900[1]) == av1_gp_0042c900[0]) return 1;
    if ((obj->flags & av1_gp_0042c8c0[1]) == av1_gp_0042c8c0[0]) return 1;
    if (*(u16 *)PS2_PTR(obj->body + 2) & 1) return 1;
    if ((obj->flags & av1_g_0042c820[1]) == av1_g_0042c820[0]) {
        switch (obj->kind) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 10: case 11: case 12: case 13: case 14: case 16:
        case 33: case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 55: case 120: case 121: case 122:
        case 145: case 146: case 147: case 148: case 149: case 151: case 156: case 157: case 161: case 162: case 163:
        case 164: case 166: case 167: case 168: case 169: case 170: case 171: case 172: case 173: case 174: case 175:
        case 176: case 177: case 178: case 179: case 180: case 181: case 182: case 183: case 184: case 185: case 191:
            return 1;
        default:
            return 0;
        }
    }
    return 0;
}
