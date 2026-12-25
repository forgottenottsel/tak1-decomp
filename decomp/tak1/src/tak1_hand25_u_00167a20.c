#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct {
    s32 kind;          /* 0x000: bits that say what it is */
    u8 pad004[0xa0];
    s32 model;         /* 0x0a4 */
    u8 pad0a8[0x158];
    u8 listener[0x68]; /* 0x200 */
    s32 type;          /* 0x268 */
} Actor;
typedef struct {
    u8 pad00[0xc8];
    s32 model;         /* 0x0c8 */
    u8 pad0cc[0x38];
    s32 flags;         /* 0x104 */
} Script;
typedef struct { u8 pad00[0x104]; s32 flags; } Model;
typedef struct { f32 x, y, z; } Normal;
typedef struct { s32 pad00; s32 normal; } Contact;

enum { TYPE_7 = 7, TYPE_8 = 8 };
enum { MESSAGE_TOUCHED = 0x200de };

extern s32 av1_fn_002be098(void *script, s32 stack);
extern void av1_fn_002bdf98(void *script, s32 stack, s32 value);
extern void av1_fn_002c3920(void *objects, s32 message, s32 data, s32 model, void *to);
/* Kinds of actor: the bits and their mask. */
extern const s32 av1_g_0042c820[2];
extern const s32 av1_g_0042c860[2];
extern const s32 av1_g_0042c870[2];
extern const s32 av1_g_0042c890[2];
extern const s32 av1_g_0042c8a0[2];
extern const s32 av1_g_0042c980[2];
extern const s32 av1_g_0042c990[2];
extern u8 av1_g_004442a8[];

static __inline__ s32 is_kind(const Actor *actor, const s32 *kind) { return (actor->kind & kind[1]) == kind[0]; }

/* Script op: pushes how to react to what was hit: 0 not at all, 1 normally, 2 for one special actor. */
void func_00167A20(Script *script, s32 stack) {
    const Contact *contact = (const Contact *)PS2_PTR(av1_fn_002be098(script, stack));
    Actor *hit = (Actor *)PS2_PTR(av1_fn_002be098(script, stack));
    s32 reaction;

    if (hit == 0) {
        if (script->flags & 0x100) {
            av1_fn_002bdf98(script, stack, 0);
        } else if (contact != 0 && ((const Normal *)PS2_PTR(contact->normal))->y > 0.94f) {
            av1_fn_002bdf98(script, stack, 0);
        } else {
            av1_fn_002bdf98(script, stack, 1);
        }
        return;
    }
    if (is_kind(hit, av1_g_0042c820)) {
        switch (hit->type) {
        case TYPE_7:
            if (((const Model *)PS2_PTR(hit->model))->flags & 0x40) {
                av1_fn_002bdf98(script, stack, 2);
                return;
            }
            break;
        case TYPE_8:
            av1_fn_002bdf98(script, stack, 0);
            return;
        }
    }
    reaction = 1;
    if (is_kind(hit, av1_g_0042c860) || is_kind(hit, av1_g_0042c890) || is_kind(hit, av1_g_0042c8a0)
        || is_kind(hit, av1_g_0042c870) || is_kind(hit, av1_g_0042c980)) {
        reaction = 0;
    }
    if ((script->flags & 0x40) && is_kind(hit, av1_g_0042c990)) {
        av1_fn_002c3920(av1_g_004442a8, MESSAGE_TOUCHED, 0, script->model, hit != 0 ? hit->listener : 0);
        reaction = 0;
    }
    av1_fn_002bdf98(script, stack, reaction);
}
