/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        02_global_position.c
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Check Point 2 Global Positions
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **              YOUR NAME HERE
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#include <stdio.h>

#define PACKET_CAPACITY 8u
#define KEY "KEY"
#define KEY_LENGTH 3u

/* sequence is the packet number; local_index selects a byte in that packet.
 * Both start at zero. Assume local_index < PACKET_CAPACITY and small packet
 * numbers, so the global position fits in unsigned int. */
void show_position(unsigned int sequence, unsigned int local_index)
{
  const char key[] = KEY;
  unsigned int global_position = 0, key_index = 0;

  global_position = sequence * PACKET_CAPACITY + local_index;

  key_index = global_position % KEY_LENGTH;

  /* Supplied checks verify the position and range. Compare the printed
   * key index/character with your paper trace to verify key selection too.
   * The output deliberately does not print the expected answers. */
  printf("Packet: %u; local index: %u\n", sequence, local_index);
  printf(
    "Global position: %u\n"
    "Key index: %u\n",
    global_position,
    key_index);
  printf(
    "Requested position: %s\n",
    global_position / PACKET_CAPACITY == sequence
        && global_position % PACKET_CAPACITY == local_index
      ? "yes"
      : "no");
  printf("Key index in range: %s\n", key_index < KEY_LENGTH ? "yes" : "no");
  if (key_index < KEY_LENGTH)
    printf("Key character: %c\n", key[key_index]);
  printf("\n");
}

int main(void)
{
  /* Testing calls: predict each result on paper before running.
   * Compare the last byte of packet 0 with the first byte of packet 1,
   * then compare local index 1 in packets 1 and 2.
   * Add a call with a different valid pair of arguments of your choice. */
  show_position(0u, 0u);
  show_position(0u, 7u);
  show_position(1u, 0u);
  show_position(1u, 1u);
  show_position(2u, 1u);
  return 0;
}
