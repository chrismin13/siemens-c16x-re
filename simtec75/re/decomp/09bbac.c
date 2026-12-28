// can2_hw_init_entry @ 09bbac  (14 bytes)

/* CAN2 controller set-up with its interrupt held off; then interrupt register XP1IC = 0x48
   (enabled, level 2, group 0) and 0xFD92.11 = 0, "no frame received yet" (09bbac) */

void can2_hw_init_entry(void)

{
  can2_hw_init();
  DAT_00fd92 = DAT_00fd92 & 0xf7ff;
  CC11IC = CC11IC & 0xffb7 | 0xff;
  return;
}


/* ---- disassembly ----
09bbac  calls 0x09bbba
09bbb0  bclr 0xfd92.0xb
09bbb2  extr #0x1
09bbb4  bfldl 0xff8e,#0x48,#0xff
09bbb8  rets
*/
