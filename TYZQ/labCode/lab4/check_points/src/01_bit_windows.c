/************************************************************
 ** COPYRIGHT (c) 2026 Glasgow College Hainan, UESTC.
 **
 ** NAME:        01_bit_windows.c
 **
 ** DESCRIPTION: UESTCHN1005 - Lab 4 Check Point 1 Bit Windows
 **
 ** AUTHOR:      Wang, Ziyang
 **              Xie, Shuangyang
 **              YOUR NAME HERE
 **
 ** DATE:        2026-11-05
 **
 ************************************************************/

#include <stdio.h>

int main(void)
{
  const unsigned int value = 0xB2u;
  const unsigned int original = value;
  unsigned int upper = 0, lower = 0;

  lower = value & 0x0Fu;
  upper = value >> 4;

  /* Verification: prints decimal values, checks their ranges,
   * reconstructs the byte, and checks that the source was not modified.
   * A group value of 16 or more is not a correctly extracted four-bit value. */
  printf("Original: 0x%02X\n", value);
  printf(
    "Upper: %u\n"
    "Lower: %u\n",
    upper,
    lower);
  printf("Both in 0..15: %s\n", (upper <= 15u && lower <= 15u) ? "yes" : "no");
  printf("Rebuilds original: %s\n", (upper * 16u + lower == original) ? "yes" : "no");
  printf("Original unchanged: %s\n", value == original ? "yes" : "no");
  return 0;
}
