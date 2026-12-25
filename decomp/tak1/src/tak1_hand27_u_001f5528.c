#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x565]; u8 visible; u8 pad566[0x22]; f32 gravity; } Model;
typedef struct { u8 pad0000[0x384]; f32 heading; u8 pad0388[0x3fa0]; s32 model; } Actor;
typedef struct { s32 actor; u8 pad04[0xd8]; u32 flags; } Launcher;
typedef struct { s32 model; f32 x, y, z; } LaunchArgs;
typedef struct { s32 args; } Task;
/* The game's own number: an f32 in the low lane of a quadword. */
typedef struct { ps2_u128 q; } Number;

enum { FLAG_READY = 0x1, FLAG_LAUNCHED = 0x10 };

extern s32 av1_fn_0021f688(const void *function, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2); /* starts a task */
extern void av1_fn_002d24e0(void *from, void *to, f32 degrees, f32 distance);
extern u8 av1_g_001f58c8[];       /* the task that flies the model */
extern const f32 av1_g_0042b864;  /* degrees in a radian */

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))
#define MODEL(self) ((Model *)PS2_PTR(ACTOR(self)->model))
#define ARGS(task) ((LaunchArgs *)PS2_PTR(((const Task *)PS2_PTR(task))->args))

static __inline__ Number vec_x(ps2_u128 v) { Number x; x.q = v; return x; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ void store(f32 *to, Number number) { PS2_MMI_SW_W0(to, number.q); }
static __inline__ void clear(ps2_u128 *v) { ps2_u128 zero; PS2_MMI_ZERO_NV(zero); *v = zero; }

/* Launches the actor's model along its heading: hides it and starts the task that flies it. */
void func_001F5528(Launcher *self) {
    ps2_u128 origin, velocity;
    s32 task;

    clear(&origin);
    self->flags = (self->flags & ~FLAG_READY) | FLAG_LAUNCHED;
    av1_fn_002d24e0(&origin, &velocity, ACTOR(self)->heading * av1_g_0042b864, 0.5f);
    MODEL(self)->gravity = -20.0f;
    MODEL(self)->visible = 0;
    task = av1_fn_0021f688(av1_g_001f58c8, 0, 0x1b000004, 1, 0x1000, 0xc0, 0);
    ARGS(task)->model = ACTOR(self)->model;
    store(&ARGS(task)->x, vec_x(velocity));
    ARGS(task)->y = 6.5f;
    ARGS(task)->z = lane_z(velocity);
}
