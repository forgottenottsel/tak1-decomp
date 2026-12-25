/* Textures: loads a texture file into video memory. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define VIDEO_BLOCKS 0x4000

typedef struct {
    u32 format;             /* 0x00 */
    s32 next;               /* 0x04: the next smaller picture */
    u8 pad_08[0xc];
    u16 address;            /* 0x14 */
    u8 pad_16[2];
    s32 bank;               /* 0x18 */
    u8 pad_1c[8];
    u16 colours;            /* 0x24: address of the colour table */
    u8 pad_26[0x22];
} Texture;

typedef struct { u8 colour[16]; } Palette;

typedef struct {
    s32 texture_count;      /* 0x00 */
    u32 flags;              /* 0x04 */
    s32 sizes;              /* 0x08: offset of the bank sizes */
    u32 bank_count;         /* 0x0c */
    s32 palette_count;      /* 0x10 */
    s32 palettes;           /* 0x14: offset */
    char name[0x20];        /* 0x18 */
    Texture textures[1];    /* 0x38 */
} TextureFile;

typedef struct { s32 links[3]; } List;

typedef struct {
    u32 address;            /* 0x00 */
    s32 size;               /* 0x04 */
    s32 pad_08;
    s32 handle;             /* 0x0c */
    u8 pad_10[8];
    List list;              /* 0x18 */
} Bank;

typedef struct {
    s32 pad_00;
    char name[0x20];        /* 0x04 */
    s32 texture_count;      /* 0x24 */
    s32 palette_count;      /* 0x28 */
    s32 numbers;            /* 0x2c: address of the texture numbers */
    s32 palettes;           /* 0x30: address */
    u8 in_use;              /* 0x34 */
    List list;              /* 0x38 */
    s32 bank_count;         /* 0x44 */
    s32 banks;              /* 0x48: address */
    s32 unused_4c;
} TextureSet;

/* Where things are in video memory. */
typedef struct {
    u8 pad_00[0x68];
    s32 next_free;          /* 0x68 */
    s32 shared_base;        /* 0x6c */
    u32 lowest_bank;        /* 0x70 */
} VideoMemory;

typedef struct { u8 pad_00[2]; u16 flags __attribute__((packed)); } Chunk;

extern u8 av1_g_00437568[]; /* pool of texture sets, then the list of those in use */
extern u8 av1_g_003e5700[];
extern const s32 av1_g_003e57b0[]; /* bytes for the last part of a bank */
extern const s32 av1_g_003e5830[]; /* blocks for the last part of a bank */
extern const char av1_g_0040f488[]; /* a line of stars */
extern const char av1_g_0040f4d0[]; /* video memory is full */
extern void av1_fn_002174f0(const char *format, ...);
extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 flags); /* allocates memory */
extern void av1_fn_0021f030(void *list, s32 offset); /* empties a list */
extern void *av1_fn_0021f320(void *pool);
extern void av1_fn_0021f390(void *list, void *item);
extern void av1_fn_0024f588(s32 address, s32 size, s32 *handle, const char *name);
extern void av1_fn_002533e8(void *texture, void *file); /* turns offsets into addresses */
extern void av1_fn_00253438(s32 wait);
extern s32 av1_fn_00253f80(void *texture, void *file); /* registers a texture */
extern void *av1_fn_00380c84(void *to, const void *from, u32 size); /* memcpy */
extern char *av1_fn_0038131c(char *to, const char *from); /* strcpy */

#define BANKS(set) ((Bank *)PS2_PTR((set)->banks))
#define NUMBERS(set) ((u16 *)PS2_PTR((set)->numbers))
#define NEXT(texture) ((Texture *)PS2_PTR((texture)->next))
#define OWN_BANKS 1
#define ADDRESSES_READY 0x80000000U
#define SHARED_COLOURS 0x400
#define PIXEL_KIND 0x38
#define KIND_8_BIT 0x08
#define KIND_4_BIT 0x28
#define LOADED 1

static __inline__ s32 has_flag(const TextureFile *file, u32 flag) { return file->flags & flag; }

static __inline__ VideoMemory *video(void) { return (VideoMemory *)(void *)av1_g_003e5700; }

/* Loads all pictures of a file into video memory and makes a texture set of them. */
s32 func_002534F8(void *source, s32 chunk, void *set_out, void *size_out) {
    TextureFile *file = (TextureFile *)source;
    TextureSet *set;
    const u32 *sizes;
    Texture *texture;
    Texture *smaller;
    u32 base;
    u32 bank;
    s32 i;

    set = (TextureSet *)av1_fn_0021f320(av1_g_00437568);
    av1_fn_0021f390(av1_g_00437568 + 0xc, set);
    set->texture_count = file->texture_count;
    set->palette_count = file->palette_count;
    set->palettes = 0;
    set->unused_4c = 0;
    set->in_use = 0;
    set->bank_count = file->bank_count;
    set->banks = av1_fn_0021ca78(file->bank_count * sizeof(Bank), 16, 0);
    for (i = 0; (u32)i < file->bank_count; i++) {
        BANKS(set)[i].handle = 0;
        BANKS(set)[i].pad_08 = 0;
        av1_fn_0021f030(&BANKS(set)[i].list, 4);
    }
    av1_fn_0038131c(set->name, file->name);
    av1_fn_0021f030(&set->list, 0);
    set->numbers = av1_fn_0021ca78(set->texture_count * 2, 16, 0);
    if (set->palette_count != 0) {
        const u8 *palettes = (const u8 *)file + file->palettes;
        set->palettes = av1_fn_0021ca78(set->palette_count * sizeof(Palette), 16, 0);
        av1_fn_00380c84(PS2_PTR(set->palettes), palettes, set->palette_count * sizeof(Palette));
    }
    sizes = (const u32 *)(const void *)((const u8 *)file + file->sizes);
    for (bank = 0; bank < file->bank_count; bank++) {
        if (sizes[bank] == 0) continue;
        if ((file->flags & OWN_BANKS) || bank != 0) {
            base = VIDEO_BLOCKS - sizes[bank];
            base -= av1_g_003e5830[sizes[bank] & 0x1f];
            BANKS(set)[bank].address = base;
            if (base < video()->lowest_bank) video()->lowest_bank = base;
        } else {
            base = video()->next_free;
        }
        if (bank == 0) video()->shared_base = base;
        if (base >= VIDEO_BLOCKS) {
            av1_fn_002174f0(av1_g_0040f488);
            av1_fn_002174f0(av1_g_0040f4d0, base);
            av1_fn_002174f0(av1_g_0040f488);
        }
        for (i = 0, texture = file->textures; i < file->texture_count; i++, texture++) {
            if (texture->bank != (s32)bank) continue;
            texture->address += base;
            if ((texture->format & PIXEL_KIND) == KIND_8_BIT || (texture->format & PIXEL_KIND) == KIND_4_BIT) {
                if (texture->format & SHARED_COLOURS) texture->colours += video()->shared_base;
                else texture->colours += base;
            }
            if (!has_flag(file, ADDRESSES_READY)) av1_fn_002533e8(texture, file);
            for (smaller = NEXT(texture); smaller != 0; smaller = NEXT(smaller)) {
                smaller->address += base;
                if ((texture->format & PIXEL_KIND) == KIND_8_BIT || (texture->format & PIXEL_KIND) == KIND_4_BIT) {
                    if (smaller->format & SHARED_COLOURS) smaller->colours += video()->shared_base;
                    else smaller->colours += base;
                }
            }
        }
        for (i = 0, texture = file->textures; i < file->texture_count; i++, texture++) {
            if (texture->bank != (s32)bank) continue;
            NUMBERS(set)[i] = av1_fn_00253f80(texture, file);
            if (NUMBERS(set)[i] == 0) return 0;
        }
        if ((file->flags & OWN_BANKS) || bank != 0) {
            u32 size = sizes[bank];
            BANKS(set)[bank].size = (size >> 5) << 6;
            BANKS(set)[bank].size += av1_g_003e57b0[size & 0x1f];
            av1_fn_0024f588(BANKS(set)[bank].address, BANKS(set)[bank].size, &BANKS(set)[bank].handle, set->name);
        } else {
            video()->next_free += sizes[0];
        }
    }
    file->flags |= ADDRESSES_READY;
    av1_fn_00253438(0);
    ((Chunk *)PS2_PTR(chunk))->flags |= LOADED;
    *(s32 *)set_out = PS2_ADDR(set);
    *(s32 *)size_out = sizeof(TextureSet);
    return 1;
}
