/*
 * $Log: cdbmake_pack.c,v $
 * Revision 1.6  2026-11-13 21:21:16+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.5  2024-05-09 23:46:19+05:30  mbhangui
 * fix discarded-qualifier compiler warnings
 *
 * Revision 1.4  2022-10-18 20:00:50+05:30  Cprogrammer
 * converted proto to ansic
 *
 * Revision 1.3  2004-10-22 20:23:23+05:30  Cprogrammer
 * added RCS id
 *
 * Revision 1.2  2004-07-17 21:17:25+05:30  Cprogrammer
 * added RCS log
 *
 */
#include "cdbmake.h"

void
cdbmake_pack(unsigned char *buf, uint32 num)
{
	*buf++ = num;
	num >>= 8;
	*buf++ = num;
	num >>= 8;
	*buf++ = num;
	num >>= 8;
	*buf = num;
}

void
getversion_cdbmake_pack_c()
{
	const char     *x = "$Id: cdbmake_pack.c,v 1.6 2026-11-13 21:21:16+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}
