/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        cipher.h
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Cipher Interface
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **              YOUR NAME HERE
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#ifndef CIPHER_H
#define CIPHER_H
#include <stddef.h>
#include <limits.h>
_Static_assert(CHAR_BIT == 8, "Secret Courier requires 8-bit bytes");
/* Maximum payload bytes per DATA record. */
#define PAYLOAD_SIZE 8u
/* The protocol limits META's total byte count to the unsigned 16-bit range
 * 0..2^16-1, represented as decimal text in the file. */
#define MAX_MESSAGE_BYTES 65535u
/* Supplied sender: 1 META + 32 DATA slots, holding up to 32 * 8 = 256
 * message bytes. build_records uses the caller's record capacity. */
#define LAB4_RECORD_CAPACITY 33u

typedef enum {
    RESULT_OK = 0, RESULT_INVALID, RESULT_CAPACITY, RESULT_IO,
    RESULT_FORMAT, RESULT_MEMORY, RESULT_MISSING, RESULT_CONFLICT
} Result;

/* Both shifts require 0 <= shift <= 7. */
unsigned char rotate_left(unsigned char value, unsigned int shift);

unsigned char rotate_right(unsigned char value, unsigned int shift);

/* Pointers are valid; key_length > 0; offset + length <= MAX_MESSAGE_BYTES.
 * The caller provides length readable bytes at src and length writable bytes
 * at dst. Either function can process more than PAYLOAD_SIZE bytes per call.
 * src/dst are disjoint or identical. No text terminator is processed.
 * length == 0 writes nothing. All four functions print nothing. */
void encrypt_bytes(const unsigned char *src, unsigned char *dst, size_t length,
                   const unsigned char *key, size_t key_length, size_t offset);

void decrypt_bytes(const unsigned char *src, unsigned char *dst, size_t length,
                   const unsigned char *key, size_t key_length, size_t offset);
#endif
