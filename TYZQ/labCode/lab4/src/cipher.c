/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        cipher.c
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Exercise A Byte Cipher
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **              YOUR NAME HERE
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#include "cipher.h"
#include <stddef.h>

/**************************************************************
 * Function: rotate_left
 * Rotates one byte left within eight bits without printing anything.
 *
 * input:
 *     value: The byte to rotate; the caller's value is unchanged.
 *     shift: The rotation count, from 0 to 7; zero leaves the byte unchanged.
 *
 * returns: The rotated unsigned byte.
 **************************************************************/
unsigned char rotate_left(unsigned char value, unsigned int shift)
{
  if (shift == 0)
  {
    return value;
  }

  unsigned int temp = value >> (8 - shift);

  value <<= shift;

  value |= temp;

  return value;
}

/**************************************************************
 * Function: rotate_right
 * Rotates one byte right within eight bits without printing anything.
 *
 * input:
 *     value: The byte to rotate; the caller's value is unchanged.
 *     shift: The rotation count, from 0 to 7; zero leaves the byte unchanged.
 *
 * returns: The rotated unsigned byte.
 **************************************************************/
unsigned char rotate_right(unsigned char value, unsigned int shift)
{

  if (shift == 0)
  {
    return value;
  }

  unsigned int temp = value << (8 - shift);

  value >>= shift;

  value |= temp;

  return value;
}

/**************************************************************
 * Function: encrypt_bytes
 * Encrypts exactly length bytes, continuing the key from the global offset.
 * length can exceed PAYLOAD_SIZE. Process one byte at a time directly from
 * src to dst; an 8-byte scratch buffer can overflow on a longer input.
 * Zero bytes are data; no terminator is added. Zero length writes nothing.
 * Source and destination regions must be identical or disjoint. All
 * pointers are valid; the function prints nothing.
 *
 * input:
 *     src: The readable plaintext region, containing at least length bytes.
 *     dst: The writable region receiving length ciphertext bytes.
 *     length: The number of bytes to process, not a string length to discover.
 *     key: The readable key bytes; the key must be nonempty.
 *     key_length: The number of key bytes, greater than zero.
 *     offset: The global message position of src[0]; offset + length must not
 *              exceed MAX_MESSAGE_BYTES.
 *
 * returns: void
 **************************************************************/
void encrypt_bytes(
  const unsigned char *src,
  unsigned char *dst,
  size_t length,
  const unsigned char *key,
  size_t key_length,
  size_t offset)
{

  for (size_t i = 0; i < length; i++)
  {
    size_t global_position = offset + i;

    unsigned char value = src[i];

    unsigned char k = key[global_position % key_length];

    unsigned char mixed = value ^ k;

    unsigned int shift = k % 8;

    dst[i] = rotate_left(mixed, shift);
  }
}

/**************************************************************
 * Function: decrypt_bytes
 * Decrypts exactly length bytes, continuing the key from the global offset.
 * length can exceed PAYLOAD_SIZE. Process one byte at a time directly from
 * src to dst; an 8-byte scratch buffer can overflow on a longer input.
 * Zero bytes are data; no terminator is added. Zero length writes nothing.
 * Source and destination regions must be identical or disjoint. All
 * pointers are valid; the function prints nothing.
 *
 * input:
 *     src: The readable ciphertext region, containing at least length bytes.
 *     dst: The writable region receiving length plaintext bytes.
 *     length: The number of bytes to process, not a string length to discover.
 *     key: The readable key bytes; the key must be nonempty.
 *     key_length: The number of key bytes, greater than zero.
 *     offset: The global message position of src[0]; offset + length must not
 *              exceed MAX_MESSAGE_BYTES.
 *
 * returns: void
 **************************************************************/
void decrypt_bytes(
  const unsigned char *src,
  unsigned char *dst,
  size_t length,
  const unsigned char *key,
  size_t key_length,
  size_t offset)
{
  for (size_t i = 0; i < length; i++)
  {

    size_t global_position = offset + i;

    unsigned char encrypted = src[i];

    unsigned char k = key[global_position % key_length];

    unsigned int shift = k % 8;

    unsigned char mixed = rotate_right(encrypted, shift);

    unsigned char value = mixed ^ k;

    dst[i] = value;
  }
}
