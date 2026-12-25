#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0021ca78(s32, s32, s32);
extern void av1_fn_0021d098(void *);
extern void av1_fn_00286720(void *, s32);
extern void *av1_fn_002867a0(s32, s32, s32);
extern void av1_fn_00286a30(void *);
extern s32 av1_fn_00286af8(void *);
extern s32 av1_fn_00286d38(void *, void *, s32);
extern s32 av1_fn_002da050(void *, s32, s32, void *, s32);
extern s32 av1_fn_0036df68(s32, s32, const void *);
extern s32 av1_fn_0036e400(s32, s32 *, s32 *);
extern s32 av1_fn_0036e750(s32, s32, const void *, s32);
extern void av1_fn_00380e38(void *, s32, u32);

typedef struct {
    s16 adjust;
    s16 pad;
    s32 code;
} Method;

typedef struct {
    u8 pad_00[0x30];
    Method blocks_for;  /* 0x30 */
} CardTable;

typedef struct {
    u8 pad_00[8];
    s32 vtable;         /* 0x08 */
    u8 pad_0c[4];
    s32 icon_size;      /* 0x10 */
    s32 header_name;    /* 0x14 */
    s32 icon_name;      /* 0x18 */
    s32 state[2];       /* 0x1c */
    char path[0x17];    /* 0x24: "/" and the folder's name */
    char file[1];       /* 0x3b */
} Card;

typedef struct { u32 checksum, magic; } SaveHeader;

enum { CARD_NEW = 1, CARD_UNFORMATTED = 3, CARD_FULL = 4, CARD_ERROR = 11 };

#define ICON_HEADER 0x3c4

static __inline__ s32 card_set_state(Card *self, s32 port, s32 state) {
    self->state[port] = state;
    return state;
}

static __inline__ s32 card_blocks_for(Card *self, s32 bytes) {
    const CardTable *table = (const CardTable *)PS2_PTR(self->vtable);
    return PS2_CALLFN(s32, (void *, s32), table->blocks_for.code)((u8 *)self + table->blocks_for.adjust, bytes);
}

static __inline__ void header_init(SaveHeader *header, u32 checksum, u32 magic) {
    header->magic = magic;
    header->checksum = checksum;
}

/* Creates the save folder on a memory card: its icon files and an empty save file. Returns 0 when it worked. */
s32 func_002D9A48(Card *self, s32 port, s32 save_size) {
    s32 command;
    s32 result;
    s32 error;
    s32 size;
    void *file;
    u8 *data;

    result = av1_fn_0036df68(port, 0, self->path + 1);
    if (result != 0) {
        return card_set_state(self, port, CARD_ERROR);
    }
    while (av1_fn_0036e400(1, &command, &result) == 0) {
    }
    if (result < -9) {
        return card_set_state(self, port, CARD_NEW);
    }
    if (result == -2) {
        return card_set_state(self, port, CARD_UNFORMATTED);
    }
    if (result == -3) {
        return card_set_state(self, port, CARD_FULL);
    }
    result = av1_fn_0036e750(port, 0, self->path, 0);
    if (result != 0) {
        return card_set_state(self, port, CARD_ERROR);
    }
    while (av1_fn_0036e400(1, &command, &result) == 0) {
    }
    if (result < -9) {
        return card_set_state(self, port, CARD_NEW);
    }
    if (result == -2) {
        return card_set_state(self, port, CARD_UNFORMATTED);
    }
    if (result == -3) {
        return card_set_state(self, port, CARD_FULL);
    }

    file = av1_fn_002867a0(self->icon_name, 0, 0);
    self->icon_size = av1_fn_00286af8(file);
    data = av1_fn_0021ca78(self->icon_size, 16, 0);
    av1_fn_00286d38(file, data, self->icon_size);
    av1_fn_00286a30(file);
    if (file != NULL) {
        av1_fn_00286720(file, 3);
    }
    error = av1_fn_002da050(self, port, self->header_name, data, ICON_HEADER);
    if (error != 0) {
        return error;
    }
    error = av1_fn_002da050(self, port, self->icon_name, data + ICON_HEADER, self->icon_size - ICON_HEADER);
    if (error != 0) {
        return error;
    }
    av1_fn_0021d098(data);

    size = card_blocks_for(self, save_size + 16) << 10;
    data = av1_fn_0021ca78(size, 64, 0);
    av1_fn_00380e38(data, 0, (u32)size);
    header_init((SaveHeader *)(void *)data, 0xffffffffU, 0x00badbadU);
    av1_fn_002da050(self, port, PS2_ADDR(self->file), data, size);
    av1_fn_0021d098(data);
    return 0;
}
