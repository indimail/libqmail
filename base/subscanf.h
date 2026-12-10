/*
 * $Id: subscanf.h,v 1.1 2026-12-10 20:51:48+05:30 Cprogrammer Exp mbhangui $
 */
#ifndef SUBSCANF_H
#define SUBSCANF_H
#ifdef HAVE_CONFIG_H
#include "config.h"
#else
#include "qmailconfig.h"
#endif
#ifdef HAVE_STDARG_H
#include <stdarg.h>
#endif
#include <substdio.h>

#ifdef HAVE_STDARG_H
int             subscanf(substdio *s, const char *fmt, ...);
int             vsubscanf(substdio *s, const char *fmt, va_list ap);
#else
int             subscanf();
int             vsubscanf();
#endif

#endif
