/*
 * $Log: byte_zero.c,v $
 * Revision 1.6  2026-11-13 21:21:16+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.5  2024-05-09 23:46:19+05:30  mbhangui
 * fix discarded-qualifier compiler warnings
 *
 * Revision 1.4  2022-10-18 20:00:50+05:30  Cprogrammer
 * converted proto to ansic
 *
 * Revision 1.3  2004-10-22 20:23:04+05:30  Cprogrammer
 * added RCS id
 *
 * Revision 1.2  2004-07-17 21:16:53+05:30  Cprogrammer
 * added RCS log
 *
 */
#include "byte.h"

void
byte_zero(char *s, register unsigned int n)
{
	for (;;) {
		if (!n)
			break;
		*s++ = 0;
		--n;
		if (!n)
			break;
		*s++ = 0;
		--n;
		if (!n)
			break;
		*s++ = 0;
		--n;
		if (!n)
			break;
		*s++ = 0;
		--n;
	}
}

void
getversion_byte_zero_c()
{
	const char     *x = "$Id: byte_zero.c,v 1.6 2026-11-13 21:21:16+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}
