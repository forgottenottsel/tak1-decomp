#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x60]; s16 stop_delta; s16 pad62; s32 stop; } Methods;
typedef struct { u8 pad0000[0x30]; s32 methods; u8 pad0034[0x26c]; f32 idle_time; u8 pad02a4[0x4090]; f32 wait; } Body;
typedef struct { s32 body; } State;
typedef struct { s32 pad00; s32 id; } Level;
typedef struct { u8 pad000[0x21c]; s32 level; } World;

enum { LEVEL_VILLAGE = 12 };

#define BODY(self) ((Body *)PS2_PTR((self)->body))

extern s32 av1_gp_00421628;
extern s32 av1_gp_00421f38;
extern f32 av1_g_0043f9bc[];        /* length of this frame in seconds */
extern const char av1_g_00421a58[]; /* names of two goals */
extern const char av1_g_00421bf0[];
extern s32 av1_fn_001238f8(s32 goals, const char *name);
extern s32 av1_fn_001c19a0(s32 body, s32 animation, s32 is_looped, s32 is_blended, s32 start, s32 layer);

static __inline__ void count_to_zero(f32 *time, f32 by) {
    if (*time > 0.0f) {
        *time -= by;
        if (*time < 0.0f) *time = 0.0f;
    } else if (*time < 0.0f) {
        *time += by;
        if (*time > 0.0f) *time = 0.0f;
    }
}
static __inline__ void stop(s32 address, s32 how) {
    const Methods *methods = (const Methods *)PS2_PTR(((const Body *)PS2_PTR(address))->methods);
    PS2_CALLFN(void, (s32, s32), methods->stop)(address + methods->stop_delta, how);
}
static __inline__ s32 level_id(void) { return ((const Level *)PS2_PTR(((const World *)PS2_PTR(av1_gp_00421f38))->level))->id; }
static __inline__ s32 is_reached(const char *name) { return av1_fn_001238f8(av1_gp_00421628 + 0x104, name); }

/* Counts down the wait before the idle animation, then starts the one that fits the story. */
void func_001E68B0(State *self) {
    if (BODY(self)->wait > 0.0f) {
        count_to_zero(&BODY(self)->wait, av1_g_0043f9bc[0]);
        if (BODY(self)->wait == 0.0f) {
            stop(self->body, 0);
            if (level_id() == LEVEL_VILLAGE) {
                s32 first = is_reached(av1_g_00421a58);
                s32 second = is_reached(av1_g_00421bf0);
                if (!first || second) av1_fn_001c19a0(self->body, 0x3e00, 1, 1, 0, 1);
                else av1_fn_001c19a0(self->body, 0x4400, 1, 1, 0, 1);
            } else {
                av1_fn_001c19a0(self->body, 0x3e00, 1, 1, 0, 1);
            }
            BODY(self)->idle_time = 3.0f;
        }
    }
}
