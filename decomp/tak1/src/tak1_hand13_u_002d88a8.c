#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0036ba50(void *clock);     /* reads the console's clock chip, in BCD */
extern s32 av1_fn_003767b0(void);
extern s32 av1_fn_00376880(void);
extern void av1_fn_00376c50(void *clock);    /* Japanese time to local time */
extern f32 av1_fn_0037d068(f32 x, f32 y);    /* fmodf */

typedef struct {
    u8 status;
    u8 second;       /* 0x01 */
    u8 minute;       /* 0x02 */
    u8 hour;         /* 0x03 */
    u8 pad_04;
    u8 day;          /* 0x05 */
    u8 month;        /* 0x06 */
    u8 year;         /* 0x07 */
} Clock;

typedef struct {
    s32 year;        /* 0x00 */
    s32 month;       /* 0x04 */
    s32 day;         /* 0x08 */
    s32 hour;        /* 0x0c */
    s32 minute;      /* 0x10 */
    s32 second;      /* 0x14 */
    u8 summer_time;  /* 0x18 */
    s32 date_format; /* 0x1c */
} Date;

static __inline__ s32 from_bcd(const u8 *bcd) {
    return (s32)((f32)((*bcd >> 4) * 10) + av1_fn_0037d068((f32)*bcd, 16.0f));
}

/* The current date and time. */
Date func_002D88A8(void) {
    Date date;
    Clock clock;
    s32 format;
    s32 summer;
    av1_fn_0036ba50(&clock);
    av1_fn_00376c50(&clock);
    format = av1_fn_003767b0();
    summer = av1_fn_00376880();
    if (clock.year == 0x99) {
        date.year = 1999;
    } else {
        date.year = (s32)((f32)((clock.year >> 4) * 10 + 2000) + av1_fn_0037d068((f32)clock.year, 16.0f));
    }
    date.month = from_bcd(&clock.month);
    date.day = from_bcd(&clock.day);
    if (summer == 1) {
        date.summer_time = 1;
    } else {
        date.summer_time = 0;
    }
    date.hour = from_bcd(&clock.hour);
    date.minute = from_bcd(&clock.minute);
    date.second = from_bcd(&clock.second);
    switch (format) {
    case 0:
        date.date_format = 0;
        break;
    case 2:
        date.date_format = 2;
        break;
    case 1:
    default:
        date.date_format = 1;
        break;
    }
    return date;
}
