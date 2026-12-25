#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A packed model: a header, the chunk table, then the data the chunks point at. */
typedef struct {
    u32 kind;
    u32 count;
    u32 offset;
    u32 size;
} Chunk;

typedef struct {
    s32 pad0[2];
    u32 flags;
    s32 padC[4];
    s32 relocation_chunk;
    s32 image_offset;
    s32 image_size;
    s32 body[1]; /* with FLAG_EXTRA_TABLE: a count and that many 8-byte entries, then the chunks */
} Model;

#define WORDS(image) ((s32 *)PS2_PTR(image))

#define FLAG_EXTRA_TABLE 0x800000

extern s32 av1_fn_00257dc0(s32 alignment, s32 size);
extern void *av1_fn_00380c84(void *to, const void *from, s32 size);

static __inline__ Chunk *chunk_at(Model *model, s32 index) {
    s32 *table = model->body;

    if (model->flags & FLAG_EXTRA_TABLE) {
        table = &model->body[1];
        table += model->body[0] * 2;
    }
    return &((Chunk *)(void *)table)[index];
}

/* Makes a copy of the model's image and turns its offsets into addresses. The relocation list is a count
 * and pairs of word numbers: one word counts quadwords in the given chunk, the other bytes in the model. */
s32 func_0037BF08(Model *model, s32 chunk) {
    s32 image = av1_fn_00257dc0(128, model->image_size);
    s32 data;
    s32 *relocation;
    u32 left;

    av1_fn_00380c84(PS2_PTR(image), (u8 *)model + model->image_offset, model->image_size);
    data = PS2_ADDR(model) + chunk_at(model, chunk)->offset;
    relocation = (s32 *)(void *)chunk_at(model, model->relocation_chunk);
    left = *relocation++;
    while (left-- != 0) {
        WORDS(image)[*relocation] = data + WORDS(image)[*relocation] * 16;
        relocation++;
        WORDS(image)[*relocation] = PS2_ADDR(model) + WORDS(image)[*relocation];
        relocation++;
    }
    return image;
}
