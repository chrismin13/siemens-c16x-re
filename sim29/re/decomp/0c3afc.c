// lam_pi_i_gain_lean_calc @ 0c3afc  (124 bytes)

/* Scale lean-direction lambda I-gain (0xD004) by adapted half-period asymmetry 0xC32A vs target
   0xE242 */

void lam_pi_i_gain_lean_calc(short param_1)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  sVar2 = v_lam_osc_trim_lean;
  cVar3 = DAT_00e242;
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_1 + 0x56U & 0x3fff) + 0xf0000) = 0;
  }
  else {
    bVar4 = DAT_00e242;
    uVar6 = lib_add_u16_s16_sat_u16((ushort)bVar4 << 7,sVar2 >> 1);
    bVar4 = DAT_00e242;
    uVar5 = lib_div_shl8_sat_u8((ushort)bVar4 << 6,uVar6);
    *(undefined1 *)((uint3)(param_1 + 0x56U & 0x3fff) + 0xf0000) = uVar5;
  }
  uVar1 = param_1 + 0x56;
  uVar5 = lib_clamp_u8(*(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000),DAT_0f1b07,DAT_0f1b06);
  *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar5;
  uVar6 = DAT_00d004;
  uVar6 = lib_mul_u16_u8_shr7_sat(uVar6,*(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
  uVar1 = param_1 + 0x4e;
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar6;
  if (0x7fff < *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000)) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0c3afc  mov [-r0],r9
0c3afe  mov [-r0],r8
0c3b00  mov [-r0],r6
0c3b02  mov r8,r12
0c3b04  mov r9,0xc32a
0c3b08  ashr r9,#0x1
0c3b0a  movb RL4,0xe242
0c3b0e  cmpb RL4,#0x0
0c3b10  jmpr cc_NE,0x0c3b1a
0c3b12  movb RL5,#0x0
0c3b14  movb [r8+#0x56],RL5
0c3b18  jmpr cc_UC,0x0c3b36
0c3b1a  LAB_0c3b1a: movbz r12,0xe242
0c3b1e  shl r12,#0x7
0c3b20  mov r13,r9
0c3b22  calls 0x0984de
0c3b26  mov r13,r4
0c3b28  movbz r12,0xe242
0c3b2c  shl r12,#0x6
0c3b2e  calls 0x098842
0c3b32  movb [r8+#0x56],RL4
0c3b36  LAB_0c3b36: mov r6,r8
0c3b38  add r6,#0x56
0c3b3c  movb RL4,[r6]
0c3b3e  movbz r12,RL4
0c3b40  movbz r13,0x1b07
0c3b44  movbz r14,0x1b06
0c3b48  calls 0x098a74
0c3b4c  movb [r6],RL4
0c3b4e  mov r12,0xd004
0c3b52  movb RL4,[r6]
0c3b54  movbz r13,RL4
0c3b56  calls 0x098e08
0c3b5a  mov r6,r8
0c3b5c  add r6,#0x4e
0c3b60  mov [r6],r4
0c3b62  mov r4,[r6]
0c3b64  cmp r4,#0x7fff
0c3b68  jmpr cc_ULE,0x0c3b70
0c3b6a  mov r4,#0x7fff
0c3b6e  mov [r6],r4
0c3b70  LAB_0c3b70: mov r6,[r0+]
0c3b72  mov r8,[r0+]
0c3b74  mov r9,[r0+]
0c3b76  rets
*/
