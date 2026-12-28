// tq_cyl_cut_eff @ 0d3c70  (108 bytes)

/* current and previous enabled counts (0xFDDE bits 0..3) / 8 -> 0xE67A, 0xE670 forced to unity
   until first full pair (0xFD74.5) */

void tq_cyl_cut_eff(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = DAT_00cbb7;
  DAT_00cbb8 = DAT_00cbb7;
  DAT_00cbb7 = 0;
  uVar2 = 0;
  do {
    if ((1 << uVar2 & v_inj_evt_flags & 0x3f) != 0) {
      DAT_00cbb7 = DAT_00cbb7 + 1;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 4);
  DAT_00e67a = ((ushort)DAT_00cbb7 + (ushort)bVar1 & 1) << 0xc |
               ((ushort)DAT_00cbb7 + (ushort)bVar1 >> 1) << 0xd;
  if ((DAT_00e67a < 0x8000) && ((DAT_00fd74 & 0x20) == 0)) {
    v_tq_cyl_eff = 0x8000;
    return;
  }
  v_tq_cyl_eff = DAT_00e67a;
  DAT_00fd74 = DAT_00fd74 | 0x20;
  return;
}


/* ---- disassembly ----
0d3c70  movb RL1,0xcbb7
0d3c74  movb 0xcbb8,RL1
0d3c78  movb 0xcbb7,0xff1c
0d3c7c  mov r12,#0x0
0d3c7e  LAB_0d3c7e: mov r13,#0x1
0d3c80  shl r13,r12
0d3c82  and r13,0xfdde
0d3c86  and r13,#0x3f
0d3c8a  jmpr cc_EQ,0x0d3c90
0d3c8c  subb 0xcbb7,0xff1e
0d3c90  LAB_0d3c90: add r12,#0x1
0d3c92  cmp r12,#0x4
0d3c94  jmpr cc_C,0x0d3c7e
0d3c96  movbz r12,0xcbb7
0d3c9a  movbz r13,0xcbb8
0d3c9e  add r12,r13
0d3ca0  mov r13,r12
0d3ca2  ashr r13,#0xf
0d3ca4  mov r14,r12
0d3ca6  shl r12,#0xf
0d3ca8  shl r13,#0xf
0d3caa  shr r14,#0x1
0d3cac  or r13,r14
0d3cae  mov r14,r13
0d3cb0  shr r12,#0x3
0d3cb2  shr r13,#0x3
0d3cb4  shl r14,#0xd
0d3cb6  or r12,r14
0d3cb8  mov 0xe67a,r12
0d3cbc  cmp r12,#0x8000
0d3cc0  jmpr cc_NC,0x0d3cd0
0d3cc2  jb 0xfd74.0x5,0x0d3cd0
0d3cc6  mov r13,#0x8000
0d3cca  mov 0xe670,r13
0d3cce  rets
0d3cd0  LAB_0d3cd0: mov r12,0xe67a
0d3cd4  mov 0xe670,r12
0d3cd8  bset 0xfd74.0x5
0d3cda  rets
*/
