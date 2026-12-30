// ign_coil_diag_cal_reload @ 0e6526  (58 bytes)

/* 1 s reload (called from task 0x42 0d2aac): copies coil diagnostic calibration scalars
   0xF1F75..0xF1F86 into RAM 0xF546..0xF547 and 0xF8BE..0xF8C6 */

void ign_coil_diag_cal_reload(void)

{
  DAT_00f547 = DAT_0f1f76;
  DAT_00f546 = DAT_0f1f75;
  DAT_00f8be = DAT_0f1f86;
  DAT_00f8c0 = DAT_0f1f78;
  DAT_00f8c2 = DAT_0f1f7a;
  DAT_00f8c4 = DAT_0f1f7c;
  DAT_00f8c6 = DAT_0f1f7e;
  return;
}


/* ---- disassembly ----
0e6526  movb RL4,0x1f76
0e652a  movb 0xf547,RL4
0e652e  movb RL5,0x1f75
0e6532  movb 0xf546,RL5
0e6536  mov r4,0x1f86
0e653a  mov 0xf8be,r4
0e653e  mov r5,0x1f78
0e6542  mov 0xf8c0,r5
0e6546  mov r2,0x1f7a
0e654a  mov 0xf8c2,r2
0e654e  mov r3,0x1f7c
0e6552  mov 0xf8c4,r3
0e6556  mov r1,0x1f7e
0e655a  mov 0xf8c6,r1
0e655e  rets
*/
