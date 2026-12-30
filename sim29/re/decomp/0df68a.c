// lib_rt_div_u32_long @ 0df68a  (88 bytes)

/* Tasking C166 runtime unsigned 32/32-bit shift-and-correct division helper for R11 != 0 */

short lib_rt_div_u32_long(void)

{
  uint uVar1;
  int iVar2;
  ushort in_r4;
  ushort uVar3;
  short sVar4;
  ushort in_r5;
  ushort uVar5;
  ushort in_r10;
  ushort uVar6;
  ushort in_r11;
  ushort uVar7;
  
  uVar3 = in_r4;
  uVar5 = in_r5;
  uVar6 = in_r10;
  uVar7 = in_r11;
  do {
    uVar6 = uVar6 >> 1 | uVar7 << 0xf;
    uVar3 = uVar3 >> 1 | uVar5 << 0xf;
    uVar5 = uVar5 >> 1;
    uVar7 = uVar7 >> 1;
  } while (uVar7 != 0);
  uVar1 = CONCAT22(uVar5,uVar3) / (uint)uVar6;
  sVar4 = (short)uVar1;
  iVar2 = (uVar1 & 0xffff) * (uint)in_r10;
  uVar5 = (ushort)((uint)iVar2 >> 0x10);
  uVar7 = sVar4 * in_r11 + uVar5;
  if (((CARRY2(sVar4 * in_r11,uVar5)) || (in_r5 < uVar7)) ||
     ((in_r5 <= uVar7 && (in_r4 < (ushort)iVar2)))) {
    sVar4 = sVar4 + -1;
  }
  return sVar4;
}


/* ---- disassembly ----
0df68a  mov [-r0],r4
0df68c  mov [-r0],r5
0df68e  mov [-r0],r10
0df690  mov [-r0],r11
0df692  LAB_0df692: shr r10,#0x1
0df694  bmov r10.0xf,r11.0x0
0df698  shr r11,#0x1
0df69a  shr r4,#0x1
0df69c  bmov r4.0xf,r5.0x0
0df6a0  shr r5,#0x1
0df6a2  or r11,r11
0df6a4  jmpr cc_NE,0x0df692
0df6a6  mov 0xfe0c,r5
0df6aa  mov 0xfe0e,r4
0df6ae  divlu r10
0df6b0  mov r4,0xfe0e
0df6b4  mov r10,[r0+]
0df6b6  mulu r4,r10
0df6b8  mov r5,0xfe0e
0df6bc  mov r10,[r0+]
0df6be  mulu r4,r10
0df6c0  mov r11,0xfe0e
0df6c4  add r5,0xfe0c
0df6c8  jmpr cc_C,0x0df6da
0df6ca  mov r10,[r0]
0df6cc  cmp r5,r10
0df6ce  jmpr cc_UGT,0x0df6da
0df6d0  jmpr cc_C,0x0df6dc
0df6d2  mov r10,[r0+#0x2]
0df6d6  cmp r11,r10
0df6d8  jmpr cc_ULE,0x0df6dc
0df6da  LAB_0df6da: sub r4,#0x1
0df6dc  LAB_0df6dc: mov r5,#0x0
0df6de  add r0,#0x4
0df6e0  rets
*/
