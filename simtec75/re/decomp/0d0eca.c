// tq_mon_prelimit_reset @ 0d0eca  (40 bytes)

/* Puts the first-level torque limiter into its rest state: clears 0xFD6E bits 2 to 6 and 0xE52A,
   sets the limits 0xE51C, 0xE51E and 0xE526 to cal 0x709D4 (3200 = 100 Nm) and the start allowance
   0xE52C to cal 0x709CA (255 Nm). Called at power-up (0ce88e) and in every pass of 0d0ef2 in which
   the limiter may not run. Careful: 100 Nm is then a real limit in 0xE51C/0xE51E, also in stock
   where 0x704D6/0x704D7 switch the limiter off, because those switches are only looked at in the
   normal pass */

void tq_mon_prelimit_reset(void)

{
  v_tq_flags2 = v_tq_flags2 & 0xff83;
  DAT_00e52a = 0;
  DAT_00e526 = c_tq_prelimit_init;
  v_tq_prelimit_slow = c_tq_prelimit_init;
  v_tq_prelimit_fast = c_tq_prelimit_init;
  DAT_00e52c = c_tq_prelimit_init_e52c;
  return;
}


/* ---- disassembly ----
0d0eca  bclr 0xfd6e.0x6
0d0ecc  bclr 0xfd6e.0x5
0d0ece  bclr 0xfd6e.0x4
0d0ed0  bclr 0xfd6e.0x3
0d0ed2  bclr 0xfd6e.0x2
0d0ed4  mov 0xe52a,0xff1c
0d0ed8  mov r12,0x9d4
0d0edc  mov 0xe526,r12
0d0ee0  mov 0xe51e,r12
0d0ee4  mov 0xe51c,r12
0d0ee8  mov r13,0x9ca
0d0eec  mov 0xe52c,r13
0d0ef0  rets
*/
