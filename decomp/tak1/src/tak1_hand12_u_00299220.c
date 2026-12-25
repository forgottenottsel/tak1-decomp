#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Values in the file are not aligned. */
typedef struct { u16 count; } __attribute__((packed)) PartList;
typedef struct { u8 pad00[2]; u16 flags; s32 user; } __attribute__((packed)) FileHeader;

typedef struct {
    u8 kind;
    u8 pad01;
    u16 flags;
    u8 pad04[0x28];
    s32 shared;     /* 0x2c */
} Part;

typedef struct { u8 pad00[0x10]; s32 name_table; } Settings;

enum { PART_PLAIN = 0x0b, PART_SKINNED = 0x11 };
enum { SHARES_PREVIOUS = 0x01, HAS_SHARED = 0x40 };

extern u8 av1_g_00444350[];
extern s32 av1_fn_0028c0d0(const void *file);
extern s32 av1_fn_0028d5c0(s32 kind, s32 name, s32 table, s32 flags);
extern s32 av1_fn_0028d600(s32 kind, s32 name, s32 flags);
extern void av1_fn_0028df88(void);
extern void *av1_fn_0028e020(void *list, s32 index);
extern void av1_fn_002994a0(void *part, s32 size);
extern void av1_fn_00299568(void *part, s32 textures, s32 names, s32 flags);
extern void av1_fn_00299798(void *part, s32 textures, s32 names);
extern void av1_fn_00299958(void *part, s32 textures, s32 names);
extern s32 av1_fn_00299bb0(void *part);

#define SETTINGS ((const Settings *)(const void *)av1_g_00444350)

/* Prepares every part of a model that was just loaded and hands out the list and the file's own value. */
s32 func_00299220(PartList *list, FileHeader *file, s32 *list_out, s32 *user_out) {
    s32 i;
    s32 textures;
    s32 names = 0;
    Part *owner = 0;

    av1_fn_0028df88();
    textures = av1_fn_0028d600(0x67, av1_fn_0028c0d0(file), 0);
    if (SETTINGS->name_table) names = av1_fn_0028d5c0(0x67, av1_fn_0028c0d0(file), SETTINGS->name_table, 0);
    for (i = 0; i < list->count; i++) {
        Part *part = (Part *)av1_fn_0028e020(list, i);
        switch (part->kind) {
        case PART_PLAIN:
            av1_fn_00299958(part, textures, names);
            break;
        case PART_SKINNED:
            av1_fn_00299798(part, textures, names);
            break;
        default:
            av1_fn_00299568(part, textures, names, 1);
            break;
        }
        if (part->flags & HAS_SHARED) {
            if (!(part->flags & SHARES_PREVIOUS)) {
                av1_fn_002994a0(part, av1_fn_00299bb0(part));
                owner = part;
            } else {
                part->shared = owner->shared;
            }
        }
    }
    file->flags &= ~1;
    *list_out = PS2_ADDR(list);
    *user_out = file->user;
    return 1;
}
