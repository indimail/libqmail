/*
 * $Id: substdi.c,v 1.9 2026-11-23 19:11:49+05:30 Cprogrammer Exp mbhangui $
 */
#include "substdio.h"
#include "byte.h"
#include "error.h"

static ssize_t
oneread(register ssize_t (*op) (int, char *, size_t), register int fd,
		register char *buf, register size_t len)
{
	register ssize_t r;

	for (;;) {
		r = op(fd, buf, len);
		if (r == -1)
			if (errno == error_intr)
				continue;
		return r;
	}
}

static ssize_t
getthis(register substdio *s, register char *buf, register size_t len)
{
	register size_t r;

	r = s->p;
	if (r > len) {
		r = len;
		s->p -= len;
	} else
		s->p = 0;
	byte_copy(buf, r, s->x + s->n);
	s->n += r;
	return (ssize_t) r;
}

ssize_t
substdio_feed(register substdio *s)
{
	register ssize_t r;
	register size_t q;

	if (s->p)
		return (ssize_t) s->p;
	q = s->n;
	r = oneread(s->op, s->fd, s->x, q);
	if (r <= 0)
		return r;
	s->p = (size_t) r;
	q -= (size_t) r;
	s->n = q;
	if (q > 0)	/*- damn, gotta shift */
		byte_copyr(s->x + q, (size_t) r, s->x);
	return r;
}

ssize_t
substdio_bget(register substdio *s, register char *buf, register size_t len)
{
	register ssize_t r;

	if (s->p > 0)
		return getthis(s, buf, len);
	if (s->n <= len)
		return oneread(s->op, s->fd, buf, s->n);
	r = substdio_feed(s);
	if (r <= 0)
		return r;
	return getthis(s, buf, len);
}

ssize_t
substdio_get(register substdio *s, register char *buf, register size_t len)
{
	register ssize_t r;

	if (s->p > 0)
		return getthis(s, buf, len);
	if (s->n <= len)
		return oneread(s->op, s->fd, buf, len);
	r = substdio_feed(s);
	if (r <= 0)
		return r;
	return getthis(s, buf, len);
}

char           *
substdio_peek(register substdio *s)
{
	return s->x + s->n;
}

void
substdio_seek(register substdio *s, register ssize_t len)
{
	s->n += (size_t) len;
	s->p -= (size_t) len;
}

void
getversion_substdi_c(void)
{
	const char     *x = "$Id: substdi.c,v 1.9 2026-11-23 19:11:49+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}

/*
 * $Log: substdi.c,v $
 * Revision 1.9  2026-11-23 19:11:49+05:30  Cprogrammer
 * standardized function return types and variable data types to match with read(2), write(2)
 *
 * Revision 1.8  2026-11-13 21:22:32+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.7  2024-05-12 00:10:20+05:30  mbhangui
 * fix function prototypes
 *
 * Revision 1.6  2024-05-09 23:46:19+05:30  mbhangui
 * fix discarded-qualifier compiler warnings
 *
 * Revision 1.5  2022-10-18 20:00:50+05:30  Cprogrammer
 * converted proto to ansic
 *
 * Revision 1.4  2014-01-29 14:04:20+05:30  Cprogrammer
 * fixed compilation warnings
 *
 * Revision 1.3  2004-10-22 20:31:08+05:30  Cprogrammer
 * added RCS id
 *
 * Revision 1.2  2004-07-17 21:24:37+05:30  Cprogrammer
 * added RCS log
 *
 * standardized function return types and variable data types to match
 * with read(2) and write(2) with help from Claude (Claude Sonnet 5.5, Anthropic) with
 * direction, review and test by Manvendra Bhangui
 */
