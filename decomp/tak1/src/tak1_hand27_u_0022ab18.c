#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x14];
    s32 line;  /* 0x14: buffer for one line */
    s32 size;  /* 0x18: its size */
} Console;

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d348(s32 block);
extern void av1_fn_0022c0f8(void *self, const char *line);
extern const char *av1_fn_0022ce70(const char *s);
extern void av1_fn_0022ceb0(void *s);
extern s32 av1_fn_00381438(const char *s);

/* Runs a script: splits it at newlines and semicolons, cleans each line up (tabs, slashes, backslash
 * continuations) and executes it. Returns 0 when there is no memory for the line buffer. */
s32 func_0022AB18(Console *self, const char *text) {
    s32 size = av1_fn_00381438(text) + 1;

    if (self->size < size) {
        if (self->line != 0) av1_fn_0021d348(self->line);
        self->line = 0;
    }
    if (self->line == 0) {
        self->size = size;
        self->line = av1_fn_0021d208(size);
        if (self->line == 0) return 0;
    }
    while (*text != 0) {
        char *out = (char *)PS2_PTR(self->line);

        text = av1_fn_0022ce70(text);
        while (*text != 0 && *text != '\n' && *text != ';') {
            if (*text != '\r' && *text != '\\') {
                if (*text == '\t') *out++ = ' ';
                else if (*text == '/') *out++ = '\\';
                else *out++ = *text;
            }
            if (*text != '\\') {
                text++;
            } else {
                text = av1_fn_0022ce70(text + 1);
                while (*text == '\r' || *text == '\n') text++;
            }
        }
        *out = 0;
        av1_fn_0022ceb0(out);
        if (*(const char *)PS2_PTR(self->line) != 0) av1_fn_0022c0f8(self, (const char *)PS2_PTR(self->line));
        if (*text == '\n' || *text == ';') text++;
    }
    return 1;
}
