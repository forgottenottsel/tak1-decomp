#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 found; s32 pad04[2]; } Total;
typedef struct { u8 pad00[0x3c]; u32 flags; } Entity;
typedef struct { u8 pad000[0x29c]; f32 max_health; } Body;
typedef struct {
    u8 pad000[0x68];
    s32 magic;          /* 0x068 */
    u8 pad06c[0x1f8];
    Total totals[19];   /* 0x264 */
    u8 is_new;          /* 0x348 */
    u8 pad349[0x37];
    s32 body;           /* 0x380 */
} Player;

enum { FEATHER = 8, MAGIC = 10, KEY = 13 };
enum { ENTITY_HIDDEN = 1, ENTITY_OPEN = 2, ENTITY_DOOR = 4 };

#define BODY(self) ((Body *)PS2_PTR((self)->body))

extern s32 av1_gp_00421628;
extern const s32 av1_g_003e3468[];   /* name of the goal for each kind of pickup */
extern const char av1_g_00421c18[];
extern const char av1_g_00420b48[];
extern s32 av1_fn_00123948(s32 goals, s32 name, s32 amount);
extern s32 av1_fn_00123970(s32 goals, const char *group, const char *name, s32 a3, s32 t0, s32 t1);
extern s32 av1_fn_00123990(s32 goals, const char *group, const char *name, s32 a3, s32 t0, s32 t1, s32 previous);
extern void av1_fn_001beb80(s32 body, f32 health);
extern void av1_fn_001c3970(void *player, s32 kind);
extern void av1_fn_001c39d0(void *player, s32 kind);

static __inline__ void count(Player *self, s32 kind, s32 amount) {
    self->totals[kind].found += amount;
    av1_fn_00123948(av1_gp_00421628 + 0x104, av1_g_003e3468[kind], amount);
}
/* Counts a pickup and gives the player what it is worth. */
void func_001C3B80(Player *self, s32 kind) {
    count(self, kind, 1);
    if (kind == MAGIC) self->magic = (self->totals[MAGIC].found + 1) * 500;
    if (kind == FEATHER) {
        BODY(self)->max_health = (f32)(u32)(self->totals[FEATHER].found + 1);
        av1_fn_001beb80(self->body, BODY(self)->max_health);
    }
    if (kind == KEY) {
        s32 door = av1_fn_00123970(av1_gp_00421628 + 0x104, av1_g_00421c18, av1_g_00420b48, 0, 0, 1);
        while (door) {
            Entity *entity = (Entity *)PS2_PTR(door);
            if ((entity->flags & (ENTITY_DOOR | ENTITY_HIDDEN)) == ENTITY_DOOR) entity->flags |= ENTITY_OPEN;
            door = av1_fn_00123990(av1_gp_00421628 + 0x104, av1_g_00421c18, av1_g_00420b48, 0, 0, 1, door);
        }
    }
    av1_fn_001c3970(self, kind);
    av1_fn_001c39d0(self, kind);
    self->is_new = 0;
}
