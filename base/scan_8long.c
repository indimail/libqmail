/*
 * $Log: scan_8long.c,v $
 * Revision 1.4  2026-11-13 21:22:32+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.3  2024-05-09 23:46:19+05:30  mbhangui
 * fix discarded-qualifier compiler warnings
 *
 * Revision 1.2  2020-11-22 23:51:58+05:30  Cprogrammer
 * use const keyword
 *
 * Revision 1.1  2020-09-30 09:11:42+05:30  Cprogrammer
 * Initial revision
 *
 */
#include "scan.h"

unsigned int
scan_8long(register const char *s, register unsigned long *u)
{
	register unsigned int pos;
	register unsigned long result;
	register unsigned long c;

	pos = 0;
	result = 0;

	while ((c = (unsigned long) (unsigned char) (s[pos] - '0')) < 8) {
		result = result * 8 + c;
		++pos;
	}
	*u = result;
	return pos;
}

void
getversion_scan_8long_c()
{
	const char     *x = "$Id: scan_8long.c,v 1.4 2026-11-13 21:22:32+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}
