#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 word_0; s32 word_4; } Callback;

/* A callback with the object it is for. */
typedef struct {
    s32 methods;       /* 0x00 */
    s32 object;        /* 0x04 */
    Callback callback; /* 0x08 */
} Listener;

/* The box around an actor: half its width, then how far it reaches to the front, back, top and bottom. */
typedef struct { f32 half_width, front, back, top, bottom; } Extent;

typedef struct {
    s32 name;          /* 0x00: own copy */
    u8 enabled;        /* 0x04 */
    u8 pad0005[3];
    Extent smallest;   /* 0x08 */
    Extent normal;     /* 0x1c */
    Extent current;    /* 0x30 */
    u8 pad0044[4];
    Listener listener; /* 0x48 */
    s32 script;        /* 0x58 */
    s32 surface;       /* 0x5c */
    u8 pad0060[0x10];
    s32 contact;       /* 0x70 */
    u8 pad0074[4];
    f32 gravity;       /* 0x78 */
    f32 mass;          /* 0x7c */
    f32 blend;         /* 0x80 */
} Collision;

extern s32 av1_g_004283ac[1];      /* the console */
extern u8 av1_g_00422168[];        /* "\\" */
extern u8 av1_g_00425f30[];        /* "UseCollision" */
extern u8 av1_g_003fc478[];        /* "MinCollisionHalfWidth" */
extern u8 av1_g_003fc490[];        /* "MinCollisionFront" */
extern u8 av1_g_003fc4a8[];        /* "MinCollisionBack" */
extern u8 av1_g_00425f40[];        /* "MinCollisionTop" */
extern u8 av1_g_003fc4c0[];        /* "MinCollisionBottom" */
extern u8 av1_g_003fc4d8[];        /* "CollisionHalfWidth" */
extern u8 av1_g_00425f50[];        /* "CollisionFront" */
extern u8 av1_g_00425f60[];        /* "CollisionBack" */
extern u8 av1_g_00425f70[];        /* "CollisionTop" */
extern u8 av1_g_00425f80[];        /* "CollisionBottom" */
extern u8 av1_g_003fc4f0[];        /* "CollisionSurface" */
extern u8 av1_g_00420b48[];        /* default surface name */
extern u8 av1_g_00425f90[];        /* "Mass" */
extern u8 av1_g_00425f98[];        /* "Gravity" */
extern u8 av1_g_00425fa0[];        /* "BlendRatio" */
extern u8 av1_g_00425fb0[];        /* Callback: update */
extern u8 av1_g_00425fb8[];        /* "UpdateCollision" */

extern s32 av1_fn_00381438(const void *text);
extern void *av1_fn_0021d208(u32 size);
extern void av1_fn_0038131c(void *to, const void *from);
extern void av1_fn_00380ef8(void *to, const void *from);
extern void av1_fn_0022a950(void *console, const void *name);
extern void av1_fn_0022ad28(void *console, const void *name, const void *path);
extern void av1_fn_0022bb18(void *console, const void *name, const void *variable, void *value, s32 a4, s32 a5);
extern void av1_fn_001c5d20(void *self, void *value, const void *variable, f32 normal, f32 low, f32 high, s32 a6);
extern void av1_fn_001c5dc8(void *self, void *value, const void *variable, const void *normal, s32 size, s32 a5);
extern void av1_fn_001be138(s32 script, void *listener, const void *event, s32 a3);

static __inline__ void listener_set(Listener *self, void *object, const Callback *callback) {
    self->object = PS2_ADDR(object);
    self->callback = *callback;
}

static __inline__ void set_current(Collision *self, f32 half_width, f32 front, f32 back, f32 top, f32 bottom) {
    self->current.half_width = half_width;
    self->current.front = front;
    self->current.back = back;
    self->current.top = top;
    self->current.bottom = bottom;
}

static __inline__ void collision_listen(Collision *self) {
    Callback update = *(const Callback *)(const void *)av1_g_00425fb0;
    listener_set(&self->listener, self, &update);
    av1_fn_001be138(self->script, &self->listener, av1_g_00425fb8, 0);
}

/* Keeps the name and makes a console group for it. */
static __inline__ void collision_name(Collision *self, const char *name, const char *group) {
    char path[0x80];
    self->name = PS2_ADDR(av1_fn_0021d208(av1_fn_00381438(name) + 1));
    av1_fn_0038131c(PS2_PTR(self->name), name);
    if (group && *group) {
        av1_fn_0038131c(path, group);
        av1_fn_00380ef8(path, av1_g_00422168);
        av1_fn_00380ef8(path, PS2_PTR(self->name));
    } else {
        av1_fn_0038131c(path, PS2_PTR(self->name));
    }
    av1_fn_0022a950(PS2_PTR(av1_g_004283ac[0]), PS2_PTR(self->name));
    av1_fn_0022ad28(PS2_PTR(av1_g_004283ac[0]), PS2_PTR(self->name), path);
    av1_fn_0022bb18(PS2_PTR(av1_g_004283ac[0]), PS2_PTR(self->name), av1_g_00425f30, &self->enabled, -1, 0);
}

/* Sets the collision box up and offers its values on the console, under the name and below the group. */
void func_001C5888(Collision *self, const char *name, const char *group, s32 script) {
    self->enabled = 0;
    if (name && *name) collision_name(self, name, group);
    av1_fn_001c5d20(self, &self->smallest.half_width, av1_g_003fc478, 0.1f, 0.0f, 2.0f, 1);
    av1_fn_001c5d20(self, &self->smallest.front, av1_g_003fc490, 0.1f, 0.0f, 2.0f, 1);
    av1_fn_001c5d20(self, &self->smallest.back, av1_g_003fc4a8, -0.1f, -2.0f, 0.0f, 1);
    av1_fn_001c5d20(self, &self->smallest.top, av1_g_00425f40, 0.75f, 0.5f, 2.5f, 1);
    av1_fn_001c5d20(self, &self->smallest.bottom, av1_g_003fc4c0, 0.25f, -1.5f, 0.5f, 1);
    av1_fn_001c5d20(self, &self->normal.half_width, av1_g_003fc4d8, 0.25f, 0.0f, 2.0f, 1);
    av1_fn_001c5d20(self, &self->normal.front, av1_g_00425f50, 0.25f, 0.0f, 2.0f, 1);
    av1_fn_001c5d20(self, &self->normal.back, av1_g_00425f60, -0.25f, -2.0f, 0.0f, 1);
    av1_fn_001c5d20(self, &self->normal.top, av1_g_00425f70, 1.0f, 0.5f, 2.5f, 1);
    av1_fn_001c5d20(self, &self->normal.bottom, av1_g_00425f80, 0.1f, -1.5f, 0.5f, 1);
    av1_fn_001c5dc8(self, &self->surface, av1_g_003fc4f0, av1_g_00420b48, 20, 1);
    self->contact = -1;
    av1_fn_001c5d20(self, &self->mass, av1_g_00425f90, 1000.0f, 0.0f, 5000.0f, 1);
    av1_fn_001c5d20(self, &self->gravity, av1_g_00425f98, 9.81f, 0.0f, 40.0f, 1);
    av1_fn_001c5d20(self, &self->blend, av1_g_00425fa0, 0.5f, 0.0f, 1.0f, 1);
    set_current(self, self->normal.half_width, self->normal.front, self->normal.back, self->normal.top, self->normal.bottom);
    self->script = script;
    if (script) {
        collision_listen(self);
    }
}
