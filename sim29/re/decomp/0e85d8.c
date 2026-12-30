// io_odrvB_diag_decode @ 0e85d8  (142 bytes)

/* Decodes 2-bit/ch status word 0xF526 (sync 0xF527==0x96) of secondary SPI output driver into
   short-to-bat 0xF870, short-to-gnd 0xF872, open-load 0xF874, any-fault 0xF880 */

void io_odrvB_diag_decode(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar1 = v_ssc_job_flags;
  if ((((uVar1 & 8) == 0) && (uVar1 = v_ssc_job_flags, (uVar1 & 0x800) == 0)) &&
     (DAT_00f527 == -0x6a)) {
    uVar1 = DAT_00fd98;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = DAT_00fd98;
      DAT_00fd98 = uVar1 | 0x400;
    }
    else {
      uVar1 = DAT_00f526 & 0x5555;
      uVar2 = DAT_00f526 >> 1 & 0x5555;
      uVar3 = DAT_00f870;
      DAT_00f870 = uVar3 | ~(uVar1 & uVar2) & uVar2;
      uVar3 = DAT_00f872;
      uVar4 = DAT_00f87e;
      DAT_00f872 = (~(uVar1 | uVar2) | uVar3) & uVar4;
      uVar3 = DAT_00f870;
      uVar4 = DAT_00f880;
      DAT_00f880 = uVar4 | uVar3;
      uVar5 = DAT_00f874;
      uVar7 = DAT_00f87e;
      uVar6 = DAT_00f87c;
      uVar4 = DAT_00f872;
      uVar1 = (~(uVar1 & uVar2) & uVar1 | uVar5) & uVar7 & uVar6 & ~(uVar3 | uVar4);
      DAT_00f874 = uVar1;
      DAT_00f876 = uVar1 | uVar3 | uVar4;
    }
  }
  else {
    uVar1 = DAT_00fd98;
    DAT_00fd98 = uVar1 & 0xfbff;
    uVar1 = DAT_00fd98;
    DAT_00fd98 = uVar1 | 0x200;
    uVar1 = v_ssc_job_flags;
    v_ssc_job_flags = uVar1 & 0xfff7;
  }
  DAT_00f527 = 0x69;
  return;
}


/* ---- disassembly ----
0e85d8  jb 0xfdbc.0x3,0x0e85ea
0e85dc  jb 0xfdbc.0xb,0x0e85ea
0e85e0  movb RL4,0xf527
0e85e4  cmpb RL4,#0x96
0e85e8  jmpr cc_EQ,0x0e85f2
0e85ea  LAB_0e85ea: bclr 0xfd98.0xa
0e85ec  bset 0xfd98.0x9
0e85ee  bclr 0xfdbc.0x3
0e85f0  jmpr cc_UC,0x0e865c
0e85f2  LAB_0e85f2: jnb 0xfd98.0xa,0x0e865a
0e85f6  movbz r12,0xf526
0e85fa  and r12,#0x5555
0e85fe  movbz r4,0xf526
0e8602  shr r4,#0x1
0e8604  mov r13,r4
0e8606  and r13,#0x5555
0e860a  mov r14,r12
0e860c  and r14,r13
0e860e  cpl r14
0e8610  mov r4,r14
0e8612  and r4,r13
0e8614  or 0xf870,r4
0e8618  mov r4,r12
0e861a  or r4,r13
0e861c  cpl r4
0e861e  or r4,0xf872
0e8622  and r4,0xf87e
0e8626  mov 0xf872,r4
0e862a  mov r5,0xf870
0e862e  or 0xf880,r5
0e8632  mov r2,r14
0e8634  and r2,r12
0e8636  or r2,0xf874
0e863a  and r2,0xf87e
0e863e  and r2,0xf87c
0e8642  mov r15,r5
0e8644  or r15,0xf872
0e8648  mov r3,r15
0e864a  cpl r3
0e864c  and r2,r3
0e864e  mov 0xf874,r2
0e8652  or r2,r15
0e8654  mov 0xf876,r2
0e8658  jmpr cc_UC,0x0e865c
0e865a  LAB_0e865a: bset 0xfd98.0xa
0e865c  LAB_0e865c: movb RL4,#0x69
0e8660  movb 0xf527,RL4
0e8664  rets
*/
