#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x10]; s32 models; } Level;
typedef struct { u16 count; } __attribute__((packed)) EntryList; /* little endian, not aligned */

extern u8 av1_g_00444350[];
extern const char av1_g_00423ed0[]; /* "spiritw_" */
extern const char av1_g_00423ee0[]; /* "realw_" */
extern s32 av1_fn_002be098(s32 script, s32 args);
extern void av1_fn_002bdf98(s32 script, s32 args, s32 value);
extern s32 av1_fn_0028d5c0(s32 kind, s32 a1, s32 world, s32 a3);
extern s32 av1_fn_0028e020(s32 list, s32 index);
extern s32 av1_fn_00385390(const char *a, const char *b, u32 n);
extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 a2);
extern void av1_fn_0018cdd8(s32 objects, s32 count, s32 on);

#define S32AT(o, n) (*(s32 *)PS2_PTR((o) + (n)))

static __inline__ u16 list_count(s32 list) {
    const EntryList *l = (const EntryList *)PS2_PTR(list);
    return l->count;
}
static __inline__ s32 find_objects(const Level *level) { return av1_fn_0028d5c0(0x60, 0, level->models, 0); }
#define LEVEL ((const Level *)(const void *)av1_g_00444350)
static __inline__ const char *object_name(s32 object) { return (const char *)PS2_PTR(S32AT(object, 0x94) + 0x20); }

/* Script function: collects the objects of the spirit world and of the real world, shows only the real ones and returns both lists. */
void func_0016F460(s32 script, s32 args) {
    s32 real_count = av1_fn_002be098(script, args);
    s32 spirit_count = av1_fn_002be098(script, args);
    s32 real = av1_fn_002be098(script, args);
    s32 spirit = av1_fn_002be098(script, args);
    s32 list = find_objects(LEVEL);
    if (list != 0) {
        s32 i;
        s32 next_real;
        s32 next_spirit;
        real_count = 0;
        spirit_count = 0;
        for (i = 0; i < list_count(list); i++) {
            s32 object = av1_fn_0028e020(list, i);
            if (object != 0) {
                if (av1_fn_00385390(object_name(object), av1_g_00423ed0, 8) == 0) spirit_count++;
                if (av1_fn_00385390(object_name(object), av1_g_00423ee0, 6) == 0) real_count++;
            }
        }
        if (spirit_count > 0) spirit = av1_fn_0021ca78(spirit_count * 4, 16, 0);
        if (real_count > 0) real = av1_fn_0021ca78(real_count * 4, 16, 0);
        list = find_objects(LEVEL);
        next_real = 0;
        next_spirit = 0;
        for (i = 0; i < list_count(list); i++) {
            s32 object = av1_fn_0028e020(list, i);
            if (object != 0) {
                if (av1_fn_00385390(object_name(object), av1_g_00423ed0, 8) == 0) ((s32 *)PS2_PTR(spirit))[next_spirit++] = object;
                if (av1_fn_00385390(object_name(object), av1_g_00423ee0, 6) == 0) ((s32 *)PS2_PTR(real))[next_real++] = object;
            }
        }
        av1_fn_0018cdd8(spirit, spirit_count, 0);
        av1_fn_0018cdd8(real, real_count, 1);
    }
    av1_fn_002bdf98(script, args, real_count);
    av1_fn_002bdf98(script, args, spirit_count);
    av1_fn_002bdf98(script, args, real);
    av1_fn_002bdf98(script, args, spirit);
}
