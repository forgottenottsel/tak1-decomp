#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00253cc0(void);
extern s32 av1_fn_0028e020(s32 list, s32 index);

typedef struct {
    s32 object;             /* in the file: its number, from the shared list when the top byte is set */
    s32 data[4];            /* in the file: offsets */
    s32 pad_14;
} Entry;

typedef struct {
    s32 pad_00;
    s32 tables[5];          /* 0x04: in the file, offsets */
    s32 entries;            /* 0x18 */
    s32 names;              /* 0x1c */
    s32 world;              /* 0x20 */
    s32 camera;             /* 0x24: number of the first camera in use */
    u8 pad_28[0xa];
    u16 entry_count;        /* 0x32 */
} Scene;

typedef struct {
    u8 pad_00[0xc];
    s32 used;               /* 0x0c */
    u8 pad_10[0x14];
} Camera;

typedef struct {
    u8 pad_00[0x44];
    u32 camera_count;       /* 0x44 */
    s32 cameras;            /* 0x48 */
} World;

#define SHARED 0xff000000U
#define ENTRIES(scene) ((Entry *)PS2_PTR((scene)->entries))
#define WORLD(scene) ((World *)PS2_PTR((scene)->world))

/* Turns the offsets of a loaded scene file into addresses and object numbers into objects, then picks its camera. */
void func_00299798(Scene *self, s32 own_objects, s32 shared_objects) {
    s32 i;
    self->tables[0] = PS2_ADDR(self) + self->tables[0];
    self->tables[1] = PS2_ADDR(self) + self->tables[1];
    self->tables[2] = PS2_ADDR(self) + self->tables[2];
    self->tables[3] = PS2_ADDR(self) + self->tables[3];
    self->tables[4] = PS2_ADDR(self) + self->tables[4];
    self->entries = PS2_ADDR(self) + self->entries;
    self->names = PS2_ADDR(self) + self->names;
    for (i = 0; i < self->entry_count; i++) {
        s32 number = ENTRIES(self)[i].object;
        if (number & SHARED) {
            ENTRIES(self)[i].object = av1_fn_0028e020(shared_objects, number);
        } else {
            ENTRIES(self)[i].object = av1_fn_0028e020(own_objects, number);
        }
        ENTRIES(self)[i].data[0] = PS2_ADDR(self) + ENTRIES(self)[i].data[0];
        ENTRIES(self)[i].data[1] = PS2_ADDR(self) + ENTRIES(self)[i].data[1];
        ENTRIES(self)[i].data[2] = PS2_ADDR(self) + ENTRIES(self)[i].data[2];
        ENTRIES(self)[i].data[3] = PS2_ADDR(self) + ENTRIES(self)[i].data[3];
    }
    self->world = av1_fn_00253cc0();
    if (self->camera == 0) {
        u32 number;
        for (number = 0; number < WORLD(self)->camera_count; number++) {
            if (((Camera *)PS2_PTR(WORLD(self)->cameras))[number].used != 0) {
                self->camera = (s32)number;
                break;
            }
        }
    }
}
