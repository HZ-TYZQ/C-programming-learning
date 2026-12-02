/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        support.h
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Supplied Format Helpers
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **              YOUR NAME HERE
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#ifndef COURIER_SUPPORT_H
#define COURIER_SUPPORT_H
#include <stdio.h>
#include "courier.h"
#define RECORD_LINE_CAPACITY 128

/* Supplied helpers. A record line has at most 100 characters including
 * its optional newline. No blank lines/comments. Accept LF and CRLF. */
Result parse_record(const char *line, Record *out);

Result write_record(FILE *stream, const Record *record);

const char *result_name(Result result);
#endif
