/* PS2_VU0J_ */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 p0[0x40]; ps2_u128 position; } Actor;
typedef struct { u8 p0[0x24c]; s32 player; u8 p1[4]; s32 player_count; } World;
typedef struct { u8 p0[0x50]; ps2_u128 position; u8 p1[0x80]; f32 event_time; u8 p2[0x78]; u8 name[0x64]; s32 event; } Cutscene;
extern u8 av1_g_00420b18[];
extern s32 av1_g_00421f38;
extern void av1_fn_0010b388(void *self);
extern s32 av1_fn_0010b390(void *self, s32 a1, s32 a2, s32 a3);
extern s32 av1_fn_0010b550(void *self);
extern s32 av1_fn_0010c550(void *self);
extern s32 av1_fn_0010cbc8(void *self);
extern void av1_fn_002880b0(void *name, const void *position, s32 a2, s32 a3);
extern s32 av1_fn_003854b0(const void *text, const void *suffix);
static __inline__ World *world(void) { return (World *)PS2_PTR(av1_g_00421f38); }
static __inline__ Actor *first_player(const World *w) { return w->player_count ? (Actor *)PS2_PTR(w->player) : 0; }

/* Runs every cutscene event that is due at the given time; returns 0 when the script stops. */
s32 func_0010AF38(Cutscene *self, f32 time) {
    while (self->event_time <= time) {
        if (av1_fn_0010cbc8(self) == 0) return 0;
        switch (self->event) {
        case 6:
            if (av1_fn_0010c550(self) == 0) return 0;
            break;
        case 7:
            self->position = first_player(world())->position;
            break;
        case 9:
            if (av1_fn_0010b390(self, 28, -1, -1) == 0) return 0;
            if (av1_fn_003854b0(self->name, av1_g_00420b18) == 0) av1_fn_002880b0(self->name, &self->position, 0, 0);
            break;
        default:
            av1_fn_0010b388(self);
            return 0;
        }
        if (av1_fn_0010b550(self) == 0) return 0;
    }
    return 1;
}
