#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Console command: a pointer to member function (this delta, vtable index, function) and its name. */
typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
    s32 name;
    s32 pad;
} Command_22c0f8;

typedef struct {
    u8 pad_00[0x1c];
    s32 commands;
    s32 command_count;
} Console_22c0f8;

extern void av1_fn_0022c988(void *self, const char *object, const char *variable, const char *args);
extern const char *av1_fn_0022cd78(const char *text, const char *delims, char *out, s32 max_len, u8 *found);
extern s32 av1_fn_00385298(const char *a, const char *b);
extern const char av1_g_00428498[]; /* " " */
extern const char av1_g_004284a0[]; /* "." */

#define COMMAND(self, i) ((Command_22c0f8 *)PS2_PTR((i) * (s32)sizeof(Command_22c0f8) + (self)->commands))

/* Runs one console line: a comment, a known command, or an assignment to "variable" or "object.variable". */
s32 func_0022C0F8(Console_22c0f8 *self, const char *line) {
    char word[256];
    char object[256];
    u8 found;
    const char *rest;
    s32 i;

    if (*line == '#') {
        return 1;
    }
    line = av1_fn_0022cd78(line, av1_g_00428498, word, 255, 0);
    for (i = 0; i < self->command_count; i++) {
        if (av1_fn_00385298(word, (const char *)PS2_PTR(COMMAND(self, i)->name)) == 0) {
            Command_22c0f8 *cmd = COMMAND(self, i);
            return PS2_CALLFN(s32, (u8 *, const char *, const char *), cmd->fn)((u8 *)self + cmd->delta, word, line);
        }
    }
    rest = av1_fn_0022cd78(word, av1_g_004284a0, object, 255, &found);
    if (found) {
        av1_fn_0022c988(self, object, rest, line);
    } else {
        av1_fn_0022c988(self, 0, word, line);
    }
    return 1;
}
