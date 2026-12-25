#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { ERROR_RANGE = 2, ERROR_BUSY = 12 };

typedef struct {
    s32 flags;
    s32 position; /* 0x04 */
    s32 size;     /* 0x08 */
    u8 pad0c[8];
    u8 busy;      /* 0x14 */
    s32 ready;    /* 0x18 */
    s32 error;    /* 0x1c */
} File;

extern "C" {
extern s32 av1_gp_00427e0c; /* the last error */
}

/* Moves the place in a file where the next read starts; returns 0 on an error. */
extern "C" s32 func_0021B6B0(s32 handle, s32 position) {
    File *file = (File *)PS2_PTR(handle);
    if (file->busy) {
        file->error = av1_gp_00427e0c = ERROR_BUSY;
        return 0;
    }
    av1_gp_00427e0c = 0;
    file->error = 0;
    file->ready = 1;
    if (position == file->position) {
        if (!(file->flags & 2)) file->ready = 0;
        return 1;
    }
    if (position > file->size) {
        file->ready = 0;
        file->error = av1_gp_00427e0c = ERROR_RANGE;
        return 0;
    }
    file->position = position;
    return 1;
}
