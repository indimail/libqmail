/*
 * $Id: substdio_copy.c,v 1.7 2026-11-23 19:12:10+05:30 Cprogrammer Exp mbhangui $
 */
#include <sys/types.h>
#include "substdio.h"

ssize_t
substdio_copy(register substdio *ssout, register substdio *ssin)
{
	register char  *x;

	for (;;) {
		ssize_t         n;
		if ((n = substdio_feed(ssin)) == -1)
			return -2;
		else
		if (!n)
			return 0;
		x = substdio_PEEK(ssin);
		if (substdio_put(ssout, x, (size_t) n) == -1)
			return -3;
		substdio_SEEK(ssin, n);
	}
}

void
getversion_substdio_copy_c(void)
{
	const char     *x = "$Id: substdio_copy.c,v 1.7 2026-11-23 19:12:10+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}

/*
 * $Log: substdio_copy.c,v $
 * Revision 1.7  2026-11-23 19:12:10+05:30  Cprogrammer
 * standardized function return types and variable data types to match with read(2), write(2)
 *
 * Revision 1.6  2026-11-13 21:22:32+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.5  2024-05-09 23:46:19+05:30  mbhangui
 * fix discarded-qualifier compiler warnings
 *
 * Revision 1.4  2020-12-04 12:27:46+05:30  Cprogrammer
 * use ansi c function declaration
 *
 * Revision 1.3  2004-10-22 20:31:10+05:30  Cprogrammer
 * added RCS id
 *
 * Revision 1.2  2004-07-17 21:24:38+05:30  Cprogrammer
 * added RCS log
 *
 * standardized function return types and variable data types to match
 * with read(2) and write(2) with help from Claude (Claude Sonnet 5.5, Anthropic) with
 * direction, review and test by Manvendra Bhangui
 *
 */
