// FUN_0a6596 @ 0a6596  (86 bytes)

void FUN_0a6596(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00c94a;
  DAT_00c94a = uVar1 | 8;
  uVar1 = DAT_00c94a;
  DAT_00c94a = uVar1 | 4;
  DAT_00c95c = 0xffff;
  DAT_00c95e = 0xffff;
  uVar1 = DAT_00c946;
  DAT_00c946 = uVar1 & 0xf7ff;
  DAT_00e0b9 = 0;
  uVar1 = DAT_00c948;
  DAT_00c948 = uVar1 & 0xfeff;
  uVar1 = DAT_00c948;
  DAT_00c948 = uVar1 & 0xfdff;
  uVar1 = DAT_00c966;
  DAT_00c966 = uVar1 & 0xffef;
  uVar1 = DAT_00c966;
  DAT_00c966 = uVar1 & 0xffdf;
  uVar1 = DAT_00c966;
  DAT_00c966 = uVar1 & 0xffbf;
  DAT_00e0ba = 0;
  uVar1 = DAT_00c946;
  DAT_00c946 = uVar1 & 0xfdff;
  return;
}


/* ---- disassembly ----
0a6596  mov r4,#0x8
0a6598  or 0xc94a,r4
0a659c  mov r4,#0x4
0a659e  or 0xc94a,r4
0a65a2  mov 0xc95c,0xff1e
0a65a6  mov 0xc95e,0xff1e
0a65aa  mov r4,#0xf7ff
0a65ae  and 0xc946,r4
0a65b2  movb 0xe0b9,0xff1c
0a65b6  mov r4,#0xfeff
0a65ba  and 0xc948,r4
0a65be  mov r4,#0xfdff
0a65c2  and 0xc948,r4
0a65c6  mov r4,#0xffef
0a65ca  and 0xc966,r4
0a65ce  mov r4,#0xffdf
0a65d2  and 0xc966,r4
0a65d6  mov r4,#0xffbf
0a65da  and 0xc966,r4
0a65de  movb 0xe0ba,0xff1c
0a65e2  mov r4,#0xfdff
0a65e6  and 0xc946,r4
0a65ea  rets
*/
