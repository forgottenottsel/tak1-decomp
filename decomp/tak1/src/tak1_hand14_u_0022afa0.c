#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021a708(s32 heap);
extern s32 av1_fn_0021a6b0(const char *text);
extern s32 av1_fn_0021a748(void);
extern void av1_fn_0022a730(s32 console, const char *format, ...);
extern void av1_fn_0022a780(s32 console, const char *format, ...);
extern s32 av1_fn_0022aa80(s32 console, const char *name);
extern void av1_fn_0022d0d0(s32 console, const char *path, char *full_path);
extern s32 av1_fn_0022f250(s32 context, s32 *iter);
extern void av1_fn_00286720(s32 file, s32 how);
extern s32 av1_fn_002867a0(s32 path, s32 write, s32 text);
extern void av1_fn_00286cc8(s32 file, const char *format, ...);
extern void av1_fn_00380ef8(char *dst, const char *src);
extern void av1_fn_0038131c(char *dst, const char *src);
extern s32 av1_fn_00381438(const char *s);
extern const char av1_g_0040e278[];
extern const char av1_g_0040e298[];
extern const char av1_g_0040e2b8[];
extern const char av1_g_00428430[];
extern const char av1_g_00428438[];
extern const char av1_g_00428448[];
extern const char av1_g_00428458[];
extern const char av1_g_00428460[];

typedef struct { u8 pad00[0x24]; s32 path; } Context;
typedef struct {
    u8 pad00[0x10];
    s16 name_delta;   /* 0x10 */
    s16 pad12;
    s32 get_name;
    u8 pad18[0x10];
    s16 value_delta;  /* 0x28 */
    s16 pad2a;
    s32 get_value;
} VariableVtbl;
typedef struct { s32 flags; s32 vtable; } Variable;
#define VARIABLE_READ_ONLY 1

#define VTABLE(variable) ((const VariableVtbl *)PS2_PTR((variable)->vtable))
static __inline__ s32 variable_name(const Variable *variable) {
    return PS2_CALLFN(s32, (const void *), VTABLE(variable)->get_name)((const u8 *)variable + VTABLE(variable)->name_delta);
}
static __inline__ s32 variable_value(const Variable *variable, char *text, s32 size) {
    return PS2_CALLFN(s32, (const void *, char *, s32), VTABLE(variable)->get_value)((const u8 *)variable + VTABLE(variable)->value_delta, text, size);
}
static __inline__ s32 variable_takes_empty(const Variable *variable) { return (variable->flags >> 3) & 1; }
static __inline__ s32 variable_not_saved(const Variable *variable) { return (variable->flags >> 4) & 1; }

typedef struct { char text[0x1000]; } Text;
static __inline__ char *text_chars(Text *text) { return text->text; }
/* Console command that saves a context's variables; "./name" means next to the file the context came from. */
s32 func_0022afa0(s32 console, const char *name, const char *path) {
    char beside[0x200];
    char full_path[0x200];
    Text value;
    s32 iter;
    s32 where;
    s32 heap;
    s32 file;
    const Variable *variable;
    const Context *context = (const Context *)PS2_PTR(av1_fn_0022aa80(console, name));

    if (context == 0) return 0;
    if (path == 0 || path[0] == 0) {
        path = (const char *)PS2_PTR(context->path);
        if (path == 0) path = name;
    } else if (path[0] == '.' && (path[1] == '/' || path[1] == '\\') && context->path != 0) {
        s32 i;
        av1_fn_0038131c(beside, (const char *)PS2_PTR(context->path));
        for (i = av1_fn_00381438(beside) - 1; i >= 0; i--) {
            if (beside[i] == '/' || beside[i] == '\\') {
                beside[i + 1] = 0;
                av1_fn_00380ef8(beside, path + 2);
                path = beside;
                break;
            }
        }
    }
    av1_fn_0022d0d0(console, path, full_path);
    where = av1_fn_0021a6b0(full_path);
    heap = av1_fn_0021a748();
    av1_fn_0021a708(0);
    file = av1_fn_002867a0(where, 1, 1);
    av1_fn_0021a708(heap);
    if (file == 0) {
        av1_fn_0022a730(console, av1_g_0040e278, where);
        return 0;
    }
    av1_fn_00286cc8(file, av1_g_0040e298, PS2_ADDR(context));
    av1_fn_00286cc8(file, av1_g_00428430);
    av1_fn_00286cc8(file, av1_g_00428438, PS2_ADDR(context));
    iter = 0;
    while ((variable = (const Variable *)PS2_PTR(av1_fn_0022f250(PS2_ADDR(context), &iter))) != 0) {
        if (variable_takes_empty(variable) || variable_not_saved(variable)) continue;
        if (!variable_value(variable, text_chars(&value), sizeof(value) - 1)) continue;
        if (variable->flags & VARIABLE_READ_ONLY) av1_fn_00286cc8(file, av1_g_00428448, variable_name(variable), text_chars(&value));
        else av1_fn_00286cc8(file, av1_g_00428458, variable_name(variable), text_chars(&value));
    }
    av1_fn_00286cc8(file, av1_g_00428460);
    if (file != 0) av1_fn_00286720(file, 3);
    av1_fn_0022a780(console, av1_g_0040e2b8, PS2_ADDR(context), where);
    return 1;
}
