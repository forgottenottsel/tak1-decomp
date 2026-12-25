#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

typedef struct {
    u8 pad00[0x44];
    s32 name; /* text */
} Named;

/* The five bytes of "real". */
typedef struct {
    char bytes[5];
} DefaultName;

extern u8 av1_g_00428468[]; /* DefaultName */
extern void av1_fn_0038131c(char *to, const char *from); /* strcpy */
extern s32 av1_fn_00381438(const char *text); /* strlen */

/* Keeps a copy of a name, or "real" when there is none. */
void func_0022D480(Named *self, const char *name) {
    if (name && *name) {
        char *copy = PS2_NEW char[av1_fn_00381438(name) + 1];
        self->name = PS2_ADDR(copy);
        av1_fn_0038131c(copy, name);
    } else {
        char *copy = PS2_NEW char[sizeof(DefaultName)];
        self->name = PS2_ADDR(copy);
        *(DefaultName *)(void *)copy = *(const DefaultName *)(const void *)av1_g_00428468;
    }
}

}
