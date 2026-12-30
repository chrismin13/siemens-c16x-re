// io_odrvA_cfg_send @ 0e6bf4  (216 bytes)

/* Sends full 13-byte config + output SPI frame (0x2x..0x5x, 0xA0, 0xB0, 0xDF, 0xCF, 0xEF, 0xFF,
   0x14, 0x70, 0xB0) to primary smart driver ASIC from R12 and resets frame counters 0xF509/0xF50A
    */

void io_odrvA_cfg_send(ushort param_1)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  DAT_00f508 = 4;
  DAT_00f518 = (byte)param_1 & 0xf | 0x20;
  DAT_00f519 = (byte)((param_1 & 0xf0) >> 4) | 0x30;
  bVar1 = (byte)(param_1 >> 8);
  DAT_00f51a = bVar1 & 0xf | 0x40;
  DAT_00f51b = bVar1 >> 4 | 0x50;
  DAT_00f51c = 0xa0;
  DAT_00f51d = 0xb0;
  DAT_00f51e = 0xdf;
  DAT_00f51f = 0xcf;
  DAT_00f520 = 0xef;
  DAT_00f521 = 0xff;
  DAT_00f522 = 0x14;
  DAT_00f523 = 0x70;
  DAT_00f524 = 0xb0;
  DAT_00f525 = 0xd;
  DAT_00f509 = 0;
  DAT_00f50a = 0;
  uVar3 = v_ssc_job_flags;
  v_ssc_job_flags = uVar3 & 0xffdf;
  uVar3 = v_ssc_job_flags;
  v_ssc_job_flags = uVar3 | 0x2000;
  DAT_00f86c = param_1;
  uVar2 = DAT_00f86c;
  DAT_00f86e = uVar2;
  __atomic(2);
  uVar3 = DAT_00fd98;
  if ((uVar3 & 0x800) == 0) {
    uVar3 = SSCTIC;
    SSCTIC = uVar3 & 0xff3f | 0xc0;
  }
  return;
}


/* ---- disassembly ----
0e6bf4  mov [-r0],r6
0e6bf6  movb RL4,#0x4
0e6bf8  movb 0xf508,RL4
0e6bfc  mov r4,#0xf
0e6bfe  and r4,r12
0e6c00  movb RL6,RL4
0e6c02  movb RL4,#0x20
0e6c06  orb RL4,RL6
0e6c08  movb 0xf518,RL4
0e6c0c  mov r4,#0xf0
0e6c10  and r4,r12
0e6c12  shr r4,#0x4
0e6c14  movb RL6,RL4
0e6c16  movb RL4,#0x30
0e6c1a  orb RL4,RL6
0e6c1c  movb 0xf519,RL4
0e6c20  mov r4,#0xf00
0e6c24  and r4,r12
0e6c26  shr r4,#0x8
0e6c28  movb RL6,RL4
0e6c2a  movb RL4,#0x40
0e6c2e  orb RL4,RL6
0e6c30  movb 0xf51a,RL4
0e6c34  mov r4,#0xf000
0e6c38  and r4,r12
0e6c3a  shr r4,#0xc
0e6c3c  movb RL6,RL4
0e6c3e  movb RL4,#0x50
0e6c42  orb RL4,RL6
0e6c44  movb 0xf51b,RL4
0e6c48  movbz r4,0xf508
0e6c4c  shr r4,#0x4
0e6c4e  movb RL6,RL4
0e6c50  movb RL4,#0xa0
0e6c54  orb RL4,RL6
0e6c56  movb 0xf51c,RL4
0e6c5a  movb RL5,#0xb0
0e6c5e  movb 0xf51d,RL5
0e6c62  movb RL3,#0xdf
0e6c66  movb 0xf51e,RL3
0e6c6a  movb RL2,#0xcf
0e6c6e  movb 0xf51f,RL2
0e6c72  movb RL1,#0xef
0e6c76  movb 0xf520,RL1
0e6c7a  movb 0xf521,0xff1e
0e6c7e  movb RL6,0xf508
0e6c82  andb RL6,#0xf
0e6c86  movb RL4,#0x10
0e6c8a  orb RL4,RL6
0e6c8c  movb 0xf522,RL4
0e6c90  movb RL4,#0x70
0e6c94  movb 0xf523,RL4
0e6c98  movb RL4,#0xb0
0e6c9c  movb 0xf524,RL4
0e6ca0  movb RL4,#0xd
0e6ca2  movb 0xf525,RL4
0e6ca6  movb 0xf509,0xff1c
0e6caa  movb 0xf50a,0xff1c
0e6cae  bclr 0xfdbc.0x5
0e6cb0  bset 0xfdbc.0xd
0e6cb2  mov 0xf86c,r12
0e6cb6  mov r4,0xf86c
0e6cba  mov 0xf86e,r4
0e6cbe  atomic #0x2
0e6cc0  jb 0xfd98.0xb,0x0e6cc8
0e6cc4  bfldl 0xff72,#0xc0,#0xc0
0e6cc8  LAB_0e6cc8: mov r6,[r0+]
0e6cca  rets
*/
