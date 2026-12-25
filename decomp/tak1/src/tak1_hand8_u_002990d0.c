#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028c0d0(s32 chunk);
extern s32 av1_fn_0028d5c0(s32 type, s32 id, s32 owner, s32 flags);
extern s32 av1_fn_0028d600(s32 type, s32 id, s32 flags);
extern void av1_fn_002994a0(s32 file, s32 size);
extern void av1_fn_00299568(s32 file, s32 table1, s32 table2, s32 flags);
extern void av1_fn_00299798(s32 file, s32 table1, s32 table2);
extern void av1_fn_00299958(s32 file, s32 table1, s32 table2);
extern s32 av1_fn_00299bb0(s32 file);
extern u8 av1_g_00444350[];

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))

/* Chunk header; it may sit at any address. */
typedef struct {
    u8 kind[2];
    u16 flags;      /* bit 0: still needs fixing up */
    s32 size;
} __attribute__((packed)) Chunk;

/* Fixes up a loaded model file by its version, marks its chunk as done and returns the file and its size. */
s32 func_002990D0(s32 file, s32 chunk, s32 out_file, s32 out_size) {
    s32 table1 = av1_fn_0028d600(0x67, av1_fn_0028c0d0(chunk), 0);
    const s32 *loader = (const s32 *)(const void *)av1_g_00444350;
    s32 table2 = 0;
    Chunk *head = (Chunk *)PS2_PTR(chunk);

    if (loader[4] != 0) table2 = av1_fn_0028d5c0(0x67, av1_fn_0028c0d0(chunk), loader[4], 0);
    switch (*(u8 *)PS2_PTR(file)) {
    case 11:
        av1_fn_00299958(file, table1, table2);
        break;
    case 17:
        av1_fn_00299798(file, table1, table2);
        break;
    default:
        av1_fn_00299568(file, table1, table2, 0);
        break;
    }
    if (*(u16 *)PS2_PTR(file + 2) & 0x40) av1_fn_002994a0(file, av1_fn_00299bb0(file));
    head->flags &= ~1;
    S32AT(out_file, 0) = file;
    S32AT(out_size, 0) = head->size;
    return 1;
}
