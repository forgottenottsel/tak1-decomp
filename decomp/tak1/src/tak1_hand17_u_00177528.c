#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 object; u8 pad04[0x10]; s32 next; } Node;
typedef struct { u8 pad00[0x2c]; s32 first; } ObjectList;
typedef struct {
    s32 type;          /* 0x000 */
    u8 pad004[0xa0];
    s32 animator;      /* 0x0a4 */
    u8 pad0a8[0x1c0];
    s32 kind;          /* 0x268 */
} Object;
typedef struct { s32 id; s32 mask; } TypeRecord;

extern s32 av1_gp_0042ad84;      /* all the objects */
extern u8 av1_g_0042c820[8];     /* type record of the actors */
extern const char av1_g_003f9518[];
extern const char av1_g_003f9530[];
extern s32 av1_fn_00384098(void); /* rand */
extern void av1_fn_002bdf98(s32 script, s32 index, s32 value);
extern s32 av1_fn_002be530(s32 animator, s32 type, const char *name);

#define ACTOR ((const TypeRecord *)(const void *)av1_g_0042c820)
#define KIND_EGG_LAYER 21
#define MAX_FOUND 16

static __inline__ s32 list_first(void) { return ((const ObjectList *)PS2_PTR(av1_gp_0042ad84))->first; }
static __inline__ s32 list_next(s32 node) { return node != 0 ? ((const Node *)PS2_PTR(node))->next : list_first(); }
static __inline__ s32 has_parameter(const Object *object, const char *name) { return av1_fn_002be530(object->animator, 3, name) != 0; }

/* Script command: picks one of the egg layers of the boss fight that are ready, at random. */
void func_00177528(s32 script, s32 index) {
    s32 found[MAX_FOUND];
    s32 count = 0;
    s32 node;

    for (node = list_first(); node != 0; node = list_next(node)) {
        s32 address = ((const Node *)PS2_PTR(node))->object;
        const Object *object = (const Object *)PS2_PTR(address);
        if ((object->type & ACTOR->mask) == ACTOR->id && object->kind == KIND_EGG_LAYER) {
            s32 lays_eggs = has_parameter(object, av1_g_003f9518);
            s32 is_ready = has_parameter(object, av1_g_003f9530);
            if (lays_eggs && is_ready) found[count++] = address;
        }
    }
    if (count > 0) av1_fn_002bdf98(script, index, found[av1_fn_00384098() % count]);
    else av1_fn_002bdf98(script, index, 0);
}
