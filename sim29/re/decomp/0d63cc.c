// thr_tps_diag_wakeup_init @ 0d63cc  (128 bytes)

/* KL15-on init (0ddb62): resets TPS fault counter 0xE7C6..0xE7C8, clears TPS diag flags
   0xFD7C.4..15 & 0xFD7E.0..2, resets min/max trackers 0xF6F4..0xF6FC */

void thr_tps_diag_wakeup_init(void)

{
  undefined2 uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,0);
  uVar4 = DAT_00fd7c;
  DAT_00fd7c = uVar4 | 0x100;
  uVar4 = DAT_00fd7c;
  DAT_00fd7c = uVar4 & 0xffbf;
  uVar4 = DAT_00fd7c;
  DAT_00fd7c = uVar4 & 0xffdf;
  uVar4 = DAT_00fd7c;
  DAT_00fd7c = uVar4 & 0xffef;
  uVar4 = DAT_00fd7c;
  DAT_00fd7c = uVar4 & 0xff7f;
  uVar4 = DAT_00fd7c;
  DAT_00fd7c = uVar4 & 0xfbff;
  uVar4 = DAT_00fd7c;
  DAT_00fd7c = uVar4 & 0xfdff;
  uVar4 = DAT_00fd7c;
  DAT_00fd7c = uVar4 & 0xefff;
  uVar4 = DAT_00fd7c;
  DAT_00fd7c = uVar4 & 0xf7ff;
  uVar4 = DAT_00fd7c;
  DAT_00fd7c = uVar4 & 0x7fff;
  uVar4 = DAT_00fd7e;
  DAT_00fd7e = uVar4 & 0xfffe;
  uVar4 = DAT_00fd7e;
  DAT_00fd7e = uVar4 & 0xfffd;
  uVar4 = DAT_00fd7e;
  DAT_00fd7e = uVar4 & 0xfffb;
  DAT_00f6fc = 0;
  DAT_00f6f4 = 0x3ff;
  DAT_00f6f8 = 0;
  DAT_00f6f6 = 0x3ff;
  DAT_00f6fa = 0;
  uVar4 = DAT_00fd7e;
  DAT_00fd7e = uVar4 & 0xff7f;
  uVar4 = DAT_00fd7e;
  DAT_00fd7e = uVar4 & 0xfeff;
  uVar4 = DAT_00fd7e;
  DAT_00fd7e = uVar4 & 0xffbf;
  uVar4 = DAT_00fd7e;
  DAT_00fd7e = uVar4 & 0xfdff;
  uVar4 = v_tps1_adc;
  DAT_00f409 = (undefined1)(uVar4 >> 2);
  sVar2 = v_tps2_adc;
  DAT_00f40b = (undefined1)(0x3ffU - sVar2 >> 2);
  uVar1 = v_tps1_adc;
  uVar3 = v_thr_nvm_stop1_lo;
  DAT_00f40a = DAT_00f409;
  uVar4 = lib_sub_sat_u16(uVar1,uVar3);
  DAT_00f40c = (char)(uVar4 >> 2);
  return;
}


/* ---- disassembly ----
0d63cc  mov r12,#0xe7c6
0d63d0  mov r13,#0xe7c7
0d63d4  mov r14,#0xe7c8
0d63d8  mov r15,#0x0
0d63da  calls 0x09aab2
0d63de  bset 0xfd7c.0x8
0d63e0  bclr 0xfd7c.0x6
0d63e2  bclr 0xfd7c.0x5
0d63e4  bclr 0xfd7c.0x4
0d63e6  bclr 0xfd7c.0x7
0d63e8  bclr 0xfd7c.0xa
0d63ea  bclr 0xfd7c.0x9
0d63ec  bclr 0xfd7c.0xc
0d63ee  bclr 0xfd7c.0xb
0d63f0  bclr 0xfd7c.0xf
0d63f2  bclr 0xfd7e.0x0
0d63f4  bclr 0xfd7e.0x1
0d63f6  bclr 0xfd7e.0x2
0d63f8  mov 0xf6fc,0xff1c
0d63fc  mov r4,#0x3ff
0d6400  mov 0xf6f4,r4
0d6404  mov 0xf6f8,0xff1c
0d6408  mov r5,#0x3ff
0d640c  mov 0xf6f6,r5
0d6410  mov 0xf6fa,0xff1c
0d6414  bclr 0xfd7e.0x7
0d6416  bclr 0xfd7e.0x8
0d6418  bclr 0xfd7e.0x6
0d641a  bclr 0xfd7e.0x9
0d641c  mov r2,0xd2f6
0d6420  shr r2,#0x2
0d6422  movb 0xf40a,RL2
0d6426  movb 0xf409,RL2
0d642a  mov r2,#0x3ff
0d642e  sub r2,0xd2f8
0d6432  shr r2,#0x2
0d6434  movb 0xf40b,RL2
0d6438  mov r12,0xd2f6
0d643c  mov r13,0xe780
0d6440  calls 0x09909e
0d6444  shr r4,#0x2
0d6446  movb 0xf40c,RL4
0d644a  rets
*/
