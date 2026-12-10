/*
 * $Id: subscanf.c,v 1.1 2026-12-10 20:51:46+05:30 Cprogrammer Exp mbhangui $
 *
 * written by Claude (Anthropic)
 */
#include "subscanf.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include "substdio.h"

#define SUBSCANF_EOF (-1)

enum { L_NONE, L_HH, L_H, L_L, L_LL, L_J, L_Z, L_T, L_BIGL };

struct sc {
	substdio       *s;
	int             nread; /* bytes consumed so far, for %n */
};

/*
 * getc replacement: returns 0..255, or -1 on EOF/error 
 */
static int
sc_get(struct sc *c)
{
	char            ch;
	if (substdio_get(c->s, &ch, 1) <= 0)
		return -1;
	c->nread++;
	return (unsigned char) ch;
}

/*
 * ungetc replacement: only valid right after a successful sc_get() 
 */
static void
sc_unget(struct sc *c)
{
	substdio_SEEK(c->s, -1); /* byte is still at x[n-1] */
	c->nread--;
}

static void
skipws(struct sc *c)
{
	int             ch;
	while ((ch = sc_get(c)) >= 0) {
		if (!isspace(ch)) {
			sc_unget(c);
			return;
		}
	}
}

static int
dig(int ch)
{
	if (ch >= '0' && ch <= '9')
		return ch - '0';
	if (ch >= 'a' && ch <= 'z')
		return ch - 'a' + 10;
	if (ch >= 'A' && ch <= 'Z')
		return ch - 'A' + 10;
	return 99;
}

/*
 * returns 1 = ok, 0 = matching failure, -1 = input failure (EOF) 
 */
static int
scan_int(struct sc *c, int base, int left, int *neg, unsigned long long *val, int *ovf)
{
	unsigned long long v = 0;
	int             ch, d, digits = 0;

	if (left <= 0)
		left = INT_MAX;
	*neg = *ovf = 0;

	ch = sc_get(c);
	if (ch < 0)
		return -1;

	if (ch == '+' || ch == '-') {
		*neg = (ch == '-');
		if (--left == 0)
			return 0;
		if ((ch = sc_get(c)) < 0)
			return 0;
	}

	if (ch == '0' && (base == 0 || base == 16)) {
		digits = 1;
		left--;
		ch = left > 0 ? sc_get(c) : -1;
		if (ch == 'x' || ch == 'X') {
			digits = 0;
			base = 16;
			left--;
			ch = left > 0 ? sc_get(c) : -1;
		} else
		if (base == 0) {
			base = 8;
		}
	}
	if (base == 0)
		base = 10;

	while (ch >= 0 && (d = dig(ch)) < base) {
		digits++;
		if (v > (ULLONG_MAX - d) / base)
			*ovf = 1;
		else
			v = v * base + d;
		if (--left == 0) {
			ch = -1;
			break;
		}
		ch = sc_get(c);
	}
	if (ch >= 0)
		sc_unget(c);

	*val = v;
	return digits ? 1 : 0;
}

/*
 * collects [sign] digits [. digits] [e [sign] digits] into buf 
 */
static int
scan_float(struct sc *c, int left, char *buf, size_t max)
{
	size_t          n = 0;
	int             ch, digits = 0;

	if (left <= 0 || left > (int) max - 1)
		left = (int) max - 1;

	ch = sc_get(c);
	if (ch < 0)
		return -1;

#define ADV() do { buf[n++] = (char)ch; \
                   ch = (--left > 0) ? sc_get(c) : -1; } while (0)
#define ISD() (ch >= '0' && ch <= '9')

	if (ch == '+' || ch == '-') {
		ADV();
		if (ch < 0)
			return 0;
	}
	while (ISD()) {
		ADV();
		digits++;
	}
	if (ch == '.') {
		ADV();
		while (ISD()) {
			ADV();
			digits++;
		}
	}
	if (!digits) {
		if (ch >= 0)
			sc_unget(c);
		return 0;
	}

	if (ch == 'e' || ch == 'E') {
		ADV();
		if (ch == '+' || ch == '-')
			ADV();
		if (!ISD()) {
			if (ch >= 0)
				sc_unget(c);
			return 0;
		}
		while (ISD())
			ADV();
	}
	if (ch >= 0)
		sc_unget(c);
	buf[n] = 0;
	return 1;
#undef ADV
#undef ISD
}

static void
store_int(va_list *ap, int len, unsigned long long u)
{
	switch (len)
	{
	case L_HH:
		*va_arg(*ap, unsigned char *) = (unsigned char) u;
		break;
	case L_H:
		*va_arg(*ap, unsigned short *) = (unsigned short) u;
		break;
	case L_L:
		*va_arg(*ap, unsigned long *) = (unsigned long) u;
		break;
	case L_LL:
		*va_arg(*ap, unsigned long long *) = u;
		break;
	case L_J:
		*va_arg(*ap, uintmax_t *) = (uintmax_t) u;
		break;
	case L_Z:
		*va_arg(*ap, size_t *) = (size_t) u;
		break;
	case L_T:
		*va_arg(*ap, ptrdiff_t *) = (ptrdiff_t) u;
		break;
	default:
		*va_arg(*ap, unsigned int *) = (unsigned int) u;
		break;
	}
}

static int
scan(struct sc *c, const char *fmt, va_list *app)
{
	int             assigned = 0, done_any = 0, ch;

	for (; *fmt; fmt++) {
		int             suppress = 0, width = 0, len = L_NONE;
		unsigned char   f0 = (unsigned char) *fmt;

		if (isspace(f0)) {
			skipws(c);
			continue;
		}

		if (f0 != '%') { /* literal must match exactly */
			ch = sc_get(c);
			if (ch < 0)
				goto input_fail;
			if (ch != f0) {
				sc_unget(c);
				goto match_fail;
			}
			continue;
		}

		fmt++;
		if (*fmt == '%') {
			skipws(c);
			ch = sc_get(c);
			if (ch < 0)
				goto input_fail;
			if (ch != '%') {
				sc_unget(c);
				goto match_fail;
			}
			continue;
		}

		if (*fmt == '*') {
			suppress = 1;
			fmt++;
		}
		while (*fmt >= '0' && *fmt <= '9') {
			if (width < INT_MAX / 10 - 1)
				width = width * 10 + (*fmt - '0');
			fmt++;
		}
		switch (*fmt)
		{
		case 'h':
			if (fmt[1] == 'h') {
				len = L_HH;
				fmt++;
			} else
				len = L_H;
			fmt++;
			break;
		case 'l':
			if (fmt[1] == 'l') {
				len = L_LL;
				fmt++;
			} else
				len = L_L;
			fmt++;
			break;
		case 'j':
			len = L_J;
			fmt++;
			break;
		case 'z':
			len = L_Z;
			fmt++;
			break;
		case 't':
			len = L_T;
			fmt++;
			break;
		case 'L':
			len = L_BIGL;
			fmt++;
			break;
		}

		switch (*fmt)
		{
		case 'n':
			if (!suppress)
				store_int(app, len, (unsigned long long) c->nread);
			continue; /* no input, no count */

		case 'c':{
			char           *p = suppress ? NULL : va_arg(*app, char *);
			int             k, count = width > 0 ? width : 1;
			for (k = 0; k < count; k++) {
				ch = sc_get(c);
				if (ch < 0) {
					if (k == 0)
						goto input_fail;
					goto match_fail;
				}
				if (p)
					*p++ = (char) ch;
			}
			break;
		}

		case 's':{
			char           *p = suppress ? NULL : va_arg(*app, char *);
			int             left = width > 0 ? width : INT_MAX;
			skipws(c);
			ch = sc_get(c);
			if (ch < 0)
				goto input_fail;
			while (ch >= 0 && !isspace(ch)) {
				if (p)
					*p++ = (char) ch;
				if (--left == 0) {
					ch = -1;
					break;
				}
				ch = sc_get(c);
			}
			if (ch >= 0)
				sc_unget(c);
			if (p)
				*p = 0;
			break;
		}

		case '[':{
			unsigned char   set[256];
			const char     *q = fmt + 1;
			int             negate = 0, i, left = width > 0 ? width : INT_MAX;
			char           *p;

			memset(set, 0, sizeof set);
			if (*q == '^') {
				negate = 1;
				q++;
			}
			if (*q == ']') {
				set[']'] = 1;
				q++;
			}
			while (*q && *q != ']') {
				if (q[1] == '-' && q[2] && q[2] != ']') {
					for (i = (unsigned char) q[0]; i <= (unsigned char) q[2]; i++)
						set[i] = 1;
					q += 3;
				} else {
					set[(unsigned char) *q++] = 1;
				}
			}
			if (!*q)
				goto match_fail; /* unterminated set */
			fmt = q; /* now at the closing ']' */
			if (negate)
				for (i = 0; i < 256; i++)
					set[i] = !set[i];

			p = suppress ? NULL : va_arg(*app, char *);
			ch = sc_get(c);
			if (ch < 0)
				goto input_fail;
			if (!set[ch]) {
				sc_unget(c);
				goto match_fail;
			}
			while (ch >= 0 && set[ch]) {
				if (p)
					*p++ = (char) ch;
				if (--left == 0) {
					ch = -1;
					break;
				}
				ch = sc_get(c);
			}
			if (ch >= 0)
				sc_unget(c);
			if (p)
				*p = 0;
			break;
		}

		case 'd':
		case 'i':
		case 'u':
		case 'o':
		case 'x':
		case 'X':
		case 'p':{
			int             conv = *fmt, neg, ovf, r;
			int             is_signed = (conv == 'd' || conv == 'i');
			int             base = conv == 'i' ? 0 : conv == 'o' ? 8 : (conv == 'x' || conv == 'X' || conv == 'p') ? 16 : 10;
			unsigned long long v, u;

			skipws(c);
			r = scan_int(c, base, width, &neg, &v, &ovf);
			if (r < 0)
				goto input_fail;
			if (r == 0)
				goto match_fail;

			if (is_signed) {
				if (neg)
					u = (ovf || v > (unsigned long long) LLONG_MAX + 1)
						? (unsigned long long) LLONG_MIN : 0ULL - v;
				else
					u = (ovf || v > (unsigned long long) LLONG_MAX)
						? (unsigned long long) LLONG_MAX : v;
			} else {
				u = ovf ? ULLONG_MAX : (neg ? 0ULL - v : v);
			}

			if (!suppress) {
				if (conv == 'p')
					*va_arg(*app, void **) = (void *) (uintptr_t) u;
				else
					store_int(app, len, u);
			}
			break;
		}

		case 'f':
		case 'e':
		case 'g':
		case 'E':
		case 'G':{
			char            buf[512];
			int             r;
			skipws(c);
			r = scan_float(c, width, buf, sizeof buf);
			if (r < 0)
				goto input_fail;
			if (r == 0)
				goto match_fail;
			if (!suppress) {
				if (len == L_L)
					*va_arg(*app, double *) = strtod(buf, NULL);
				else
				if (len == L_BIGL)
					*va_arg(*app, long double *) = strtold(buf, NULL);
				else
					*va_arg(*app, float *) = strtof(buf, NULL);
			}
			break;
		}

		default:
			goto match_fail; /* unknown conversion */
		}

		done_any = 1;
		if (!suppress)
			assigned++;
	}
	return assigned;

  match_fail:
	return assigned;
  input_fail:
	return (assigned || done_any) ? assigned : SUBSCANF_EOF;
}

int
vsubscanf(substdio *s, const char *fmt, va_list ap)
{
	struct sc       c;
	va_list         ap2;
	int             ret;

	c.s = s;
	c.nread = 0;
	va_copy(ap2, ap);
	ret = scan(&c, fmt, &ap2);
	va_end(ap2);
	return ret;
}

int
subscanf(substdio *s, const char *fmt, ...)
{
	va_list         ap;
	int             ret;

	va_start(ap, fmt);
	ret = vsubscanf(s, fmt, ap);
	va_end(ap);
	return ret;
}

void
getversion_subscanf_c()
{
	const char     *x = "$Id: subscanf.c,v 1.1 2026-12-10 20:51:46+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}

/*-
 * $Log: subscanf.c,v $
 * Revision 1.1  2026-12-10 20:51:46+05:30  Cprogrammer
 * Initial revision
 *
 */
