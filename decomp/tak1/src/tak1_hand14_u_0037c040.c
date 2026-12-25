#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u32 word; /* on file: material number, blend kind and flag bits; afterwards the handle */
    u32 unused;
} Material;

typedef struct {
    u32 count;
    Material materials[1];
} MaterialTable;

typedef struct {
    s32 pad0[2];
    u32 flags;
    s32 materials_offset;
} Model;

#define FLAG_MATERIALS_READY 8
#define FLAG_EXTRA_TABLE 0x800000

extern s32 av1_gp_0042c314; /* the game's material lookup: handle(number, kind) */
#define find_material PS2_CALLFN(u32, (u32, u32), av1_gp_0042c314)

/* Replaces every material number in the model by the handle the game gives for it, once per model. */
void func_0037C040(Model *model) {
    MaterialTable *table;
    u32 count;
    u32 i;
    Material *materials;

    if (model->flags & FLAG_MATERIALS_READY) {
        return;
    }
    table = (model->flags & FLAG_EXTRA_TABLE) ? (MaterialTable *)(void *)((u8 *)model + model->materials_offset) : NULL;
    count = table->count;
    materials = table->materials;
    for (i = 0; i < count; i++) {
        Material *material = &materials[i];
        s32 marked = 0;

        if ((material->word & 0xffffff) == 0xffffff) {
            material->word = find_material(0xffffffffU, 0);
        } else {
            u32 group = (material->word & 0xff0000) << 8;

            if (group == 0x80000000U) {
                group = 0;
                marked = 1;
            } else if (group == 0x40000000U) {
                group = 0xff000000U;
            }
            material->word = find_material(group | (material->word & 0xffff), material->word >> 24);
        }
        if (marked) {
            material->word |= 0x80000000U;
        }
    }
    model->flags |= FLAG_MATERIALS_READY;
}
