/* Sound bank: the lists of sounds. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define LIST_COUNT 3
#define NO_SOUND 0xffff

typedef struct { char text[5]; } Name;
typedef struct { s32 rate, channels, flags; } Format;
typedef struct { s32 count; Format first, second; } ListSetup;
typedef struct {
    u8 pad00[4]; u16 first_sound; u8 pad06[6]; u16 second_sound; u8 pad0e[6]; u8 is_free; u8 pad15[3];
} Entry;
typedef struct {
    u8 pad00[0xe];
    char name[0x20];              /* 0x0e */
    u16 current;                  /* 0x2e */
    u16 next;                     /* 0x30 */
    u16 volume;                   /* 0x32 */
    u16 fade;                     /* 0x34 */
    u8 pad36[0xe];
    ListSetup setup[LIST_COUNT];  /* 0x44 */
    s32 entries[LIST_COUNT];      /* 0x98: address of each list */
    s32 count[LIST_COUNT];        /* 0xa4 */
} Bank;

extern u8 av1_g_004374b0[]; /* the bank */
extern u8 av1_g_00428ac8[]; /* "none" */
extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 flags); /* allocates memory */
extern void *av1_fn_00380e38(void *memory, s32 value, u32 size); /* memset */
extern void av1_fn_0025bfc8(void *entry, u16 rate, u16 channels, u16 flags, u16 rate2, u16 channels2, u16 flags2);

#define BANK ((Bank *)av1_g_004374b0)
#define ENTRY(list, i) (&((Entry *)PS2_PTR(BANK->entries[list]))[i])

/* Clears the bank and makes its three lists, each with as many free entries as its setup asks for. */
void func_002548C0(void) {
    s32 list;
    s32 i;

    *(Name *)BANK->name = *(const Name *)av1_g_00428ac8;
    BANK->current = NO_SOUND;
    BANK->next = NO_SOUND;
    BANK->volume = 0;
    BANK->fade = 0;
    for (list = 0; list < LIST_COUNT; list++) {
        if (BANK->setup[list].count == 0) continue;
        BANK->count[list] = BANK->setup[list].count;
        BANK->entries[list] = av1_fn_0021ca78(BANK->count[list] * (s32)sizeof(Entry), 16, 0);
        av1_fn_00380e38(PS2_PTR(BANK->entries[list]), 0, BANK->count[list] * sizeof(Entry));
        for (i = 0; i < BANK->count[list]; i++) {
            ENTRY(list, i)->first_sound = 0;
            ENTRY(list, i)->second_sound = 0;
            av1_fn_0025bfc8(ENTRY(list, i), BANK->setup[list].first.rate, BANK->setup[list].first.channels, BANK->setup[list].first.flags,
                            BANK->setup[list].second.rate, BANK->setup[list].second.channels, BANK->setup[list].second.flags);
            ENTRY(list, i)->is_free = 1;
        }
    }
}
