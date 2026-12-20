/* Derived from newlib stdio (4.4BSD vfiprintf), reconstructed from the retail binary.
 * Altered source version. Copyright (c) The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause. See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_003ea4dc;
extern s32 av1_g_003eacd8;
extern s32 av1_fn_003832d8(s32, void *, const char *, s32, void *);
extern s32 av1_fn_00380c84(s32, s32, s32);
extern s32 av1_fn_00388db8(s32, s32, s32, s32);
extern u8 av1_g_0041f300[];
extern u8 av1_g_0041f2a0[];
extern u8 av1_g_0041f2b8[];
extern s32 av1_fn_00389b00(s32, s32, s32);
extern s32 av1_fn_00381438(const char *s);
extern u8 av1_g_0041f2c0[];
extern u8 av1_g_0041f2d8[];
extern u64 av1_fn_00392300(u64, u64);
extern u64 av1_fn_00391d30(u64, u64);
extern u8 av1_g_0041f280[];
extern u8 av1_g_0041f290[];

/* output stream fields */
#define FP_P(fp) (*(u32 *)((fp) + 0x0))
#define FP_FLAGS(fp) (*(u16 *)((fp) + 0xc))
#define FP_FLAGW(fp) (*(s32 *)((fp) + 0xc))
#define FP_FILE(fp) (*(s16 *)((fp) + 0xe))

#define ALT 0x001
#define HEXPREFIX 0x002
#define LADJUST 0x004
#define LONGINT 0x010
#define QUADINT 0x020
#define SHORTINT 0x040
#define ZEROPAD 0x080

#define BUF 40
#define PADSIZE 16

#define PRINTV(ptr, len) \
    { \
        if (FP_FLAGS(fp) & 0x200) { \
            av1_fn_00380c84(FP_P(fp), PS2_ADDR(ptr), (len)); \
            FP_P(fp) += (len); \
        } else { \
            if (FP_FLAGW(fp) == 0) { \
                FP_FILE(fp) = 1; \
            } \
            av1_fn_00388db8(FP_FILE(fp), PS2_ADDR(ptr), (len), 0); \
        } \
    }
#define PRINTK(ptr, len) \
    { \
        if (FP_FLAGS(fp) & 0x200) { \
            __builtin_memcpy(PS2_PTR(FP_P(fp)), (ptr), (len)); \
            FP_P(fp) += (len); \
        } else { \
            if (FP_FLAGW(fp) == 0) { \
                FP_FILE(fp) = 1; \
            } \
            av1_fn_00388db8(FP_FILE(fp), PS2_ADDR(ptr), (len), 0); \
        } \
    }
#define PAD(howmany, with) \
    { \
        if ((n = (howmany)) > 0) { \
            while (n > PADSIZE) { \
                PRINTK(with, PADSIZE); \
                n -= PADSIZE; \
            } \
            PRINTV(with, n); \
        } \
    }

#define ARG(t) (ap += 8, *(t *)(ap - 8))
#define SARG() \
    (flags & QUADINT ? ARG(s64) \
                     : flags & LONGINT ? ARG(s64) : flags & SHORTINT ? (s64)ARG(s16) : (s64)ARG(s32))
#define UARG() \
    (flags & QUADINT ? ARG(u64) \
                     : flags & LONGINT ? ARG(u64) : flags & SHORTINT ? (u64)ARG(u16) : (u64)ARG(u32))
#define to_digit(c) ((c) - '0')
#define is_digit(c) ((u32)to_digit(c) <= 9)
#define to_char(n) ((n) + '0')

s32 func_00388EC0(s32 data, u8 *fp, const char *fmt0, u8 *ap) {
    char buf[BUF];
    char ox[2];
    char sign;
    s32 wc;
    s32 state;
    const char *fmt;
    s32 ch;
    s32 n;
    s32 m;
    char *cp;
    s32 ret;
    s32 width;
    s32 prec;
    u64 _uquad;
    enum { OCT, DEC, HEX } base;
    s32 dprec;
    s32 realsz;
    s32 size;
    s32 flags;
    const char *xdigs;
    s32 *pwc;
    s32 *pst;

    (void)data;
    fmt = fmt0;
    state = 0;
    ret = 0;
    pwc = &wc;
    pst = &state;

    for (;;) {
        cp = (char *)fmt;
        while ((n = av1_fn_003832d8(av1_g_003ea4dc, pwc, fmt, av1_g_003eacd8, pst)) > 0) {
            fmt += n;
            if (wc == '%') {
                fmt--;
                break;
            }
        }
        if ((m = fmt - cp) != 0) {
            PRINTV(cp, m);
            ret += m;
        }
        if (n <= 0) {
            goto done;
        }
        fmt++;

        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

    rflag:
        ch = *fmt++;
    reswitch:
        switch (ch) {
        case ' ':
            if (!sign) {
                sign = ' ';
            }
            goto rflag;
        case '#':
            flags |= ALT;
            goto rflag;
        case '*':
            if ((width = ARG(s32)) >= 0) {
                goto rflag;
            }
            width = -width;
            /* fall through */
        case '-':
            flags |= LADJUST;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') {
                n = ARG(s32);
                prec = n < 0 ? -1 : n;
                goto rflag;
            }
            n = 0;
            while (is_digit(ch)) {
                n = 10 * n + to_digit(ch);
                ch = *fmt++;
            }
            prec = n < 0 ? -1 : n;
            goto reswitch;
        case '0':
            flags |= ZEROPAD;
            goto rflag;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            n = 0;
            do {
                n = 10 * n + to_digit(ch);
                ch = *fmt++;
            } while (is_digit(ch));
            width = n;
            goto reswitch;
        case 'h':
            flags |= SHORTINT;
            goto rflag;
        case 'l':
            if (*fmt == 'l') {
                fmt++;
                flags |= QUADINT;
            } else {
                flags |= LONGINT;
            }
            goto rflag;
        case 'q':
            flags |= QUADINT;
            goto rflag;
        case 'c':
            *(cp = buf) = (char)ARG(s32);
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= LONGINT;
            /* fall through */
        case 'd':
        case 'i':
            _uquad = SARG();
            if ((s64)_uquad < 0) {
                _uquad = -_uquad;
                sign = '-';
            }
            base = DEC;
            goto number;
        case 'n':
            if (flags & QUADINT) {
                *(s64 *)PS2_PTR(ARG(s32)) = ret;
            } else if (flags & LONGINT) {
                *(s64 *)PS2_PTR(ARG(s32)) = ret;
            } else if (flags & SHORTINT) {
                *(s16 *)PS2_PTR(ARG(s32)) = ret;
            } else {
                *(s32 *)PS2_PTR(ARG(s32)) = ret;
            }
            continue;
        case 'O':
            flags |= LONGINT;
            /* fall through */
        case 'o':
            _uquad = UARG();
            base = OCT;
            goto nosign;
        case 'p':
            _uquad = (s64)ARG(s32);
            base = HEX;
            xdigs = (const char *)av1_g_0041f2a0;
            flags |= HEXPREFIX;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = (char *)PS2_PTR(ARG(s32))) == 0) {
                cp = (char *)av1_g_0041f2b8;
            }
            if (prec >= 0) {
                s32 p = av1_fn_00389b00(PS2_ADDR(cp), 0, prec);

                if (p != 0) {
                    size = p - PS2_ADDR(cp);
                    if (size > prec) {
                        size = prec;
                    }
                } else {
                    size = prec;
                }
            } else {
                size = av1_fn_00381438(cp);
            }
            sign = '\0';
            break;
        case 'U':
            flags |= LONGINT;
            /* fall through */
        case 'u':
            _uquad = UARG();
            base = DEC;
            goto nosign;
        case 'X':
            xdigs = (const char *)av1_g_0041f2c0;
            goto hex;
        case 'x':
            xdigs = (const char *)av1_g_0041f2a0;
        hex:
            _uquad = UARG();
            base = HEX;
            if (flags & ALT && _uquad != 0) {
                flags |= HEXPREFIX;
            }
        nosign:
            sign = '\0';
        number:
            if ((dprec = prec) >= 0) {
                flags &= ~ZEROPAD;
            }
            cp = buf + BUF;
            if (_uquad != 0 || prec != 0) {
                switch (base) {
                case OCT:
                    do {
                        *--cp = (char)to_char(_uquad & 7);
                        _uquad >>= 3;
                    } while (_uquad);
                    if (flags & ALT && *cp != '0') {
                        *--cp = '0';
                    }
                    break;
                case DEC:
                    while (_uquad >= 10) {
                        *--cp = (char)to_char(av1_fn_00392300(_uquad, 10));
                        _uquad = av1_fn_00391d30(_uquad, 10);
                    }
                    *--cp = (char)to_char(_uquad);
                    break;
                case HEX:
                    do {
                        *--cp = xdigs[(s32)(_uquad & 15)];
                        _uquad >>= 4;
                    } while (_uquad);
                    break;
                default:
                    cp = (char *)av1_g_0041f2d8;
                    size = av1_fn_00381438(cp);
                    goto skipsize;
                }
            }
            size = buf + BUF - cp;
        skipsize:
            break;
        default:
            if (ch == '\0') {
                goto done;
            }
            cp = buf;
            *cp = (char)ch;
            size = 1;
            sign = '\0';
            break;
        }

        realsz = dprec > size ? dprec : size;
        if (sign) {
            realsz++;
        } else if (flags & HEXPREFIX) {
            realsz += 2;
        }

        if ((flags & (LADJUST | ZEROPAD)) == 0) {
            PAD(width - realsz, av1_g_0041f280);
        }
        if (sign) {
            PRINTK(&sign, 1);
        } else if (flags & HEXPREFIX) {
            ox[0] = '0';
            ox[1] = (char)ch;
            PRINTK(ox, 2);
        }
        if ((flags & (LADJUST | ZEROPAD)) == ZEROPAD) {
            PAD(width - realsz, av1_g_0041f290);
        }
        PAD(dprec - size, av1_g_0041f290);
        PRINTV(cp, size);
        if (flags & LADJUST) {
            PAD(width - realsz, av1_g_0041f280);
        }
        ret += width > realsz ? width : realsz;
    }
done:
    if (!(FP_FLAGS(fp) & 0x200)) {
        av1_fn_00388db8(FP_FILE(fp), 0, 0, 1);
    }
    return ret;
}
