/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        test_cipher.c
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Exercise A Local Tests
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#include <stdio.h>
#include <string.h>
#include "cipher.h"
#define CHECK(test) do { if (!(test)) { \
    printf("FAIL line %d: %s\n", __LINE__, #test); return 1; } } while (0)

int main(void)
{
    for (unsigned int x = 0; x < 256u; ++x) {
        for (unsigned int s = 0; s < 8u; ++s) {
            unsigned int y = x;
            for (unsigned int j = 0; j < s; ++j)
                y = y >= 128u ? (y - 128u) * 2u + 1u : y * 2u;
            CHECK(rotate_left((unsigned char)x, s) == y);
            CHECK(rotate_right((unsigned char)y, s) == x);
        }
    }
    const unsigned char text[] = "Meet at the library.";
    const unsigned char key[] = "KEY";
    const unsigned char expected[] = {0x30, 0x04, 0x78, 0xF9, 0xAC, 0x70, 0xF9, 0xAC, 0x5A, 0x19, 0x04, 0xF2, 0x39, 0x85, 0x76, 0xC9, 0x84, 0x56, 0x91, 0x6D};
    unsigned char encrypted[sizeof text], recovered[sizeof text];
    memset(encrypted, 0xAA, sizeof encrypted);
    encrypt_bytes(text, encrypted, sizeof text - 1u, key, 3u, 0u);
    CHECK(memcmp(encrypted, expected, sizeof expected) == 0);
    CHECK(encrypted[sizeof text - 1u] == 0xAA);
    decrypt_bytes(encrypted, recovered, sizeof text - 1u, key, 3u, 0u);
    CHECK(memcmp(recovered, text, sizeof text - 1u) == 0);
    unsigned char split[sizeof text];
    encrypt_bytes(text, split, 8u, key, 3u, 0u);
    encrypt_bytes(text + 8u, split + 8u, sizeof text - 9u, key, 3u, 8u);
    CHECK(memcmp(split, encrypted, sizeof text - 1u) == 0);
    encrypt_bytes(text, split, 0u, key, 3u, 0u);
    CHECK(memcmp(split, encrypted, sizeof text - 1u) == 0);
    unsigned char binary[256], original[256], binary_key[] = {0, 0x80, 0xFF, 8};
    for (unsigned int i = 0; i < 256u; ++i) original[i] = binary[i] = (unsigned char)i;
    encrypt_bytes(binary, binary, 256u, binary_key, 4u, 17u);
    decrypt_bytes(binary, binary, 256u, binary_key, 4u, 17u);
    CHECK(memcmp(binary, original, sizeof binary) == 0);
    /* Zero bytes are data in both directions: the plaintext pattern and the
     * expected ciphertext both contain 0x00 at interior positions, so an
     * implementation that stops at a zero byte fails both checks. The
     * decryption check compares against fixed expected bytes, independently
     * of the encrypt_bytes call above. */
    const unsigned char zero_plain[64] = {
        0x80, 0xA2, 0xA3, 0x00, 0x80, 0xA6, 0xA7, 0x00,
        0x80, 0xAA, 0xAB, 0x00, 0x80, 0xAE, 0xAF, 0x00,
        0x80, 0xB2, 0xB3, 0x00, 0x80, 0xB6, 0xB7, 0x00,
        0x80, 0xBA, 0xBB, 0x00, 0x80, 0xBE, 0xBF, 0x00,
        0x80, 0xC2, 0xC3, 0x00, 0x80, 0xC6, 0xC7, 0x00,
        0x80, 0xCA, 0xCB, 0x00, 0x80, 0xCE, 0xCF, 0x00,
        0x80, 0xD2, 0xD3, 0x00, 0x80, 0xD6, 0xD7, 0x00,
        0x80, 0xDA, 0xDB, 0x00, 0x80, 0xDE, 0xDF, 0x00
    };
    const unsigned char zero_cipher[64] = {
        0x00, 0xAE, 0xAB, 0x00, 0x00, 0xAC, 0xAF, 0x00,
        0x00, 0xAA, 0xA3, 0x00, 0x00, 0xA8, 0xA7, 0x00,
        0x00, 0xA6, 0xBB, 0x00, 0x00, 0xA4, 0xBF, 0x00,
        0x00, 0xA2, 0xB3, 0x00, 0x00, 0xA0, 0xB7, 0x00,
        0x00, 0x9E, 0xCB, 0x00, 0x00, 0x9C, 0xCF, 0x00,
        0x00, 0x9A, 0xC3, 0x00, 0x00, 0x98, 0xC7, 0x00,
        0x00, 0x96, 0xDB, 0x00, 0x00, 0x94, 0xDF, 0x00,
        0x00, 0x92, 0xD3, 0x00, 0x00, 0x90, 0xD7, 0x00
    };
    unsigned char zero_work[64];
    encrypt_bytes(zero_plain, zero_work, sizeof zero_plain, binary_key, 4u, 17u);
    CHECK(memcmp(zero_work, zero_cipher, sizeof zero_cipher) == 0);
    decrypt_bytes(zero_cipher, zero_work, sizeof zero_cipher, binary_key, 4u, 17u);
    CHECK(memcmp(zero_work, zero_plain, sizeof zero_plain) == 0);
    puts("PASS Lab 4 Exercise A");
    return 0;
}
