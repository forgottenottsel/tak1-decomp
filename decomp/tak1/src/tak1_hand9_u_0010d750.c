#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010cf60(s32 self);
extern s32 av1_fn_00108528(s32 track, s32 position, s32 mode, s32 parent, s32 self, s32 loop);
extern s32 av1_fn_0010b390(s32 track, s32 field, s32 low, s32 high);
extern s32 av1_fn_0010b4e0(s32 track, s32 field);
extern s32 av1_fn_0010cae0(s32 track, void *name);
extern void av1_fn_0010d008(s32 self, s32 track);

enum { FIELD_VERSION = 1, FIELD_COUNT = 2, FIELD_ENTRY = 3, FIELD_RATE = 5, FIELD_SCALE = 6, FIELD_FLAGS = 0x22 };
enum { STATE_OPEN = 1 };

/* One open section of the file; the entries form a list and refer to their parent by id. */
typedef struct {
    s32 pad00;
    s32 next;
    s32 pad08;
    s32 id;
    s32 parent_id;
    s32 parent;
    s32 state;
    s32 pad1c;
    s32 position;
    u8 pad24[0x130];
    s32 int_value;
    f32 float_value;
    u8 name[4];
} Section;

typedef struct {
    u8 pad00[0xc];
    s32 position;
    s32 mode;
    f32 rate;
    f32 scale;
    u8 pad1c[0x10];
    s32 flags;
    u8 pad30[8];
    s32 sections;
    s32 count;
} File;

#define SECTION(address) ((Section *)PS2_PTR(address))
#define READ(section, field) av1_fn_0010b390(PS2_ADDR(section), field, -1, -1)

/* Points every section at the one its parent id names, or at nothing for id -1. */
static __inline__ void link_sections(File *self) {
    Section *section;
    for (section = SECTION(self->sections); section != 0; section = SECTION(section->next)) {
        Section *parent;
        if (section->parent_id == -1) {
            section->parent = 0;
            continue;
        }
        for (parent = SECTION(self->sections); parent != 0; parent = SECTION(parent->next)) {
            if (parent->id == section->parent_id) break;
        }
        if (parent != 0) section->parent = PS2_ADDR(parent);
    }
}

/* Reads the header (version 1.3, rate, scale, flags) and every section, then links sections to their parents. */
s32 func_0010D750(File *self) {
    Section *root = SECTION(av1_fn_0010cf60(PS2_ADDR(self)));
    s32 i;

    av1_fn_00108528(PS2_ADDR(root), self->position, self->mode, 0, PS2_ADDR(self), (self->flags >> 3) & 1);
    if (root->state != STATE_OPEN) return 0;
    if (READ(root, FIELD_VERSION) == 0) return 0;
    if (root->float_value != 1.3f) return 0;
    if (READ(root, FIELD_RATE) == 0) return 0;
    self->rate = root->float_value;
    if (READ(root, FIELD_SCALE) == 0) return 0;
    self->scale = root->float_value;
    if (self->scale <= 0.0f) return 0;
    if (av1_fn_0010b4e0(PS2_ADDR(root), FIELD_FLAGS) != 0) {
        s32 extra = root->int_value;
        self->flags |= extra;
    }
    if (READ(root, FIELD_COUNT) == 0) return 0;
    self->count = root->int_value;
    for (i = 0; i < self->count; i++) {
        s32 position;
        Section *section;

        if (READ(root, FIELD_ENTRY) == 0) return 0;
        position = root->position;
        if (av1_fn_0010cae0(PS2_ADDR(root), root->name) == 0) return 0;
        section = SECTION(av1_fn_0010cf60(PS2_ADDR(self)));
        if (av1_fn_00108528(PS2_ADDR(section), root->position, self->mode, self->sections, PS2_ADDR(self), (self->flags >> 3) & 1) != 0) {
            self->sections = PS2_ADDR(section);
        } else {
            av1_fn_0010d008(PS2_ADDR(self), PS2_ADDR(section));
        }
        root->position = position;
    }
    av1_fn_0010d008(PS2_ADDR(self), PS2_ADDR(root));
    link_sections(self);
    return 1;
}
