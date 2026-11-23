/*
 * $Id: substdo.c,v 1.16 2026-11-23 19:12:24+05:30 Cprogrammer Exp mbhangui $
 */
#include <sys/types.h>
#include "substdio.h"
#include "str.h"
#include "byte.h"
#include "error.h"

static int
allwrite(register ssize_t (*op)(int, char *, size_t),
		register int fd, register const char *buf, register size_t len)
{
	register ssize_t w;

	while (len) {
		/*- op is a write(2) style function; it does not modify buf */
		if ((w = op(fd, buf, len)) == -1) {
			if (errno == error_intr)
				continue;
			return -1;	/*- note that some data may have been written */
		}
		if (w == 0) {
			errno = error_io;
			return -1;
		}
		buf += w;
		len -= (size_t) w;
	}
	return 0;
}

void
substdio_discard(register substdio *s)
{
	s->p = 0;
	return;
}

int
substdio_flush(register substdio *s)
{
	register size_t p;

	if (!(p = s->p))
		return 0;
	s->p = 0;
	return allwrite(s->op, s->fd, s->x, p);
}

int
substdio_bput(register substdio *s, register const char *buf, register size_t len)
{
	register size_t n;

	while (len > (n = s->n - s->p)) {
		byte_copy(s->x + s->p, n, buf);
		s->p += n;
		buf += n;
		len -= n;
		if (substdio_flush(s) == -1)
			return -1;
	}
	/*
	 * now len <= s->n - s->p
	 */
	byte_copy(s->x + s->p, len, buf);
	s->p += len;
	return 0;
}

int
substdio_putalign(register substdio *s, register const char *buf, register size_t len)
{
	return (int) substdio_bput(s, buf, len);
}

int
substdio_put(register substdio *s, register const char *buf, register size_t len)
{
	register size_t n = s->n; /* how many bytes to write in next chunk */

	/* check if the input would fit in the buffer without flushing */
	if (len > n - s->p) {
		if (substdio_flush(s) == -1)
			return -1;
		/*- now s->p == 0 */
		if (n < SUBSTDIO_OUTSIZE)
			n = SUBSTDIO_OUTSIZE;
		/*-
		 * as long as the remainder would not fit into s->x
		 * write it directly from buf to s->fd.
		 */
		while (len > s->n) {
			if (n > len)
				n = len;
			if (allwrite(s->op, s->fd, buf, n) == -1)
				return -1;
			buf += n;
			len -= n;
		}
	}
	/*- now len <= s->n - s->p */
	byte_copy(s->x + s->p, len, buf);
	s->p += len;
	return 0;
}

int
substdio_putflush(register substdio *s, register const char *buf, register size_t len)
{
	if (substdio_flush(s) == -1)
		return -1;
	return allwrite(s->op, s->fd, buf, len);
}

int
substdio_bputs(register substdio *s, register const char *buf)
{
	return substdio_bput(s, buf, str_len(buf));
}

int
substdio_puts(register substdio *s, register const char *buf)
{
	return substdio_put(s, buf, str_len(buf));
}

int
substdio_putsflush(register substdio *s, register const char *buf)
{
	return substdio_putflush(s, buf, str_len(buf));
}

void
getversion_substdo_c(void)
{
	const char     *x = "$Id: substdo.c,v 1.16 2026-11-23 19:12:24+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}

/*
 * $Log: substdo.c,v $
 * Revision 1.16  2026-11-23 19:12:24+05:30  Cprogrammer
 * standardized function return types and variable data types to match with read(2), write(2)
 *
 * Revision 1.15  2026-11-13 21:22:32+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.14  2025-01-21 22:21:45+05:30  Cprogrammer
 * fixes for gcc14
 *
 * Revision 1.13  2024-05-12 00:10:20+05:30  mbhangui
 * fix function prototypes
 *
 * Revision 1.12  2024-05-09 23:46:19+05:30  mbhangui
 * fix discarded-qualifier compiler warnings
 *
 * Revision 1.11  2022-01-30 19:36:45+05:30  Cprogrammer
 * fixed compiler warning
 *
 * Revision 1.10  2020-12-04 12:28:19+05:30  Cprogrammer
 * changed unsigned int to size_t
 *
 * Revision 1.9  2020-11-22 23:54:07+05:30  Cprogrammer
 * use const keyword
 *
 * Revision 1.8  2020-10-06 14:49:07+05:30  Cprogrammer
 * fixed compilation warning
 *
 * Revision 1.7  2020-05-12 11:34:33+05:30  Cprogrammer
 * length argument for allwrite(), substdio_put(), substdio_bput(), substdio_putflsh() changed to unsigned to fix integer signedness error (CVE-2005-1515)
 *
 * Revision 1.6  2018-05-24 16:23:19+05:30  Cprogrammer
 * added subsdio_discard() function to discard unflushed data
 *
 * Revision 1.5  2014-01-29 14:04:26+05:30  Cprogrammer
 * fixed compilation warnings
 *
 * Revision 1.4  2008-09-16 08:27:09+05:30  Cprogrammer
 * added substdio_putalign
 *
 * Revision 1.3  2004-10-22 20:31:12+05:30  Cprogrammer
 * added RCS id
 *
 * Revision 1.2  2004-07-17 21:24:41+05:30  Cprogrammer
 * added RCS log
 *
 * standardized function return types and variable data types to match
 * with read(2) and write(2) with help from Claude (Claude Sonnet 5.5, Anthropic) with
 * direction, review and test by Manvendra Bhangui
 *
 */
