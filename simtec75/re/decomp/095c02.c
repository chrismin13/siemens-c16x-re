// ign_hw_init @ 095c02  (146 bytes)

/* Gets the four ignition coil outputs ready: compare registers CC4 to CC7 set to 0xFFF with compare
   off, interrupt levels CC4 0x64 (coil index 0, cylinder 1), CC6 0x65 (index 1, cylinder 3), CC7
   0x66 (index 2, cylinder 4), CC5 0x67 (index 3, cylinder 2), feedback timers T2 and T3 stopped
   with their interrupts armed, the coil time-limit queue emptied (0xCD32, 0xCD33) and paired-spark
   mode FD8A.8 cleared (095c26). Called by the power state machine 097fb8 */

void ign_hw_init(void)

{
  __atomic(1);
  T3CON = T3CON | 0xff;
  T3IC = 0x2b;
  __atomic(1);
  T2CON = T2CON | 0xff;
  T2IC = 99;
  v_spark_q_rd = 0;
  v_spark_q_wr = 0;
  v_pwr_flags = v_pwr_flags & 0xfeff;
  __atomic(1);
  CC4 = 0xfff;
  CC4IC = 100;
  __atomic(1);
  CC6 = 0xfff;
  CC6IC = 0x65;
  __atomic(1);
  CC7 = 0xfff;
  CC7IC = 0x66;
  __atomic(1);
  CCM1 = 0xff;
  CC5 = 0xfff;
  CC5IC = 0x67;
  SSCEIC = 0;
  __atomic(1);
  CCM6 = CCM6 & 0xfff;
  CC27IC = 0x62;
  __atomic(1);
  CCM7 = CCM7 & 0xfff;
  CC14IC = 0x61;
  return;
}


/* ---- disassembly ----
095c02  mov 0xff62,#0x0
095c06  atomic #0x1
095c08  bfldl 0xff42,#0x0,#0xff
095c0c  mov 0xff62,#0x2b
095c10  mov 0xff60,#0x0
095c14  atomic #0x1
095c16  bfldl 0xff40,#0x0,#0xff
095c1a  mov 0xff60,#0x63
095c1e  movb 0xcd32,0xff1c
095c22  movb 0xcd33,0xff1c
095c26  bclr 0xfd8a.0x8
095c28  mov 0xff80,#0x0
095c2c  atomic #0x1
095c2e  bfldl 0xff54,#0x0,#0xf
095c32  mov 0xfe88,#0xfff
095c36  mov 0xff80,#0x64
095c3a  mov 0xff84,#0x0
095c3e  atomic #0x1
095c40  bfldh 0xff54,#0xf,#0x0
095c44  mov 0xfe8c,#0xfff
095c48  mov 0xff84,#0x65
095c4c  mov 0xff86,#0x0
095c50  atomic #0x1
095c52  bfldh 0xff54,#0xf0,#0x0
095c56  mov 0xfe8e,#0xfff
095c5a  mov 0xff86,#0x66
095c5e  mov 0xff82,#0x0
095c62  atomic #0x1
095c64  bfldl 0xff54,#0x0,#0xf0
095c68  mov 0xfe8a,#0xfff
095c6c  mov 0xff82,#0x67
095c70  extr #0x1
095c72  mov 0xff76,#0x0
095c76  atomic #0x1
095c78  bfldh 0xff26,#0xf0,#0x0
095c7c  extr #0x2
095c7e  mov 0xf176,#0x62
095c82  mov 0xff94,#0x0
095c86  atomic #0x1
095c88  bfldh 0xff28,#0xf0,#0x0
095c8c  extr #0x1
095c8e  mov 0xff94,#0x61
095c92  rets
*/
