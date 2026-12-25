#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

/* A text file that is read line by line. */
struct LineReader {
    s32 file; /* 0x00: 0 when it could not be opened */
};

enum { DESTROY = 2 };

/* One name of the list. */
struct Name {
    s32 text;
    s32 length;
};

/* A list of the different lines of a text file. */
struct NameList {
    s32 count; /* 0x00 */
    u8 pad0004[4];
    s32 names; /* 0x08: Name[] */
};

extern "C" {
extern void av1_fn_002c60a0(void *list);
extern s32 av1_fn_002c6268(void *list, const char *text, s32 length);
extern s32 av1_fn_002c6370(void *list, const char *text, s32 length);
extern void av1_fn_002c6c60(void *reader);
extern void av1_fn_002c6c90(void *reader, s32 how);
extern void av1_fn_002c6d70(void *reader);
extern s32 av1_fn_002c6d98(void *reader, char *line, s32 size);
}

/* Fills the list with the lines of its file, each one once; leaves it empty when there is no room. */
extern "C" void func_002C6130(NameList *self) {
    if (self->names != 0) return;

    char line[256];
    LineReader reader;
    s32 total = 0;
    s32 length;

    av1_fn_002c6c60(&reader);
    if (reader.file != 0) {
        while (av1_fn_002c6d98(&reader, line, sizeof(line)) > 0) total++;
    }
    if (total <= 0) {
        av1_fn_002c6c90(&reader, DESTROY);
        return;
    }
    self->names = PS2_ADDR(PS2_NEW Name[total]);
    if (self->names == 0) {
        av1_fn_002c6c90(&reader, DESTROY);
        return;
    }
    self->count = 0;
    if (reader.file != 0) {
        av1_fn_002c6d70(&reader);
        while ((length = av1_fn_002c6d98(&reader, line, sizeof(line))) > 0) {
            if (av1_fn_002c6370(self, line, -1) >= 0) continue;
            if (self->count >= total || !av1_fn_002c6268(self, line, length)) {
                av1_fn_002c60a0(self);
                av1_fn_002c6c90(&reader, DESTROY);
                return;
            }
        }
    }
    av1_fn_002c6c90(&reader, DESTROY);
}
