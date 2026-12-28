// tq_mon_prelimit_cnt_clear @ 0d0ec4  (6 bytes)

/* Sets the count of first-level torque limitations 0xE52E to 0. Called when all fault codes are
   cleared (0b7674) and at power-up if the stored learned values are not usable (0xE778.4, 0de342).
   The count is kept in the learned-values block at +0x54E (0de33c) */

void tq_mon_prelimit_cnt_clear(void)

{
  DAT_00e52e = 0;
  return;
}


/* ---- disassembly ----
0d0ec4  mov 0xe52e,0xff1c
0d0ec8  rets
*/
