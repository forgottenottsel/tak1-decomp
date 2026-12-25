#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0xc8]; s32 owner; } Script;
typedef struct {
    s32 type;         /* 0x000 */
    u8 pad004[0x1fc];
    u8 matrix[0x68];  /* 0x200 */
    s32 kind;         /* 0x268 */
    u8 pad26c[0x54];
    ps2_u128 angles;  /* 0x2c0 */
} Object;
typedef struct { s32 id; s32 mask; } TypeRecord;

extern u8 av1_g_0042c820[8]; /* type record of the actors */
extern u8 av1_g_004442a8[];
extern s32 av1_fn_002be098(const void *script, s32 index);
extern void av1_fn_002bdf98(const void *script, s32 index, s32 value);
extern void av1_fn_002c3920(void *manager, s32 effect, s32 parent, s32 owner, const void *matrix);
extern void av1_fn_003290d8(f32 x, f32 y, f32 z, s32 actor);

#define ACTOR ((const TypeRecord *)(const void *)av1_g_0042c820)
#define KIND_LAUNCHER 15
#define EFFECT_LAUNCH 0x2003d

static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ s32 is_type(const Object *object, const TypeRecord *type) { return (object->type & type->mask) == type->id; }

/* Script command: turns the owner the way the given launcher faces and shows the launch effect; answers whether it was one. */
void func_0016B468(const Script *script, s32 index) {
    const Object *object = (const Object *)PS2_PTR(av1_fn_002be098(script, index));

    if (object != 0 && is_type(object, ACTOR)) {
        if (object->kind == KIND_LAUNCHER) {
            av1_fn_003290d8(lane_y(object->angles), 0.0f, 0.0f, script->owner);
            av1_fn_002c3920(av1_g_004442a8, EFFECT_LAUNCH, 0, script->owner, object->matrix);
            av1_fn_002bdf98(script, index, 1);
        } else {
            av1_fn_002bdf98(script, index, 0);
        }
    } else {
        av1_fn_002bdf98(script, index, 0);
    }
}
