#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { FROM_HERE, FROM_END, FROM_START };

typedef struct {
    s32 pad0;
    s32 size;      /* 0x04 */
    u8 pad08[0xc];
    s32 position;  /* 0x14 */
} MemoryFile;

/* Moves the place where a file is read; returns 0 when that would be outside the file. */
extern "C" s32 func_00218848(s32 handle, s32 offset, s32 from) {
    MemoryFile *file = (MemoryFile *)PS2_PTR(handle);
    if (file == 0) return 0;
    switch (from) {
    case FROM_HERE:
        if (file->position + offset > file->size) return 0;
        file->position = file->position + offset;
        break;
    case FROM_END:
        if (file->size + offset > file->size || file->size + offset < 0) return 0;
        file->position = file->size + offset;
        break;
    case FROM_START:
        if (offset < 0 || offset > file->size) return 0;
        file->position = offset;
        break;
    }
    return 1;
}
