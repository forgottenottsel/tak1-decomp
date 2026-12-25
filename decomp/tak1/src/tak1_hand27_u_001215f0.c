#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct {
    u8 flag00;            /* 0x00 */
    s32 field04;          /* 0x04 */
    s32 field08;          /* 0x08 */
    u8 flag0c, flag0d;
    s32 field10;          /* 0x10 */
    s32 field14, field18, field1c, field20;
    s32 numbers[12];     /* 0x24 */
    s32 field54[3];
    s32 field60;
    char variable[0x40]; /* 0x64 */
    char file[0x40];     /* 0xa4 */
} Settings;

extern const char av1_g_00421ae0[] __attribute__((aligned(8))); /* "var\" */
extern const char av1_g_00421ae8[] __attribute__((aligned(8))); /* "bigjuju.vap" */
extern void av1_fn_003636e8(void);

/* Fills in the settings of the Big Juju effect. */
void func_001215F0(void *self, Settings *settings) {
    (void)self;
    settings->flag00 = 1;
    settings->field04 = 16;
    settings->field10 = 16;
    settings->field08 = 24;
    settings->flag0c = 1;
    settings->flag0d = 0;
    settings->numbers[0] = 1300;
    settings->numbers[1] = 600;
    settings->numbers[2] = 900;
    settings->numbers[3] = 10;
    settings->numbers[4] = 50;
    settings->numbers[5] = 1800;
    settings->numbers[6] = 50;
    settings->numbers[7] = 3;
    settings->numbers[8] = 2000;
    settings->numbers[9] = 90;
    settings->numbers[10] = 400;
    settings->numbers[11] = 550;
    settings->field60 = 50;
    settings->field18 = 12;
    settings->field1c = 18000;
    settings->field20 = 0;
    __builtin_memcpy(settings->variable, av1_g_00421ae0, sizeof("var\\"));
    __builtin_memcpy(settings->file, av1_g_00421ae8, sizeof("bigjuju.vap"));
    av1_fn_003636e8();
}
