#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_003e5e18[]; /* Totals */
extern u8 av1_g_004415f8[]; /* TextureTable */
extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 a2);
extern s32 av1_fn_0021d208(s32 size);
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);

/* What all materials take together. */
typedef struct {
    s32 materials;       /* 0x00 */
    s32 texture_bytes;   /* 0x04 */
    s32 texture2_bytes;  /* 0x08 */
    s32 value_bytes;     /* 0x0c */
    s32 matrix_bytes;    /* 0x10 */
    s32 light_bytes;     /* 0x14 */
    s32 bytes;           /* 0x18 */
} Totals;

typedef struct {
    s32 id;              /* 0x00 */
    s32 second;          /* 0x04 */
    s32 first;           /* 0x08 */
} Texture;

typedef struct {
    s32 count;           /* 0x00 */
    Texture textures[1]; /* 0x04 */
} TextureTable;

typedef struct {
    s32 id;              /* 0x00 */
    s32 unk_04;
} TextureSlot;

typedef struct {
    u8 pad_00[0xc];
    f32 value;           /* 0x0c */
    s32 kind;            /* 0x10: 0 for none */
} ValueSlot;

/* What a material is made of. */
typedef struct {
    s32 unk_00;
    s32 matrix_count;    /* 0x04 */
    s32 light_count;     /* 0x08 */
    s32 unk_0c;
    s32 texture_count;   /* 0x10 */
    u32 value_count;     /* 0x14 */
    u8 pad_18[0xc];
    s32 textures;        /* 0x24: TextureSlot */
    s32 values;          /* 0x28: ValueSlot */
} Layout;

typedef struct {
    u32 magic;           /* 0x00 */
    u8 unk_04;
    s8 unk_05, unk_06, unk_07, unk_08, unk_09;
    u8 pad_0a[0x12];
    s32 layout;          /* 0x1c: Layout */
    s32 textures;        /* 0x20: s32 */
    s32 textures2;       /* 0x24: s32 */
    s32 values;          /* 0x28: f32 */
    s32 kinds;           /* 0x2c: u8 */
    s32 matrices;        /* 0x30 */
    s32 matrix_flags;    /* 0x34: u8 */
    s32 lights;          /* 0x38 */
    s32 state_size;      /* 0x3c */
    s32 unk_40;
    s32 state;           /* 0x44: everything after the textures */
} Material;

typedef struct {
    u8 pad_00[0xf0];
    s32 materials[1];    /* 0xf0: Material */
} Model;

#define TOTALS ((Totals *)(void *)av1_g_003e5e18)
#define TEXTURES ((const TextureTable *)(const void *)av1_g_004415f8)
#define LAYOUT(material) ((Layout *)PS2_PTR((material)->layout))

/* Makes a material of a model by its layout, with all its arrays in one block of memory. */
void func_002B8230(Model *model, s32 index, Layout *layout) {
    s32 size = 0;
    s32 textures = 0, textures2 = 0, values = 0, kinds = 0, matrices = 0, matrix_flags = 0, lights = 0;
    s32 base;
    Material *material = (Material *)PS2_PTR(av1_fn_0021ca78(sizeof(Material), 16, 0));
    av1_fn_00380e38(material, 0, sizeof(Material));
    material->layout = PS2_ADDR(layout);
    material->magic = 0xbeeffeed;
    model->materials[index] = PS2_ADDR(material);
    material->unk_05 = 1;
    material->unk_08 = -1;
    material->unk_09 = -1;
    material->unk_06 = -1;
    material->unk_07 = -1;
    LAYOUT(material)->matrix_count = 16;
    LAYOUT(material)->light_count = 6;
    TOTALS->materials++;
    if (LAYOUT(material)->texture_count != 0) {
        {
            s32 bytes = LAYOUT(material)->texture_count * 4;
            textures = size;
            size += bytes;
            TOTALS->texture_bytes += bytes;
        }
        {
            s32 bytes = LAYOUT(material)->texture_count * 4;
            textures2 = size;
            size += bytes;
            TOTALS->texture2_bytes += bytes;
        }
    }
    if (LAYOUT(material)->value_count != 0) {
        {
            s32 bytes = LAYOUT(material)->value_count * 4;
            values = size;
            size += bytes;
            TOTALS->value_bytes += bytes;
        }
        {
            s32 bytes = ((s32)LAYOUT(material)->value_count + 3) & ~3;
            kinds = size;
            size += bytes;
            TOTALS->value_bytes += bytes;
        }
    }
    if (LAYOUT(material)->matrix_count != 0) {
        {
            s32 bytes = LAYOUT(material)->matrix_count * 4;
            matrices = size;
            size += bytes;
            TOTALS->matrix_bytes += bytes;
        }
        {
            s32 bytes = (LAYOUT(material)->matrix_count + 3) & ~3;
            matrix_flags = size;
            size += bytes;
            TOTALS->matrix_bytes += bytes;
        }
    }
    if (LAYOUT(material)->light_count != 0) {
        {
            s32 bytes = LAYOUT(material)->light_count * 4;
            lights = size;
            size += bytes;
            TOTALS->light_bytes += bytes;
        }
    }
    TOTALS->bytes += size;
    base = av1_fn_0021d208(size);
    av1_fn_00380e38(PS2_PTR(base), 0, size);
    material->state_size = size - values;
    material->state = base + values;
    if (LAYOUT(material)->texture_count != 0) {
        material->textures = base + textures;
        material->textures2 = base + textures2;
    } else {
        material->textures = 0;
        material->textures2 = 0;
    }
    if (LAYOUT(material)->value_count != 0) {
        u32 i;
        material->values = base + values;
        material->kinds = base + kinds;
        for (i = 0; i < LAYOUT(material)->value_count; i++) {
            if (((ValueSlot *)PS2_PTR(LAYOUT(material)->values))[i].kind != 0) {
                ((f32 *)PS2_PTR(material->values))[i] = ((ValueSlot *)PS2_PTR(LAYOUT(material)->values))[i].value;
                ((u8 *)PS2_PTR(material->kinds))[i] = (u8)((ValueSlot *)PS2_PTR(LAYOUT(material)->values))[i].kind;
            }
        }
    } else {
        material->values = 0;
        material->kinds = 0;
    }
    if (LAYOUT(material)->matrix_count != 0) {
        material->matrices = base + matrices;
        material->matrix_flags = base + matrix_flags;
    } else {
        material->matrices = 0;
        material->matrix_flags = 0;
    }
    if (LAYOUT(material)->light_count != 0) {
        material->lights = base + lights;
    } else {
        material->lights = 0;
    }
    if (TEXTURES->count != 0) {
        s32 i, j;
        for (i = 0; i < LAYOUT(material)->texture_count; i++) {
            s32 id = ((TextureSlot *)PS2_PTR(LAYOUT(material)->textures))[i].id;
            for (j = 0; j < TEXTURES->count; j++) {
                if (id == TEXTURES->textures[j].id) {
                    ((s32 *)PS2_PTR(material->textures))[i] = TEXTURES->textures[j].first;
                    ((s32 *)PS2_PTR(material->textures2))[i] = TEXTURES->textures[j].second;
                    break;
                }
            }
        }
    }
}
