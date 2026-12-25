#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x40];
    u8 is_unsigned; /* 0x40 */
    u8 is_hex;      /* 0x41 */
} IntegerFormat;

/* Writes a number as decimal or 0x-prefixed hex text; the text is left empty when it does not fit in size bytes. */
void func_0022D870(const IntegerFormat *format, s32 value, u8 *text, s32 size) {
    s32 length;
    u32 base;
    u32 rest;
    u32 digit;

    if (text == 0 || size <= 0) {
        return;
    }
    if (size == 1) {
        text[0] = 0;
        return;
    }
    length = 0;
    if (!format->is_unsigned && value < 0) {
        text[0] = '-';
        length = 1;
        value = -value;
    }
    base = 10;
    if (format->is_hex) {
        if (length + 2 >= size) {
            text[0] = 0;
            return;
        }
        text[length++] = '0';
        text[length++] = 'x';
        base = 16;
    }
    length++;
    for (rest = (u32)value; rest >= base; rest /= base) {
        length++;
    }
    if (length >= size) {
        text[0] = 0;
        return;
    }
    text[length--] = 0;
    do {
        digit = (u32)value % base;
        if (digit < 10) {
            text[length--] = (u8)(digit + '0');
        } else {
            text[length--] = (u8)(digit + 'a' - 10);
        }
        value = (s32)((u32)value / base);
    } while (value != 0);
}
