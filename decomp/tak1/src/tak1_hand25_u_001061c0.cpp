#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* One level of the game. The texts are addresses. */
typedef struct {
    s32 name;          /* 0x00 */
    s32 id;            /* 0x04 */
    u8 chapter;        /* 0x08 */
    u8 kind;           /* 0x09 */
    s32 text_0c;       /* 0x0c */
    s32 group_text;    /* 0x10: the same for all levels of a kind */
    s32 text_14;       /* 0x14 */
    s32 value_18;      /* 0x18 */
    s32 number;        /* 0x1c: place within its kind */
    s32 value_20;      /* 0x20 */
    s32 text_24;       /* 0x24 */
} Level;

extern "C" {
extern s32 av1_g_003e3450[];    /* names of the first kind of level */
extern s32 av1_g_003e3468[];    /* names of the second kind */
extern const u8 av1_g_003ed788[];
extern const u8 av1_g_003ed838[];
extern const u8 av1_g_003ed8d8[];
extern const u8 av1_g_003ed9a8[];
extern const u8 av1_g_003eda08[];
extern const u8 av1_g_003edad0[];
extern const u8 av1_g_003edb58[];
extern const u8 av1_g_003edbb0[];
extern const u8 av1_g_003edc98[];
extern const u8 av1_g_003edd48[];
extern const u8 av1_g_003eddc8[];
extern const u8 av1_g_003ede28[];
extern const u8 av1_g_003edec0[];
extern const u8 av1_g_003edf88[];
extern const u8 av1_g_003edfe8[];
extern const u8 av1_g_003ee080[];
extern const u8 av1_g_003ee148[];
extern const u8 av1_g_003ee170[];
extern const u8 av1_g_003ee208[];
extern const u8 av1_g_003ee268[];
extern const u8 av1_g_003ee338[];
extern const u8 av1_g_003ee3d0[];
extern const u8 av1_g_003ee470[];
extern const u8 av1_g_003ee538[];
extern const u8 av1_g_003ee608[];
extern const u8 av1_g_003ee668[];
extern const u8 av1_g_003ee748[];
extern const u8 av1_g_003ee7f8[];
extern const u8 av1_g_003ee8d0[];
extern const u8 av1_g_003ee930[];
extern const u8 av1_g_003eea28[];
extern const u8 av1_g_003eeac8[];
extern const u8 av1_g_003eeb90[];
extern const u8 av1_g_003eebb8[];
extern const u8 av1_g_003eec20[];
extern const u8 av1_g_003eec80[];
extern const u8 av1_g_003eece0[];
extern const u8 av1_g_003eed40[];
extern const u8 av1_g_003eedc0[];
extern const u8 av1_g_003eee88[];
extern const u8 av1_g_003eeeb0[];
extern const u8 av1_g_003eef10[];
extern const u8 av1_g_003eef80[];
extern const u8 av1_g_003ef000[];
extern const u8 av1_g_003ef098[];
extern const u8 av1_g_003ef148[];
extern const u8 av1_g_003ef1a8[];
extern const u8 av1_g_003ef1d0[];
extern const u8 av1_g_003ef260[];
extern const u8 av1_g_003ef288[];
extern const u8 av1_g_003ef2a8[];
extern const u8 av1_g_003ef2e8[];
extern const u8 av1_g_003ef340[];
extern const u8 av1_g_003ef390[];
extern const u8 av1_g_003ef3d8[];
extern const u8 av1_g_003ef3f0[];
extern const u8 av1_g_003ef420[];
extern const u8 av1_g_003ef438[];
extern const u8 av1_g_003ef480[];
extern const u8 av1_g_003ef4b8[];
extern const u8 av1_g_003ef4f8[];
extern const u8 av1_g_003ef538[];
extern const u8 av1_g_003ef578[];
extern const u8 av1_g_003ef5b8[];
extern const u8 av1_g_003ef5e8[];
extern const u8 av1_g_003ef628[];
extern const u8 av1_g_003ef660[];
extern const u8 av1_g_003ef6a8[];
extern const u8 av1_g_003ef708[];
extern const u8 av1_g_00420798[];
extern const u8 av1_g_004207a0[];
extern const u8 av1_g_004207b0[];
extern const u8 av1_g_004207c0[];
extern const u8 av1_g_004207d0[];
extern const u8 av1_g_004207e0[];
extern const u8 av1_g_004207f0[];
extern const u8 av1_g_00420800[];
extern const u8 av1_g_00420810[];
extern const u8 av1_g_00420820[];
extern const u8 av1_g_00420830[];
extern const u8 av1_g_00420840[];
extern const u8 av1_g_00420850[];
extern const u8 av1_g_00420860[];
extern const u8 av1_g_00420870[];
extern const u8 av1_g_00420880[];
extern const u8 av1_g_00420890[];
extern const u8 av1_g_004208a0[];
extern const u8 av1_g_004208b0[];
extern const u8 av1_g_004208c0[];
extern const u8 av1_g_004208d0[];
extern const u8 av1_g_004208e0[];
extern const u8 av1_g_004208f0[];
extern const u8 av1_g_00420900[];
extern const u8 av1_g_00420910[];
extern const u8 av1_g_00420920[];
extern const u8 av1_g_00420930[];
extern const u8 av1_g_00420940[];
extern const u8 av1_g_00420950[];
extern const u8 av1_g_00420960[];
extern const u8 av1_g_00420970[];
}

static __inline__ const Level *level_data(const u8 *data) { return (const Level *)(const void *)data; }

/* The levels: those known in advance, and those whose name is looked up when the program starts.
 * The function at 0x1061c0 is the one the compiler writes to fill this table (__static_initialization_and_destruction_0). */
Level av1_g_0042d780[66] = {
    *level_data(av1_g_003ed788),
    *level_data(av1_g_003ed838),
    *level_data(av1_g_003ed8d8),
    *level_data(av1_g_003ed9a8),
    *level_data(av1_g_003eda08),
    *level_data(av1_g_003edad0),
    *level_data(av1_g_003edb58),
    *level_data(av1_g_003edbb0),
    *level_data(av1_g_003edc98),
    *level_data(av1_g_003edd48),
    *level_data(av1_g_003eddc8),
    *level_data(av1_g_003ede28),
    *level_data(av1_g_003edec0),
    *level_data(av1_g_003edf88),
    *level_data(av1_g_003edfe8),
    *level_data(av1_g_003ee080),
    *level_data(av1_g_003ee148),
    *level_data(av1_g_003ee170),
    *level_data(av1_g_003ee208),
    *level_data(av1_g_003ee268),
    *level_data(av1_g_003ee338),
    *level_data(av1_g_003ee3d0),
    *level_data(av1_g_003ee470),
    *level_data(av1_g_003ee538),
    *level_data(av1_g_003ee608),
    *level_data(av1_g_003ee668),
    *level_data(av1_g_003ee748),
    *level_data(av1_g_003ee7f8),
    *level_data(av1_g_003ee8d0),
    *level_data(av1_g_003ee930),
    *level_data(av1_g_003eea28),
    *level_data(av1_g_003eeac8),
    *level_data(av1_g_003eeb90),
    *level_data(av1_g_003eebb8),
    *level_data(av1_g_003eec20),
    *level_data(av1_g_003eec80),
    *level_data(av1_g_003eece0),
    *level_data(av1_g_003eed40),
    *level_data(av1_g_003eedc0),
    *level_data(av1_g_003eee88),
    *level_data(av1_g_003eeeb0),
    *level_data(av1_g_003eef10),
    *level_data(av1_g_003eef80),
    *level_data(av1_g_003ef000),
    *level_data(av1_g_003ef098),
    *level_data(av1_g_003ef148),
    *level_data(av1_g_003ef1a8),
    *level_data(av1_g_003ef1d0),
    *level_data(av1_g_003ef260),
    {av1_g_003e3450[1], 10, 1, 1, PS2_ADDR(av1_g_00420798), PS2_ADDR(av1_g_003ef288), PS2_ADDR(av1_g_003ef2a8), 1, 1, 13, PS2_ADDR(av1_g_004207a0)},
    {av1_g_003e3450[2], 16, 1, 1, PS2_ADDR(av1_g_004207b0), PS2_ADDR(av1_g_003ef288), PS2_ADDR(av1_g_003ef2e8), 1, 2, 12, PS2_ADDR(av1_g_004207c0)},
    {av1_g_003e3450[4], 5, 1, 1, PS2_ADDR(av1_g_004207d0), PS2_ADDR(av1_g_003ef288), PS2_ADDR(av1_g_003ef340), 1, 4, 14, PS2_ADDR(av1_g_004207e0)},
    {av1_g_003e3450[5], 7, 1, 1, PS2_ADDR(av1_g_004207f0), PS2_ADDR(av1_g_003ef288), PS2_ADDR(av1_g_003ef390), 1, 5, 9, PS2_ADDR(av1_g_00420800)},
    {av1_g_003e3450[3], 3, 1, 2, PS2_ADDR(av1_g_003ef3d8), PS2_ADDR(av1_g_003ef288), PS2_ADDR(av1_g_003ef3f0), 1, 3, 23, PS2_ADDR(av1_g_00420810)},
    {av1_g_003e3468[11], 6, 1, 2, PS2_ADDR(av1_g_00420820), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef438), 1, 11, 17, PS2_ADDR(av1_g_00420830)},
    {av1_g_003e3468[1], 4, 1, 2, PS2_ADDR(av1_g_00420840), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef480), 1, 1, 25, PS2_ADDR(av1_g_00420850)},
    {av1_g_003e3468[2], 11, 2, 2, PS2_ADDR(av1_g_00420860), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef4b8), 1, 2, 26, PS2_ADDR(av1_g_00420870)},
    {av1_g_003e3468[4], 0, 1, 2, PS2_ADDR(av1_g_00420880), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef4f8), 1, 4, 18, PS2_ADDR(av1_g_00420890)},
    {av1_g_003e3468[5], 12, 1, 2, PS2_ADDR(av1_g_004208a0), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef538), 1, 5, 24, PS2_ADDR(av1_g_004208b0)},
    {av1_g_003e3468[7], 13, 1, 2, PS2_ADDR(av1_g_004208c0), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef578), 1, 7, 11, PS2_ADDR(av1_g_004208d0)},
    {av1_g_003e3468[8], 9, 1, 2, PS2_ADDR(av1_g_004208e0), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef5b8), 1, 8, 22, PS2_ADDR(av1_g_004208f0)},
    {av1_g_003e3468[9], 18, 1, 2, PS2_ADDR(av1_g_00420900), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef5e8), 1, 9, 15, PS2_ADDR(av1_g_00420910)},
    {av1_g_003e3468[10], 17, 1, 2, PS2_ADDR(av1_g_00420920), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef628), 1, 10, 16, PS2_ADDR(av1_g_00420930)},
    {av1_g_003e3468[12], 15, 2, 2, PS2_ADDR(av1_g_00420940), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef660), 1, 12, 20, PS2_ADDR(av1_g_00420950)},
    {av1_g_003e3468[13], 7, 1, 2, PS2_ADDR(av1_g_00420960), PS2_ADDR(av1_g_003ef420), PS2_ADDR(av1_g_003ef6a8), 1, 13, 21, PS2_ADDR(av1_g_00420970)},
    *level_data(av1_g_003ef708),
};
