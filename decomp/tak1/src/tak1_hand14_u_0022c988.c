#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0022a6e0(s32 console, const char *format, ...);
extern void av1_fn_0022a730(s32 console, const char *format, ...);
extern void av1_fn_0022a780(s32 console, const char *format, ...);
extern s32 av1_fn_0022aa80(s32 console, const char *name);
extern s32 av1_fn_0022aae0(s32 console, const char *name);
extern const char *av1_fn_0022cd78(const char *text, const char *separator, char *before, s32 size, void *was_split);
extern s32 av1_fn_0022f1f0(s32 context, const char *name);
/* "Setting context '%s'." */
extern const char av1_g_0040e2e8[];
/* "Unknown variable context '%s'." */
extern const char av1_g_0040e3a0[];
/* "Unknown variable '%s'." */
extern const char av1_g_0040e460[];
/* "'%s' is read only." */
extern const char av1_g_0040e478[];
/* "Error setting '%s' to '%s'." */
extern const char av1_g_0040e490[];
/* "Error getting value for '%s'." */
extern const char av1_g_0040e4b0[];
/* "'%s' is write only." */
extern const char av1_g_0040e4d0[];
/* "." */
extern const char av1_g_004284a0[];
/* "%s.%s = %s" */
extern const char av1_g_00428548[];
/* "%s = %s" */
extern const char av1_g_00428558[];

typedef struct { s32 items; s32 count; } List;
typedef struct { u8 pad00[8]; s32 contexts; s32 pad0c; s32 current; } Console;
typedef struct { char text[0x1000]; } Text;
/* The part of "context.variable" before the point. */
typedef struct { char context[0x100]; u8 has_context; } SplitName;
typedef struct { s16 delta; s16 pad02; s32 function; } Method;
typedef struct {
    u8 pad00[0x20];
    Method set;       /* 0x20 */
    Method get;       /* 0x28 */
    Method changed;   /* 0x30 */
} VariableVtbl;
typedef struct { s32 flags; s32 vtable; } Variable;

static __inline__ const s32 *list_at(const List *list, s32 index) {
    if (index >= list->count) return NULL;
    return (const s32 *)PS2_PTR(list->items) + index;
}
static __inline__ s32 global_context(const Console *console) { return *list_at((const List *)PS2_PTR(console->contexts), 0); }
static __inline__ char *text_chars(Text *text) { return text->text; }

#define VTABLE(variable) ((const VariableVtbl *)PS2_PTR((variable)->vtable))
static __inline__ s32 variable_get(const Variable *variable, char *text, s32 size) {
    return PS2_CALLFN(s32, (const void *, char *, s32), VTABLE(variable)->get.function)((const u8 *)variable + VTABLE(variable)->get.delta, text, size);
}
static __inline__ s32 variable_set(Variable *variable, const char *text) {
    return PS2_CALLFN(s32, (void *, const char *), VTABLE(variable)->set.function)((u8 *)variable + VTABLE(variable)->set.delta, text);
}
static __inline__ void variable_changed(Variable *variable) {
    PS2_CALLFN(void, (void *), VTABLE(variable)->changed.function)((u8 *)variable + VTABLE(variable)->changed.delta);
}
static __inline__ s32 variable_read_only(const Variable *variable) { return variable->flags & 1; }
static __inline__ s32 variable_write_only(const Variable *variable) { return (variable->flags >> 1) & 1; }
static __inline__ s32 variable_quiet(const Variable *variable) { return (variable->flags >> 2) & 1; }
static __inline__ s32 variable_takes_empty(const Variable *variable) { return (variable->flags >> 3) & 1; }

/* Prints a variable, or sets it when there is text; the text may name another variable to copy from. */
s32 func_0022c988(Console *self, const char *context_name, const char *name, const char *text) {
    SplitName split;
    Text value;
    Variable *variable;
    s32 previous = self->current;

    if (context_name != 0) {
        if (context_name[0] == 0) {
            self->current = global_context(self);
        } else if (!av1_fn_0022aae0(PS2_ADDR(self), context_name)) {
            av1_fn_0022a780(PS2_ADDR(self), av1_g_0040e3a0, context_name);
            return 0;
        }
    }
    variable = (Variable *)PS2_PTR(av1_fn_0022f1f0(self->current, name));
    if (variable == 0) {
        variable = (Variable *)PS2_PTR(av1_fn_0022f1f0(global_context(self), name));
        if (variable == 0) {
            if (av1_fn_0022aae0(PS2_ADDR(self), name)) {
                av1_fn_0022a780(PS2_ADDR(self), av1_g_0040e2e8, name);
                return 1;
            }
            av1_fn_0022a780(PS2_ADDR(self), av1_g_0040e460, name);
            self->current = previous;
            return 0;
        }
    }
    if ((text != 0 && text[0] != 0) || variable_takes_empty(variable)) {
        const char *source_name;
        const Variable *source;
        s32 context;
        s32 done;

        if (variable_read_only(variable)) {
            av1_fn_0022a730(PS2_ADDR(self), av1_g_0040e478, name);
            self->current = previous;
            return 0;
        }
        source_name = av1_fn_0022cd78(text, av1_g_004284a0, split.context, sizeof(split.context) - 1, &split.has_context);
        if (!split.has_context) {
            context = self->current;
            source_name = text;
        } else if (split.context[0] != 0) {
            context = av1_fn_0022aa80(PS2_ADDR(self), split.context);
        } else {
            context = global_context(self);
        }
        source = (const Variable *)PS2_PTR(context != 0 ? av1_fn_0022f1f0(context, source_name) : 0);
        if (source == 0 || variable_write_only(source) || !variable_get(source, text_chars(&value), sizeof(value) - 1)) {
            done = variable_set(variable, text);
        } else {
            done = variable_set(variable, text_chars(&value));
        }
        if (!done) {
            av1_fn_0022a730(PS2_ADDR(self), av1_g_0040e490, name, text);
            self->current = previous;
            return 0;
        }
        variable_changed(variable);
        if (!variable_quiet(variable)) {
            if (!variable_get(variable, text_chars(&value), sizeof(value) - 1)) {
                av1_fn_0022a730(PS2_ADDR(self), av1_g_0040e4b0, name);
                self->current = previous;
                return 0;
            }
            if (context_name != 0) av1_fn_0022a780(PS2_ADDR(self), av1_g_00428548, context_name, name, text_chars(&value));
            else av1_fn_0022a780(PS2_ADDR(self), av1_g_00428558, name, text_chars(&value));
        }
    } else {
        if (variable_write_only(variable)) {
            av1_fn_0022a730(PS2_ADDR(self), av1_g_0040e4d0, name);
            self->current = previous;
            return 0;
        }
        if (!variable_get(variable, text_chars(&value), sizeof(value) - 1)) {
            av1_fn_0022a730(PS2_ADDR(self), av1_g_0040e4b0, name);
            self->current = previous;
            return 0;
        }
        if (context_name != 0) av1_fn_0022a6e0(PS2_ADDR(self), av1_g_00428548, context_name, name, text_chars(&value));
        else av1_fn_0022a6e0(PS2_ADDR(self), av1_g_00428558, name, text_chars(&value));
    }
    self->current = previous;
    return 1;
}
