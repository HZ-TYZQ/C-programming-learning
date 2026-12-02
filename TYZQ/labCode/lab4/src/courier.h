/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        courier.h
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Exercise B Student Header
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **              YOUR NAME HERE
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#ifndef COURIER_H
#define COURIER_H
#include "cipher.h"

/* Supplied types: keep their names and members unchanged. */
typedef enum
{
  RECORD_META = 0,
  RECORD_DATA = 1
} RecordType;

typedef struct
{
  unsigned int sequence;
  unsigned int length;
} PacketHeader;

typedef struct
{
  unsigned int total_bytes;
  unsigned int packet_count;
} MessageMeta;

typedef struct
{
  PacketHeader header;
  unsigned char payload[PAYLOAD_SIZE];
  unsigned char checksum;
} DataPacket;

typedef struct
{
  RecordType type;
  MessageMeta meta;
  DataPacket data;
} Record;
/* Completed records: META has all data fields/payload slots zero;
 * DATA has both meta fields zero and unused payload slots zero. */

unsigned char packet_checksum(const DataPacket *packet);

Result build_packet(
  const unsigned char *message,
  size_t message_length,
  const unsigned char *key,
  size_t key_length,
  unsigned int sequence,
  DataPacket *out);

Result build_records(
  const unsigned char *message,
  size_t message_length,
  const unsigned char *key,
  size_t key_length,
  Record *records,
  size_t capacity,
  size_t *record_count);

#endif
