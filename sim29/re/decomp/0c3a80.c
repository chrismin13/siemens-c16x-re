// lam_pi_i_gain_rich_calc @ 0c3a80  (124 bytes)

/* Scale rich-direction lambda I-gain (0xD006) by adapted half-period asymmetry 0xC32C vs target
   0xE242 */

void lam_pi_i_gain_rich_calc(short param_1)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  sVar2 = v_lam_osc_trim_rich;
  cVar3 = DAT_00e242;
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_1 + 0x57U & 0x3fff) + 0xf0000) = 0;
  }
  else {
    bVar4 = DAT_00e242;
    uVar6 = lib_add_u16_s16_sat_u16((ushort)bVar4 << 7,sVar2 >> 1);
    bVar4 = DAT_00e242;
    uVar5 = lib_div_shl8_sat_u8((ushort)bVar4 << 6,uVar6);
    *(undefined1 *)((uint3)(param_1 + 0x57U & 0x3fff) + 0xf0000) = uVar5;
  }
  uVar1 = param_1 + 0x57;
  uVar5 = lib_clamp_u8(*(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000),DAT_0f1b07,DAT_0f1b06);
  *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar5;
  uVar6 = DAT_00d006;
  uVar6 = lib_mul_u16_u8_shr7_sat(uVar6,*(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
  uVar1 = param_1 + 0x50;
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar6;
  if (0x7fff < *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000)) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0c3a80  mov [-r0],r9
0c3a82  mov [-r0],r8
0c3a84  mov [-r0],r6
0c3a86  mov r8,r12
0c3a88  mov r9,0xc32c
0c3a8c  ashr r9,#0x1
0c3a8e  movb RL4,0xe242
0c3a92  cmpb RL4,#0x0
0c3a94  jmpr cc_NE,0x0c3a9e
0c3a96  movb RL5,#0x0
0c3a98  movb [r8+#0x57],RL5
0c3a9c  jmpr cc_UC,0x0c3aba
0c3a9e  LAB_0c3a9e: movbz r12,0xe242
0c3aa2  shl r12,#0x7
0c3aa4  mov r13,r9
0c3aa6  calls 0x0984de
0c3aaa  mov r13,r4
0c3aac  movbz r12,0xe242
0c3ab0  shl r12,#0x6
0c3ab2  calls 0x098842
0c3ab6  movb [r8+#0x57],RL4
0c3aba  LAB_0c3aba: mov r6,r8
0c3abc  add r6,#0x57
0c3ac0  movb RL4,[r6]
0c3ac2  movbz r12,RL4
0c3ac4  movbz r13,0x1b07
0c3ac8  movbz r14,0x1b06
0c3acc  calls 0x098a74
0c3ad0  movb [r6],RL4
0c3ad2  mov r12,0xd006
0c3ad6  movb RL4,[r6]
0c3ad8  movbz r13,RL4
0c3ada  calls 0x098e08
0c3ade  mov r6,r8
0c3ae0  add r6,#0x50
0c3ae4  mov [r6],r4
0c3ae6  mov r4,[r6]
0c3ae8  cmp r4,#0x7fff
0c3aec  jmpr cc_ULE,0x0c3af4
0c3aee  mov r4,#0x7fff
0c3af2  mov [r6],r4
0c3af4  LAB_0c3af4: mov r6,[r0+]
0c3af6  mov r8,[r0+]
0c3af8  mov r9,[r0+]
0c3afa  rets
*/
