/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        packet.c
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Exercise B Message Packing
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **              YOUR NAME HERE
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#include "cipher.h"
#include "courier.h"
#include <stddef.h>

/* B2: Use the B1 interface table to fill all three parameter lists.
 * Each function definition must match its declaration in courier.h. */

/**************************************************************
 * Function: packet_checksum
 * Calculates the checksum from the sequence bytes, length, and valid
 * payload. Ignores unused payload slots and the stored checksum. Prints
 * nothing.
 *
 * input:
 *     packet: A readable packet with sequence 0--65535 and length
 *              1--PAYLOAD_SIZE; the packet is not modified.
 *
 * returns: The checksum as an unsigned byte, modulo 256.
 **************************************************************/
unsigned char packet_checksum(const DataPacket *packet)
{
  unsigned int sequence = packet->header.sequence;
  unsigned int length = packet->header.length;

  unsigned int low = sequence & 0xFFu;
  unsigned int high = sequence >> 8;

  unsigned int sum = low + high + length;

  for (unsigned int i = 0; i < length; i++)
  {
    sum += packet->payload[i];
  }

  return (unsigned char)(sum & 0xFFu);
}

/**************************************************************
 * Function: build_packet
 * Builds one encrypted DATA packet with its header, zero-filled unused
 * payload, and checksum. All pointer arguments are valid. Failure leaves
 * *out unchanged; the function prints nothing.
 *
 * input:
 *     message: The readable original message, containing message_length bytes.
 *     message_length: The message byte count; counts above MAX_MESSAGE_BYTES
 *              are invalid.
 *     key: The readable key bytes.
 *     key_length: The number of key bytes; zero is invalid.
 *     sequence: The zero-based packet number; it must identify an existing
 *              packet.
 *     out: The writable destination packet, filled only on success.
 *
 * returns: RESULT_OK on success; RESULT_INVALID for an oversized message,
 *          empty key, or nonexistent sequence, including every sequence for
 *          an empty message.
 **************************************************************/
Result build_packet(
  const unsigned char *message,
  size_t message_length,
  const unsigned char *key,
  size_t key_length,
  unsigned int sequence,
  DataPacket *out)
{

  if (message_length > MAX_MESSAGE_BYTES || key_length == 0)
  {
    return RESULT_INVALID;
  }

  size_t packet_count = message_length / PAYLOAD_SIZE + (message_length % PAYLOAD_SIZE != 0);

  if (sequence >= packet_count)
  {
    return RESULT_INVALID;
  }

  size_t offset = sequence * PAYLOAD_SIZE;
  size_t remaining = message_length - offset;
  size_t length = remaining > PAYLOAD_SIZE ? PAYLOAD_SIZE : remaining;

  DataPacket packet = {0};
  packet.header.sequence = sequence;
  packet.header.length = length;

  const unsigned char *src = message + offset;
  unsigned char *dst = packet.payload;

  encrypt_bytes(src, dst, length, key, key_length, offset);

  packet.checksum = packet_checksum(&packet);

  *out = packet;

  return RESULT_OK;
}

/**************************************************************
 * Function: build_records
 * Builds one META record followed by the encrypted DATA records in sequence
 * order. An empty message produces only META. All pointers are valid.
 * In each produced record, all unused members have value zero: every
 * data field/payload slot for META, and both meta fields for DATA.
 * Failure leaves the record array unchanged; no terminal or file I/O is
 * performed.
 *
 * input:
 *     message: The readable original message, containing message_length bytes.
 *     message_length: The total byte count, at most MAX_MESSAGE_BYTES.
 *     key: The readable key bytes.
 *     key_length: The number of key bytes; zero is invalid.
 *     records: The writable array receiving the records on success.
 *     capacity: The number of available Record slots, including the META slot.
 *     record_count: The writable output count; reset to zero on entry and set
 *              to the actual record count on success.
 *
 * returns: RESULT_INVALID for an oversized message or empty key, checked
 *          before capacity; RESULT_CAPACITY for insufficient slots;
 *          RESULT_OK otherwise.
 **************************************************************/
Result build_records(
  const unsigned char *message,
  size_t message_length,
  const unsigned char *key,
  size_t key_length,
  Record *records,
  size_t capacity,
  size_t *record_count)
{
  *record_count = 0;

  if (message_length > MAX_MESSAGE_BYTES || key_length == 0)
  {
    return RESULT_INVALID;
  }

  size_t packet_count = message_length / PAYLOAD_SIZE + (message_length % PAYLOAD_SIZE != 0);
  size_t total_records = packet_count + 1;

  if (capacity < total_records)
  {
    return RESULT_CAPACITY;
  }

  Record meta_record = {0};
  meta_record.type = RECORD_META;
  meta_record.meta.total_bytes = message_length;
  meta_record.meta.packet_count = packet_count;

  *records = meta_record;

  for (size_t i = 0; i < packet_count; i++)
  {
    Record data_record = {0};
    data_record.type = RECORD_DATA;

    build_packet(message, message_length, key, key_length, (unsigned int)i, &data_record.data);

    records[i + 1] = data_record;
  }

  *record_count = total_records;
  return RESULT_OK;
}
