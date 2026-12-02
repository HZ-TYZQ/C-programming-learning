/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        send.c
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Supplied Sender Driver
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **              YOUR NAME HERE
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#include <stdio.h>
#include <string.h>
#include "support.h"

/* Supplied driver: argv[1]=output path, argv[2]=nonempty ASCII key,
 * argv[3]=ASCII message (quote it to preserve spaces). No keyboard prompts. */
int main(int argc, char **argv)
{
    if (argc != 4) {
        puts("Usage: send output.txt key \"message\"");
        return 1;
    }
    Record records[LAB4_RECORD_CAPACITY];
    size_t count = 0;
    Result r = build_records((const unsigned char *)argv[3], strlen(argv[3]),
                            (const unsigned char *)argv[2], strlen(argv[2]),
                            records, LAB4_RECORD_CAPACITY, &count);
    if (r != RESULT_OK) { printf("ERROR %s\n", result_name(r)); return 1; }
    FILE *fp = fopen(argv[1], "w");
    if (fp == NULL) { puts("ERROR IO"); return 1; }
    for (size_t i = 0; i < count && r == RESULT_OK; ++i) r = write_record(fp, &records[i]);
    if (fclose(fp) != 0) r = RESULT_IO;
    if (r != RESULT_OK) { printf("ERROR %s\n", result_name(r)); return 1; }
    printf("WROTE %zu records\n", count);
    return 0;
}
