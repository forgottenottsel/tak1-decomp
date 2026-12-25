#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0036de30(s32, s32, const void *, s32);
extern s32 av1_fn_0036dfa0(s32);
extern s32 av1_fn_0036e0f0(s32, void *, s32);
extern s32 av1_fn_0036e400(s32, s32 *, s32 *);
extern s32 av1_fn_0036e750(s32, s32, const void *, s32);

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
    u8 pad_00[4];
    s32 magic;          /* 0x04 */
    s32 vtable;         /* 0x08 */
    u8 pad_0c[4];
    s32 icon_size;      /* 0x10 */
    s32 header_name;    /* 0x14 */
    s32 icon_name;      /* 0x18 */
    s32 state[2];       /* 0x1c */
    char path[0x17];    /* 0x24: "/" and the folder's name */
    char file[1];       /* 0x3b */
} Card;

typedef struct { u32 checksum; s32 magic; } SaveHeader;

enum { CARD_NEW = 1, CARD_NO_FILE = 2, CARD_UNFORMATTED = 3, CARD_BAD_FILE = 7, CARD_ERROR = 11, CARD_LOADED = 13 };

static __inline__ s32 card_set_state(Card *self, s32 port, s32 state) {
    self->state[port] = state;
    return state;
}

static __inline__ s32 card_blocks_for(Card *self, s32 bytes) {
    const CardTable *table = (const CardTable *)PS2_PTR(self->vtable);
    return PS2_CALLFN(s32, (void *, s32), table->blocks_for.code)((u8 *)self + table->blocks_for.adjust, bytes);
}

/* Loads the save file from a memory card. `data` is where the contents go; the 16 bytes before it receive the header.
 * Returns 0 when it worked, otherwise the card's state. */
s32 func_002D93C8(Card *self, s32 port, u8 *data, s32 size) {
    s32 command;
    s32 result;
    s32 closed;
    s32 file;

    if (self->state[port] != 0) {
        return self->state[port];
    }
    result = av1_fn_0036e750(port, 0, self->path, 0);
    if (result != 0) {
        self->state[port] = CARD_ERROR;
        return CARD_ERROR;
    }
    while (av1_fn_0036e400(1, &command, &result) == 0) {
    }
    if (result < -9) {
        return card_set_state(self, port, CARD_NEW);
    }
    if (result == -2) {
        return card_set_state(self, port, CARD_UNFORMATTED);
    }
    if (result == -4) {
        return card_set_state(self, port, CARD_NO_FILE);
    }

    result = av1_fn_0036de30(port, 0, self->file, 1);
    if (result != 0) {
        return card_set_state(self, port, CARD_ERROR);
    }
    while (av1_fn_0036e400(1, &command, &result) == 0) {
    }
    file = result;
    if (file < -9) {
        return card_set_state(self, port, CARD_NEW);
    }
    if (file < -4) {
        return card_set_state(self, port, CARD_ERROR);
    }
    if (file == -2) {
        return card_set_state(self, port, CARD_UNFORMATTED);
    }
    if (file == -4) {
        return card_set_state(self, port, CARD_NO_FILE);
    }

    data -= 16;
    size = card_blocks_for(self, size + 16) << 10;
    result = av1_fn_0036e0f0(file, data, size);
    if (result != 0) {
        return card_set_state(self, port, CARD_ERROR);
    }
    while (av1_fn_0036e400(1, &command, &result) == 0) {
    }
    closed = av1_fn_0036dfa0(file);
    if (closed != 0) {
        return card_set_state(self, port, CARD_ERROR);
    }
    while (av1_fn_0036e400(1, &command, &closed) == 0) {
    }
    if (result < -9) {
        return card_set_state(self, port, CARD_NEW);
    }
    if (result < -3) {
        return card_set_state(self, port, CARD_ERROR);
    }
    if (result == -2) {
        return card_set_state(self, port, CARD_UNFORMATTED);
    }
    if (result != size) {
        return card_set_state(self, port, CARD_BAD_FILE);
    }
    if (((SaveHeader *)(void *)data)->magic != self->magic) {
        return CARD_BAD_FILE;
    }
    self->state[port] = CARD_LOADED;
    return 0;
}
