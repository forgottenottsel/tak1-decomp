#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_fn_00218500(void *to, s32 size, s32 file);
extern void av1_fn_0021b828(void *to, s32 size, s32 stream);
extern ps2_bool8 av1_fn_0021c630(s32 stream, s32 a1, s32 a2, s32 a3, s32 a4);
}

/* An open file. */
typedef struct {
    u32 is_stream : 1;  /* 0x00: is read in the background */
    s32 unk_04;
    s32 handle;         /* 0x08 */
} File;

/* Reads from a file; returns whether it got everything. */
extern "C" bool func_00219B18(void *to, s32 size, const File *file) {
    if ((u8)file->is_stream) {
        av1_fn_0021b828(to, size, file->handle);
        return av1_fn_0021c630(file->handle, -1, 0, 0, 0);
    } else {
        return av1_fn_00218500(to, size, file->handle) == size;
    }
}
