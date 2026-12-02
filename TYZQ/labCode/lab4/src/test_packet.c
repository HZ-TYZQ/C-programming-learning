/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        test_packet.c
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Exercise B Local Tests
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#include <stdio.h>
#include <string.h>
#include "courier.h"

/* The B1 syntax check verifies the full function types without linking. */
_Static_assert(_Generic(&packet_checksum,
                       unsigned char (*)(const DataPacket *): 1,
                       default: 0),
               "B1: packet_checksum declaration must match the interface table");
_Static_assert(_Generic(&build_packet,
                       Result (*)(const unsigned char *, size_t,
                                  const unsigned char *, size_t,
                                  unsigned int, DataPacket *): 1,
                       default: 0),
               "B1: build_packet declaration must match the interface table");
_Static_assert(_Generic(&build_records,
                       Result (*)(const unsigned char *, size_t,
                                  const unsigned char *, size_t,
                                  Record *, size_t, size_t *): 1,
                       default: 0),
               "B1: build_records declaration must match the interface table");

#define CHECK(test) do { if (!(test)) { \
    printf("FAIL line %d: %s\n", __LINE__, #test); return 1; } } while (0)

static const Record previous = {
    .type = RECORD_DATA, .meta = {91u, 92u},
    .data = {.header = {93u, 4u}, .payload = {1, 2, 3, 4, 5, 6, 7, 8},
             .checksum = 94u}
};

/* Compare fields, since structure padding is not part of the output. */
static int same_packet(const DataPacket *a, const DataPacket *b)
{
    return a->header.sequence == b->header.sequence
        && a->header.length == b->header.length
        && memcmp(a->payload, b->payload, sizeof a->payload) == 0
        && a->checksum == b->checksum;
}

static int test_checksums(void)
{
    /* The first three packets use the Learning Guide's decimal ciphertext. */
    const DataPacket packets[] = {
        {{0, 8}, {1, 2, 3, 4, 5, 6, 7, 8}, 0},
        {{1, 8}, {9, 10, 11, 12, 13, 14, 15, 16}, 0},
        {{2, 3}, {17, 18, 19}, 0},
        {{258, 2}, {0xFA, 0x07, 0x99}, 0x55},
        {{258, 2}, {0xFA, 0x07, 0x99, 0, 0, 0, 0, 0xFF}, 0}
    };
    const unsigned char expected[] = {44, 109, 59, 6, 6};
    for (size_t i = 0; i < sizeof packets / sizeof packets[0]; ++i)
        CHECK(packet_checksum(&packets[i]) == expected[i]);
    return 0;
}

int main(int argc, char **argv)
{
    if (test_checksums() != 0) return 1;
    if (argc == 2 && strcmp(argv[1], "--checksum") == 0) {
        puts("PASS packet_checksum");
        return 0;
    }
    unsigned char message[MAX_MESSAGE_BYTES + 1u];
    /* Position-varying plaintext: packet i must read message bytes
     * i * 8 .. i * 8 + 7, so every packet has a different payload and an
     * implementation that always reads from the message start fails the
     * joined-versus-whole comparison below. */
    for (size_t i = 0; i < sizeof message; ++i)
        message[i] = (unsigned char)('A' + i % 26u);
    const unsigned char key[] = "KEY";
    /* 34 slots accommodate 257 bytes plus the META record. */
    Record records[34];
    const size_t slots = sizeof records / sizeof records[0];
    size_t used = 99;
    const size_t lengths[] = {0, 1, 7, 8, 9, 16, 19, 256, 257};
    for (size_t t = 0; t < sizeof lengths / sizeof lengths[0]; ++t) {
        for (size_t i = 0; i < slots; ++i)
            records[i] = previous;
        size_t n = lengths[t], count = (n + 7u) / 8u;
        CHECK(build_records(message, n, key, 3u, records, slots, &used) == RESULT_OK);
        CHECK(used == count + 1u);
        CHECK(records[0].type == RECORD_META);
        CHECK(records[0].meta.total_bytes == n);
        CHECK(records[0].meta.packet_count == count);
        CHECK(records[0].data.header.sequence == 0u);
        CHECK(records[0].data.header.length == 0u);
        CHECK(records[0].data.checksum == 0u);
        for (size_t i = 0; i < PAYLOAD_SIZE; ++i)
            CHECK(records[0].data.payload[i] == 0u);
        unsigned char joined[257], whole[257];
        encrypt_bytes(message, whole, n, key, 3u, 0u);
        size_t written = 0;
        for (size_t i = 0; i < count; ++i) {
            CHECK(records[i + 1u].type == RECORD_DATA);
            CHECK(records[i + 1u].meta.total_bytes == 0u);
            CHECK(records[i + 1u].meta.packet_count == 0u);
            const DataPacket *p = &records[i + 1u].data;
            size_t expected_length = n - i * 8u;
            if (expected_length > 8u) expected_length = 8u;
            CHECK(p->header.sequence == i && p->header.length == expected_length);
            CHECK(p->checksum == packet_checksum(p));
            for (size_t j = p->header.length; j < PAYLOAD_SIZE; ++j)
                CHECK(p->payload[j] == 0u);
            memcpy(joined + written, p->payload, p->header.length);
            written += p->header.length;
        }
        CHECK(written == n && memcmp(joined, whole, n) == 0);
    }
    const struct {
        size_t length, key_length;
        unsigned int sequence;
    } bad_packets[] = {
        {0, 3, 0}, {8, 3, 1}, {8, 0, 0}, {MAX_MESSAGE_BYTES + 1u, 3, 0}
    };
    for (size_t i = 0; i < sizeof bad_packets / sizeof bad_packets[0]; ++i) {
        DataPacket out = previous.data;
        CHECK(build_packet(message, bad_packets[i].length, key,
                           bad_packets[i].key_length, bad_packets[i].sequence,
                           &out) == RESULT_INVALID);
        CHECK(same_packet(&out, &previous.data));
    }
    DataPacket last;
    CHECK(build_packet(message, MAX_MESSAGE_BYTES, key, 3u, 8191u, &last) == RESULT_OK);
    CHECK(last.header.sequence == 8191u && last.header.length == 7u);

    const struct {
        size_t length, key_length, capacity;
        Result expected;
    } failures[] = {
        {9, 3, 2, RESULT_CAPACITY}, {0, 3, 0, RESULT_CAPACITY},
        {257, 3, 33, RESULT_CAPACITY}, {1, 0, 33, RESULT_INVALID},
        {1, 0, 0, RESULT_INVALID}, {MAX_MESSAGE_BYTES + 1u, 3, 33, RESULT_INVALID}
    };
    for (size_t i = 0; i < sizeof failures / sizeof failures[0]; ++i) {
        for (size_t j = 0; j < slots; ++j)
            records[j] = previous;
        used = 99;
        CHECK(build_records(message, failures[i].length, key, failures[i].key_length,
                            records, failures[i].capacity, &used) == failures[i].expected);
        CHECK(used == 0);
        for (size_t j = 0; j < slots; ++j) {
            CHECK(records[j].type == previous.type);
            CHECK(records[j].meta.total_bytes == previous.meta.total_bytes);
            CHECK(records[j].meta.packet_count == previous.meta.packet_count);
            CHECK(same_packet(&records[j].data, &previous.data));
        }
    }
    puts("PASS Lab 4 Exercise B");
    return 0;
}
