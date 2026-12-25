#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00141ec8(void *self, void *thing); /* does the thing belong in this save */
extern u32 av1_fn_00143740(void *self, const void *thing); /* how a thing is saved: 0 to 4 */
extern s32 av1_fn_00153330(void *names, const void *thing);
extern s32 av1_fn_001533b0(void *names, s32 name); /* the length of a name */
extern s32 av1_fn_002b8c70(s32 script);
extern s32 av1_g_0042ad84; /* the list of all things */
extern u32 av1_g_0042c820[3]; /* a kind: the wanted bits, the bits to look at and bits that must be clear */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_0000[0x4];
    u8 is_used;
} Names;

typedef struct {
    u8 pad_0000[0x34];
    s32 names;
    u8 pad_0038[0x11];
    u8 is_plain;
} Writer;

typedef struct {
    s32 thing;
    u8 pad_0004[0x10];
    s32 next;
} Node;

typedef struct {
    u8 pad_0000[0xb8];
    Method saved_size;
} ThingVtbl;

typedef struct {
    u32 kind;
    u8 pad_0004[0x2c];
    s32 vtbl;
    u8 pad_0034[0x70];
    s32 script;
    u8 pad_00a8[0xb8];
    s32 flags; /* bit 28: has a name */
} Thing;

/* The kinds themselves. */
static __inline__ const u32 *kind_820(void) { return av1_g_0042c820; }

static __inline__ s32 matches(u32 kind, const u32 *wanted) { return (kind & wanted[1]) == wanted[0]; }

/* How many bytes a thing wants for itself. */
static __inline__ s32 saved_size(Thing *self) {
    const Method *method = &((const ThingVtbl *)PS2_PTR(self->vtbl))->saved_size;
    return PS2_CALLFN(s32, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ Names *names(const Writer *self) { return (Names *)PS2_PTR(self->names); }

/* The length of a thing's name, filled up to a multiple of sixteen bytes. */
static __inline__ s32 name_size(const Writer *self, const Thing *thing) {
    s32 name = av1_fn_00153330(names(self), thing);
    s32 size = av1_fn_001533b0(names(self), name);
    return size + (((av1_fn_001533b0(names(self), name) ^ 0xf) + 1) & 0xf);
}

static __inline__ Node *first_node(void) { return (Node *)PS2_PTR(((const Node *)PS2_PTR(av1_g_0042ad84))->next); }

static __inline__ Node *next_node(const Node *node) {
    if (node) return (Node *)PS2_PTR(node->next);
    return first_node();
}

/* How many bytes all things need in a save: 0x70 each, plus their own data and names. */
s32 func_00141EF0(Writer *self) {
    s32 size = 0;
    Node *node;
    for (node = first_node(); node; node = next_node(node)) {
        Thing *thing = (Thing *)PS2_PTR(node->thing);
        switch (av1_fn_00143740(self, thing)) {
        case 0:
            if (av1_fn_002b8c70(thing->script)) {
                if (av1_fn_00141ec8(self, thing)) {
                    size += saved_size(thing);
                    if (matches(thing->kind, kind_820()) && ((thing->flags >> 28) & 1) && names(self)->is_used) size += name_size(self, thing);
                }
                size += 0x70;
            }
            break;
        case 1:
        case 2:
        case 3:
            if (av1_fn_00141ec8(self, thing)) {
                if (!self->is_plain) size += saved_size(thing);
                if (matches(thing->kind, kind_820()) && ((thing->flags >> 28) & 1) && names(self)->is_used) size += name_size(self, thing);
            }
            size += 0x70;
            break;
        }
    }
    return size;
}
