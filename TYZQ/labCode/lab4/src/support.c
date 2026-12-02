/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        support.c
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Supplied Record Parser and Writer
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **              YOUR NAME HERE
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "support.h"

static int decimal(const char *s, unsigned int *out)
{
    unsigned int value = 0;
    if (*s == '\0') return 0;
    for (; *s; ++s) {
        if (*s < '0' || *s > '9') return 0;
        unsigned int digit = (unsigned int)(*s - '0');
        if (value > (MAX_MESSAGE_BYTES - digit) / 10u) return 0;
        value = value * 10u + digit;
    }
    *out = value;
    return 1;
}

static int hex_digit(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static int hex_byte(const char *s, unsigned char *out)
{
    int a = hex_digit(s[0]), b = hex_digit(s[1]);
    if (a < 0 || b < 0) return 0;
    *out = (unsigned char)(a * 16 + b);
    return 1;
}

Result parse_record(const char *line, Record *out)
{
    if (strlen(line) > 100u) return RESULT_FORMAT;
    char copy[RECORD_LINE_CAPACITY];
    strcpy(copy, line);
    char *tokens[6];
    size_t count = 0;
    for (char *p = strtok(copy, " \t\r\n"); p; p = strtok(NULL, " \t\r\n")) {
        if (count == 6u) return RESULT_FORMAT;
        tokens[count++] = p;
    }
    Record temp = {0};
    if (count == 3u && strcmp(tokens[0], "META") == 0) {
        temp.type = RECORD_META;
        if (!decimal(tokens[1], &temp.meta.total_bytes) ||
            !decimal(tokens[2], &temp.meta.packet_count)) return RESULT_FORMAT;
    } else if (count == 5u && strcmp(tokens[0], "DATA") == 0) {
        temp.type = RECORD_DATA;
        DataPacket *p = &temp.data;
        if (!decimal(tokens[1], &p->header.sequence) ||
            !decimal(tokens[2], &p->header.length) ||
            p->header.length == 0u || p->header.length > PAYLOAD_SIZE ||
            strlen(tokens[3]) != 2u * p->header.length ||
            strlen(tokens[4]) != 2u) return RESULT_FORMAT;
        for (unsigned int i = 0; i < p->header.length; ++i)
            if (!hex_byte(tokens[3] + 2u * i, &p->payload[i])) return RESULT_FORMAT;
        if (!hex_byte(tokens[4], &p->checksum)) return RESULT_FORMAT;
    } else return RESULT_FORMAT;
    *out = temp;
    return RESULT_OK;
}

Result write_record(FILE *stream, const Record *record)
{
    switch (record->type) {
    case RECORD_META:
        if (fprintf(stream, "META %u %u\n", record->meta.total_bytes,
                    record->meta.packet_count) < 0) return RESULT_IO;
        break;
    case RECORD_DATA: {
        const DataPacket *p = &record->data;
        if (fprintf(stream, "DATA %u %u ", p->header.sequence, p->header.length) < 0)
            return RESULT_IO;
        for (unsigned int i = 0; i < p->header.length; ++i)
            if (fprintf(stream, "%02X", (unsigned int)p->payload[i]) < 0) return RESULT_IO;
        if (fprintf(stream, " %02X\n", (unsigned int)p->checksum) < 0) return RESULT_IO;
        break;
    }
    default: return RESULT_INVALID;
    }
    return RESULT_OK;
}

const char *result_name(Result result)
{
    switch (result) {
    case RESULT_OK: return "OK";
    case RESULT_INVALID: return "INVALID";
    case RESULT_CAPACITY: return "CAPACITY";
    case RESULT_IO: return "IO";
    case RESULT_FORMAT: return "FORMAT";
    case RESULT_MEMORY: return "MEMORY";
    case RESULT_MISSING: return "MISSING";
    case RESULT_CONFLICT: return "CONFLICT";
    default: return "UNKNOWN";
    }
}
