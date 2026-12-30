// io_cc17_vss_init @ 0e8a9c  (58 bytes)

/* Init CC17 (P8.1) rising-edge capture (CCM4[7:4]=0x9, ESFR CC17IC=0x7A, PEC2 PECC2=4), resets
   counters 0xF426/0xF428/0xF740/0xF742 and clears 8-entry ring buffer via 0e8ad6 */

void io_cc17_vss_init(void)

{
  ushort uVar1;
  
  uVar1 = DP8;
  DP8 = uVar1 & 0xfffd;
  uVar1 = DP8;
  DP8 = uVar1 & 0xfffd;
  uVar1 = CCM4;
  CCM4 = uVar1 & 0xff6f | 0xf0;
  T3IC = 0x7a;
  io_cc17_buf_clear();
  DAT_00f428 = 0;
  v_vss_period_sum = 0;
  DAT_00f742 = 0;
  DAT_00f426 = 0;
  DAT_00fcea = 0xff1c;
  DAT_00fce8 = 0xff1c;
  PECC2 = 4;
  return;
}


/* ---- disassembly ----
0e8a9c  extr #0x1
0e8a9e  bclr 0xffd6.0x1
0e8aa0  bclr 0xffd6.0x1
0e8aa2  bfldl 0xff22,#0x90,#0xf0
0e8aa6  extr #0x1
0e8aa8  mov 0xff62,#0x7a
0e8aac  calls 0x0e8ad6
0e8ab0  movb 0xf428,0xff1c
0e8ab4  mov 0xf740,0xff1c
0e8ab8  mov 0xf742,0xff1c
0e8abc  movb 0xf426,0xff1c
0e8ac0  mov r4,#0xff1c
0e8ac4  mov 0xfcea,r4
0e8ac8  mov r4,#0xff1c
0e8acc  mov 0xfce8,r4
0e8ad0  mov 0xfec4,#0x4
0e8ad4  rets
*/
