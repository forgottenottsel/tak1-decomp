#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 heap);
extern void av1_fn_0021f030(void *list, void *context);
extern void av1_fn_0021f078(void *list, void *items, s32 count, s32 size);
extern void *av1_fn_00380e38(void *to, s32 value, s32 size);
/* The angle every instance starts at: pi. */
extern const f32 av1_g_0042b840;
/* "InstancePool" */
extern const char av1_g_00429c98[] __attribute__((aligned(8)));
/* InstancePool */
extern u8 av1_g_004413a0[];

typedef struct { f32 m[4][4]; } Matrix;

/* What the drawing code knows about an instance. */
typedef struct {
    u8 pad_00[4];
    s32 first;      /* 0x04 */
    s32 last;       /* 0x08 */
    u8 pad_0c[0x14];
    char name[0x20] __attribute__((aligned(8))); /* 0x20 */
} Drawable;

typedef struct {
    u8 active;      /* 0x00 */
    u8 pad_01[0xf];
    Matrix matrix;  /* 0x10 */
    u8 pad_50[0x3c];
    f32 scale;      /* 0x8c */
    u8 pad_90[4];
    s32 drawable;   /* 0x94: Drawable * */
    u8 pad_98[0x18];
} Placement;

typedef struct {
    s32 next;       /* 0x00 */
    u8 pad_04[0xc];
    Placement placement; /* 0x10 */
    Drawable drawable;   /* 0xc0 */
} Instance;

typedef struct {
    s32 first, last, count;
} InstanceList;

typedef struct {
    s32 capacity;
    s32 items;           /* 0x04: Instance[] */
    InstanceList unused; /* 0x08 */
    InstanceList used;   /* 0x14 */
} InstancePool;

typedef struct { f32 sine, cosine; } SineCosine;

#define POOL ((InstancePool *)(void *)av1_g_004413a0)

static __inline__ void sine_cosine(SineCosine *r, f32 angle) {
    f32 sine, cosine;
    PS2_VU0J_MICRO2(sine, cosine, 0xd0, angle);
    r->sine = sine;
    r->cosine = cosine;
}

static __inline__ void matrix_turn_y(Matrix *matrix, f32 angle) {
    SineCosine r;
    f32 sine, cosine;
    sine_cosine(&r, angle);
    sine = r.sine;
    cosine = r.cosine;
    matrix->m[0][0] = cosine;
    matrix->m[0][1] = 0.0f;
    matrix->m[0][2] = -sine;
    matrix->m[0][3] = 0.0f;
    matrix->m[1][0] = 0.0f;
    matrix->m[1][1] = 1.0f;
    matrix->m[1][2] = 0.0f;
    matrix->m[1][3] = 0.0f;
    matrix->m[2][0] = sine;
    matrix->m[2][1] = 0.0f;
    matrix->m[2][2] = cosine;
    matrix->m[2][3] = 0.0f;
    matrix->m[3][0] = 0.0f;
    matrix->m[3][1] = 0.0f;
    matrix->m[3][2] = 0.0f;
    matrix->m[3][3] = 1.0f;
}

/* Resets an instance and turns it by `angle` about the vertical axis. */
static __inline__ void instance_clear(Instance *instance, f32 angle) {
    Placement *placement = &instance->placement;
    Drawable *drawable = &instance->drawable;
    av1_fn_00380e38(placement, 0, sizeof(Placement));
    av1_fn_00380e38(drawable, 0, sizeof(Drawable));
    placement->drawable = PS2_ADDR(drawable);
    placement->active = 0;
    __builtin_memcpy(drawable->name, av1_g_00429c98, 13);
    matrix_turn_y(&placement->matrix, angle);
    placement->scale = 1.0f;
    drawable->first = 0;
    drawable->last = 0;
}

/* Makes room for a number of instances. Always returns 1. */
s32 func_002A1150(s32 capacity) {
    s32 i;
    Instance *instance;
    av1_fn_00380e38(POOL, 0, sizeof(InstancePool));
    if (capacity == 0) return 1;
    POOL->capacity = capacity;
    POOL->items = av1_fn_0021ca78(capacity * (s32)sizeof(Instance), 16, 0);
    av1_fn_0021f030(&POOL->unused, 0);
    av1_fn_0021f078(&POOL->unused, PS2_PTR(POOL->items), POOL->capacity, sizeof(Instance));
    av1_fn_0021f030(&POOL->used, 0);
    instance = (Instance *)PS2_PTR(POOL->items);
    for (i = 0; i < POOL->capacity; i++) {
        instance_clear(instance, av1_g_0042b840);
        instance++;
    }
    return 1;
}
