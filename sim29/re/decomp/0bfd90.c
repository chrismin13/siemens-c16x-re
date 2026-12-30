// knk_ic_gain_lookup @ 0bfd90  (178 bytes)

/* Looks up per-cyl 2D knock IC gain map (0xFA02C/0EC/1AC/26C, rpm×load) + NVM gain adapt
   0xE794[cyl], clamped <=0x3F -> 0xE232/0xF4FB */

void knk_ic_gain_lookup(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined2 uVar3;
  
  if (v_knk_cyl_idx == 0) {
    uVar3 = SUB32(&DAT_0f202c,0);
  }
  else if (v_knk_cyl_idx == 1) {
    uVar3 = SUB32(&DAT_0f20ec,0);
  }
  else if (v_knk_cyl_idx == 2) {
    uVar3 = SUB32(&DAT_0f21ac,0);
  }
  else if (v_knk_cyl_idx == 3) {
    uVar3 = SUB32(&c_ign_final_path_en,0);
  }
  else {
    uVar3 = SUB32(&DAT_0f202c,0);
  }
  uVar1 = v_rpm_u8;
  lib_axis_set_a_u8(0x12e1,0x3d,uVar1);
  uVar1 = v_air_load_u8;
  lib_axis_set_b_u8(0x1092,0x3d,uVar1);
  uVar1 = lib_split2d_u8(uVar3,0x3e);
  bVar2 = lib_add_u8_s8_sat_u8(uVar1,(short)(char)(&v_knk_ic_gain_adapt)[v_knk_cyl_idx]);
  if (0x3e < bVar2) {
    bVar2 = 0x3f;
  }
  (&v_knk_ic_gain_cyl)[v_knk_cyl_idx] = bVar2;
  bVar2 = DAT_00e203;
  v_knk_ic_gain_active = (&v_knk_ic_gain_cyl)[bVar2];
  return;
}


/* ---- disassembly ----
0bfd90  mov [-r0],r9
0bfd92  mov [-r0],r8
0bfd94  mov [-r0],r6
0bfd96  movb RL4,0xf429
0bfd9a  cmpb RL4,#0x0
0bfd9c  jmpr cc_EQ,0x0bfdac
0bfd9e  cmpb RL4,#0x1
0bfda0  jmpr cc_EQ,0x0bfdb6
0bfda2  cmpb RL4,#0x2
0bfda4  jmpr cc_EQ,0x0bfdc0
0bfda6  cmpb RL4,#0x3
0bfda8  jmpr cc_EQ,0x0bfdca
0bfdaa  jmpr cc_UC,0x0bfdd4
0bfdac  LAB_0bfdac: mov r8,#0x202c
0bfdb0  mov r9,#0x3e
0bfdb4  jmpr cc_UC,0x0bfddc
0bfdb6  LAB_0bfdb6: mov r8,#0x20ec
0bfdba  mov r9,#0x3e
0bfdbe  jmpr cc_UC,0x0bfddc
0bfdc0  LAB_0bfdc0: mov r8,#0x21ac
0bfdc4  mov r9,#0x3e
0bfdc8  jmpr cc_UC,0x0bfddc
0bfdca  LAB_0bfdca: mov r8,#0x226c
0bfdce  mov r9,#0x3e
0bfdd2  jmpr cc_UC,0x0bfddc
0bfdd4  LAB_0bfdd4: mov r8,#0x202c
0bfdd8  mov r9,#0x3e
0bfddc  LAB_0bfddc: mov r12,#0x12e1
0bfde0  mov r13,#0x3d
0bfde4  movbz r14,0xe2c0
0bfde8  calls 0x0973ea
0bfdec  mov r12,#0x1092
0bfdf0  mov r13,#0x3d
0bfdf4  movbz r14,0xe254
0bfdf8  calls 0x09738c
0bfdfc  mov r12,r8
0bfdfe  mov r13,r9
0bfe00  calls 0x097624
0bfe04  movbz r12,RL4
0bfe06  movbz r4,0xf429
0bfe0a  movb RL5,[r4+#0xe794]
0bfe0e  movbs r13,RL5
0bfe10  calls 0x098516
0bfe14  movb RL6,RL4
0bfe16  cmpb RL6,#0x3f
0bfe1a  jmpr cc_NC,0x0bfe22
0bfe1c  jmpr cc_UC,0x0bfe1e
0bfe1e  LAB_0bfe1e: movb RL4,RL6
0bfe20  jmpr cc_UC,0x0bfe26
0bfe22  LAB_0bfe22: movb RL4,#0x3f
0bfe26  LAB_0bfe26: movbz r5,0xf429
0bfe2a  movb [r5+#0xe232],RL4
0bfe2e  movbz r4,0xe203
0bfe32  movb RL5,[r4+#0xe232]
0bfe36  movb 0xf4fb,RL5
0bfe3a  mov r6,[r0+]
0bfe3c  mov r8,[r0+]
0bfe3e  mov r9,[r0+]
0bfe40  rets
*/
