#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421f38; /* the game's files */
extern s32 av1_g_004283ac;  /* the console, which also reads settings files */
extern void *av1_fn_00136bf0(void);          /* the session */
extern const char *av1_fn_00139320(void *session); /* name of its level */
extern s32 av1_fn_003821d0(char *to, const char *format, ...); /* sprintf */
extern void av1_fn_00138790(void *files, char *path, const char *name);
extern char *av1_fn_002be150(s32 thread, s32 stack, u8 *must_free); /* a string argument */
extern void av1_fn_002bdfe0(s32 thread, s32 stack, f32 value);      /* returns a number */
extern s32 av1_fn_0022a950(void *console, const char *group); /* forgets a group */
extern s32 av1_fn_0022ad28(void *console, const char *group, const char *path); /* reads a group from a file */
extern void av1_fn_0022b5c0(void *console, const char *group, const char *name, void *value, s32 low, s32 high, s32 flags, s32 changed, f32 step);
extern void av1_fn_0022af58(void *console, const char *group);
extern void av1_fn_0021d348(void *memory); /* free */

#define FILES PS2_PTR(av1_gp_00421f38)
#define CONSOLE PS2_PTR(av1_g_004283ac)

/* Script call: gives the value of a setting of a group, read from the settings file of the level. */
void func_0017DC58(s32 thread, s32 stack) {
    char level[64];
    char path[128];
    u8 free_group;
    u8 free_name;
    f32 value;
    char *group;
    char *name;

    av1_fn_003821d0(level, av1_fn_00139320(av1_fn_00136bf0()));
    group = av1_fn_002be150(thread, stack, &free_group);
    name = av1_fn_002be150(thread, stack, &free_name);
    av1_fn_00138790(FILES, path, level);
    av1_fn_0022a950(CONSOLE, group);
    av1_fn_0022ad28(CONSOLE, group, path);
    av1_fn_0022b5c0(CONSOLE, group, name, &value, 0, 0, -1, 0, 1.0f);
    av1_fn_0022af58(CONSOLE, group);
    av1_fn_0022a950(CONSOLE, group);
    if (free_group && group) av1_fn_0021d348(group);
    if (free_name && name) av1_fn_0021d348(name);
    av1_fn_002bdfe0(thread, stack, value);
}
