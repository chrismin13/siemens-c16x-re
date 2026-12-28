// nvm_load_imm @ 0dcfb4  (1304 bytes)

/* immobiliser restore at boot. Reads the pairing from the newest slot (base 0xE76E, or 0xF68E even
   on id mismatch): three secret arrays 0xCCAD[16] (+0x00), 0xCC81[12] (+0x30), 0xCC8D[12] (+0x54),
   env id 0xCCEC (+0x78), 32-bit code 0xCCEE/0xCCF0 (+0x7E), flags 0xCCF2 (+0x90), release 0xCCA3
   (+0x9A), LCG seeds 0xCCF8/0xCCFC (+0x92/+0x96), state 0xCC9F/0xCC80/attempts 0xCCA0
   (+0x8C..+0x8E). Every value stored 3x as (v, v+1, v+2) and majority-voted (0x0dd016..); any vote
   failure forces 0xCCF2 bits and, if boot 0x3D00 != 0xFF, clears the immo DTCs (0b1e20) and resets
   state/attempts. Then burns one start bit (0de8c0) with the ADC off (0x0dd4a6). Called once from
   nvm_app_restore_all (0dcc36) */

void nvm_load_imm(ushort param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  short extraout_r1;
  short sVar4;
  short sVar5;
  char cVar6;
  byte bVar7;
  ushort extraout_r10;
  short extraout_r10_00;
  ushort extraout_r10_01;
  ushort extraout_r10_02;
  ushort extraout_r10_03;
  ushort extraout_r10_04;
  short extraout_r11;
  short extraout_r11_00;
  short extraout_r11_01;
  short extraout_r11_02;
  short extraout_r11_03;
  short extraout_r11_04;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  
  uVar8 = v_nvm_blk_base;
  uVar9 = v_nvm_blk_base_hi;
  if ((v_nvm_flags & 0x10) == 0) {
    DAT_00cca2 = 0xff;
    param_1 = param_1 | 0x8000;
  }
  else {
    if ((v_nvm_flags & 0x40) != 0) {
      uVar8 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar9 = v_nvm_slot_page >> 2;
    }
    DAT_00cca2 = *(undefined1 *)
                  ((uint3)(uVar8 + 0x8a) + (uint3)(uVar9 + (0xff75 < uVar8)) * 0x10000);
    param_1 = 0;
  }
  iVar3 = CONCAT22(uVar9,uVar8);
  DAT_00ccf2 = *(ushort *)(uVar8 + 0x90) | 3;
  uVar10 = 0;
  do {
    iVar2 = (uint)uVar10 * 3 + iVar3;
    cVar6 = *(char *)((uint3)(ushort)iVar2 + (uint3)(ushort)((uint)iVar2 >> 0x10) * 0x10000);
    cVar1 = *(char *)((uint3)(ushort)(iVar2 + 1) +
                     (uint3)(ushort)((uint)(iVar2 + 1) >> 0x10) * 0x10000) + -1;
    if (((cVar1 != cVar6) ||
        ((char)(*(char *)((uint3)(ushort)(iVar2 + 2) +
                         (uint3)(ushort)((uint)(iVar2 + 2) >> 0x10) * 0x10000) + -2) != cVar6)) &&
       (param_1 = param_1 | 0x8000, cVar1 != cVar6)) {
      cVar6 = *(char *)((uint3)(ushort)(iVar2 + 2) +
                       (uint3)(ushort)((uint)(iVar2 + 2) >> 0x10) * 0x10000) + -2;
    }
    if (cVar6 != -1) {
      DAT_00ccf2 = DAT_00ccf2 & 0xfffe;
    }
    (&DAT_00ccad)[uVar10] = cVar6;
    uVar10 = uVar10 + 1;
  } while (uVar10 < 0x10);
  uVar10 = 0;
  do {
    iVar2 = (uint)uVar10 * 3 + CONCAT22(uVar9 + (0xffcf < uVar8),uVar8 + 0x30);
    cVar6 = *(char *)((uint3)(ushort)iVar2 + (uint3)(ushort)((uint)iVar2 >> 0x10) * 0x10000);
    iVar2 = (uint)uVar10 * 3 + iVar3;
    cVar1 = *(char *)((uint3)(ushort)(iVar2 + 0x31) +
                     (uint3)(ushort)((uint)(iVar2 + 0x31) >> 0x10) * 0x10000) + -1;
    if (((cVar1 != cVar6) ||
        ((char)(*(char *)((uint3)(ushort)(iVar2 + 0x32) +
                         (uint3)(ushort)((uint)(iVar2 + 0x32) >> 0x10) * 0x10000) + -2) != cVar6))
       && (param_1 = param_1 | 0x8000, cVar1 != cVar6)) {
      cVar6 = *(char *)((uint3)(ushort)(iVar2 + 0x32) +
                       (uint3)(ushort)((uint)(iVar2 + 0x32) >> 0x10) * 0x10000) + -2;
    }
    if (cVar6 != -1) {
      DAT_00ccf2 = DAT_00ccf2 & 0xfffe;
    }
    (&DAT_00cc81)[uVar10] = cVar6;
    uVar10 = uVar10 + 1;
  } while (uVar10 < 0xc);
  uVar10 = 0;
  do {
    iVar2 = (uint)uVar10 * 3 + CONCAT22(uVar9 + (0xffab < uVar8),uVar8 + 0x54);
    cVar6 = *(char *)((uint3)(ushort)iVar2 + (uint3)(ushort)((uint)iVar2 >> 0x10) * 0x10000);
    iVar2 = (uint)uVar10 * 3 + iVar3;
    cVar1 = *(char *)((uint3)(ushort)(iVar2 + 0x55) +
                     (uint3)(ushort)((uint)(iVar2 + 0x55) >> 0x10) * 0x10000) + -1;
    if (((cVar1 != cVar6) ||
        ((char)(*(char *)((uint3)(ushort)(iVar2 + 0x56) +
                         (uint3)(ushort)((uint)(iVar2 + 0x56) >> 0x10) * 0x10000) + -2) != cVar6))
       && (param_1 = param_1 | 0x8000, cVar1 != cVar6)) {
      cVar6 = *(char *)((uint3)(ushort)(iVar2 + 0x56) +
                       (uint3)(ushort)((uint)(iVar2 + 0x56) >> 0x10) * 0x10000) + -2;
    }
    if (cVar6 != -1) {
      DAT_00ccf2 = DAT_00ccf2 & 0xfffe;
    }
    (&DAT_00cc8d)[uVar10] = cVar6;
    uVar10 = uVar10 + 1;
  } while (uVar10 < 0xc);
  lib_ldl_far();
  DAT_00ccee = extraout_r10;
  DAT_00ccf0 = extraout_r11;
  lib_ldl_far();
  uVar10 = extraout_r10_00 - 1;
  sVar4 = extraout_r11_00 - (ushort)(extraout_r10_00 == 0);
  if ((sVar4 - DAT_00ccf0 != (ushort)(uVar10 < DAT_00ccee) || uVar10 != DAT_00ccee) ||
     (lib_ldl_far(), sVar4 = extraout_r1,
     (extraout_r11_01 - (ushort)(extraout_r10_01 < 2)) - DAT_00ccf0 !=
     (ushort)(extraout_r10_01 - 2 < DAT_00ccee) || extraout_r10_01 - 2 != DAT_00ccee)) {
    param_1 = param_1 | 0x8000;
    if (sVar4 - DAT_00ccf0 != (ushort)(uVar10 < DAT_00ccee) || uVar10 - DAT_00ccee != 0) {
      lib_ldl_far(uVar10 - DAT_00ccee);
      DAT_00ccee = extraout_r10_02 - 2;
      DAT_00ccf0 = extraout_r11_02 - (ushort)(extraout_r10_02 < 2);
    }
  }
  if (DAT_00ccf0 + 1U != (ushort)(DAT_00ccee != 0xffff) || DAT_00ccee != 0xffff) {
    DAT_00ccf2 = DAT_00ccf2 & 0xfffc;
  }
  DAT_00cca1 = *(undefined1 *)((uint3)(uVar8 + 0x8b) + (uint3)(uVar9 + (0xff74 < uVar8)) * 0x10000);
  DAT_00ccec = *(short *)(uVar8 + 0x78);
  sVar4 = *(short *)((uint3)(uVar8 + 0x7a) + (uint3)(uVar9 + (0xff85 < uVar8)) * 0x10000) + -1;
  if (((sVar4 != DAT_00ccec) || (*(short *)(uVar8 + 0x7c) + -2 != DAT_00ccec)) &&
     (param_1 = param_1 | 0x8000, sVar4 != DAT_00ccec)) {
    DAT_00ccec = *(short *)(uVar8 + 0x7c) + -2;
  }
  if (DAT_00ccec != -1) {
    DAT_00ccf2 = DAT_00ccf2 & 0xfffe;
  }
  DAT_00cca3 = *(byte *)((uint3)(uVar8 + 0x9a) + (uint3)(uVar9 + (0xff65 < uVar8)) * 0x10000);
  bVar7 = *(char *)((uint3)(uVar8 + 0x9b) + (uint3)(uVar9 + (0xff64 < uVar8)) * 0x10000) - 1;
  if (((bVar7 != DAT_00cca3) ||
      ((byte)(*(char *)((uint3)(uVar8 + 0x9c) + (uint3)(uVar9 + (0xff63 < uVar8)) * 0x10000) - 2U)
       != DAT_00cca3)) && (param_1 = param_1 | 0x8000, bVar7 != DAT_00cca3)) {
    DAT_00cca3 = *(char *)((uint3)(uVar8 + 0x9c) + (uint3)(uVar9 + (0xff63 < uVar8)) * 0x10000) - 2;
  }
  if ((byte)~*(byte *)((uint3)(uVar8 + 0x9d) + (uint3)(uVar9 + (0xff62 < uVar8)) * 0x10000) !=
      DAT_00cca3) {
    param_1 = param_1 | 0x8000;
    DAT_00cca3 = 0;
  }
  lib_ldl_far();
  v_imm_lcg1 = extraout_r10_03;
  DAT_00ccfa = extraout_r11_03;
  lib_ldl_far();
  v_imm_state = *(byte *)((uint3)(uVar8 + 0x8d) + (uint3)(uVar9 + (0xff72 < uVar8)) * 0x10000);
  DAT_00cc80 = *(char *)((uint3)(uVar8 + 0x8c) + (uint3)(uVar9 + (0xff73 < uVar8)) * 0x10000);
  v_imm_attempts = *(byte *)((uint3)(uVar8 + 0x8e) + (uint3)(uVar9 + (0xff71 < uVar8)) * 0x10000);
  bVar7 = 0;
  v_imm_start_cnt = 0;
  do {
    sVar4 = *(short *)((uint3)(uVar8 + 0x7d4 + (ushort)bVar7 * 2) +
                      (uint3)(uVar9 + (0xf82b < uVar8) +
                             (ushort)CARRY2(uVar8 + 0x7d4,(ushort)bVar7 * 2)) * 0x10000);
    sVar5 = 0;
    if (sVar4 != 0) {
      sVar5 = LZCOUNT(sVar4);
    }
    uVar10 = (ushort)v_imm_start_cnt;
    v_imm_start_cnt = (byte)(uVar10 + sVar5);
    bVar7 = bVar7 + 1;
  } while (bVar7 < 0xe);
  v_imm_start_cnt_ok = 'U';
  if (0xc9 < (uVar10 + sVar5 & 0xff)) {
    v_imm_start_cnt_ok = '\0';
    v_imm_start_cnt = 0;
  }
  v_imm_lcg2 = extraout_r10_04;
  DAT_00ccfe = extraout_r11_04;
  if ((param_1 & 0x8000) != 0) {
    if (DAT_003d00 != -1) {
      imm_diag_clear_immo_dtcs();
    }
    if (DAT_00ccfa == 0 && v_imm_lcg1 == 0) {
      v_imm_lcg1 = (ushort)DAT_00ccb1;
      DAT_00ccfa = 0;
    }
    if (DAT_00ccfe == 0 && v_imm_lcg2 == 0) {
      v_imm_lcg2 = (ushort)DAT_00ccb5;
      DAT_00ccfe = 0;
    }
    if (9 < (v_imm_attempts & 0xf)) {
      v_imm_attempts = 10;
    }
    if (DAT_00cc80 != -1) {
      DAT_00cc80 = '\0';
    }
    v_imm_start_cnt_ok = '\0';
    v_imm_start_cnt = 0;
    if ((0x32 < v_imm_state) || (DAT_00cc80 != -1)) {
      v_imm_state = 0;
    }
    DAT_00ccf2 = 0;
  }
  if (v_imm_start_cnt_ok == 'U') {
    if ((((v_imm_start_cnt < 0xc9) && ((DAT_00f3a0 & 1) == 0)) && (v_rstcnt_mon == '\0')) &&
       (v_imm_start_cnt = v_imm_start_cnt + 1, DAT_003d00 != -1)) {
      v_flash_unlock_keys = 0x65;
      DAT_00f3b7 = 0xac;
      DAT_00f3b8 = 0xca;
      DAT_00f3b9 = 0x35;
      PSW = PSW & 0xf7ff;
      io_adc_stop();
      nvm_imm_start_bit();
      sys_hw_resume();
      DAT_00f3b9 = 0;
      DAT_00f3b8 = 0;
      DAT_00f3b7 = 0;
      v_flash_unlock_keys = 0;
    }
  }
  else {
    v_imm_start_cnt_ok = 'U';
  }
  return;
}


/* ---- disassembly ----
0dcfb4  mov [-r0],r6
0dcfb6  jnb 0xfd84.0x4,0x0dcfee
0dcfba  jnb 0xfd84.0x6,0x0dcfd0
0dcfbe  mov r13,0xf68e
0dcfc2  mov r14,0xf690
0dcfc6  mov r12,r14
0dcfc8  shl r12,#0xe
0dcfca  or r13,r12
0dcfcc  shr r14,#0x2
0dcfce  jmpr cc_UC,0x0dcfd8
0dcfd0  LAB_0dcfd0: mov r13,0xe76e
0dcfd4  mov r14,0xe770
0dcfd8  LAB_0dcfd8: mov r6,r13
0dcfda  mov r12,r14
0dcfdc  add r6,#0x8a
0dcfe0  addc r12,#0x0
0dcfe2  exts r12, #0x1
0dcfe4  movb RL6,[r6]
0dcfe6  movb 0xcca2,RL6
0dcfea  bclr r12.0xf
0dcfec  jmpr cc_UC,0x0dcffc
0dcfee  LAB_0dcfee: mov r13,0xe76e
0dcff2  mov r14,0xe770
0dcff6  movb 0xcca2,0xff1e
0dcffa  bset r12.0xf
0dcffc  LAB_0dcffc: mov r6,r13
0dcffe  mov r15,r14
0dd000  add r6,#0x90
0dd004  addc r15,#0x0
0dd006  exts r15, #0x1
0dd008  mov r6,[r6]
0dd00a  mov 0xccf2,r6
0dd00e  mov r15,#0x3
0dd010  or 0xccf2,r15
0dd014  mov r15,#0x0
0dd016  LAB_0dd016: mov r1,r15
0dd018  mov r3,#0x3
0dd01a  mulu r1,r3
0dd01c  mov r2,0xfe0c
0dd020  mov r1,0xfe0e
0dd024  mov r4,r1
0dd026  mov r5,r2
0dd028  mov r1,r13
0dd02a  mov r2,r14
0dd02c  add r1,r4
0dd02e  addc r2,r5
0dd030  exts r2, #0x1
0dd032  movb RL6,[r1]
0dd034  mov r10,r1
0dd036  mov r11,r2
0dd038  add r10,#0x1
0dd03a  addc r11,#0x0
0dd03c  exts r11, #0x1
0dd03e  movb RL3,[r10]
0dd040  subb RL3,#0x1
0dd042  cmpb RL3,RL6
0dd044  jmpr cc_NE,0x0dd058
0dd046  mov r10,r1
0dd048  mov r11,r2
0dd04a  add r10,#0x2
0dd04c  addc r11,#0x0
0dd04e  exts r11, #0x1
0dd050  movb RL4,[r10]
0dd052  subb RL4,#0x2
0dd054  cmpb RL4,RL6
0dd056  jmpr cc_EQ,0x0dd068
0dd058  LAB_0dd058: bset r12.0xf
0dd05a  cmpb RL3,RL6
0dd05c  jmpr cc_EQ,0x0dd068
0dd05e  add r1,#0x2
0dd060  addc r2,#0x0
0dd062  exts r2, #0x1
0dd064  movb RL6,[r1]
0dd066  subb RL6,#0x2
0dd068  LAB_0dd068: cmpb RL6,#0xff
0dd06c  jmpr cc_EQ,0x0dd076
0dd06e  mov r1,#0xfffe
0dd072  and 0xccf2,r1
0dd076  LAB_0dd076: movb [r15+#0xccad],RL6
0dd07a  add r15,#0x1
0dd07c  cmp r15,#0x10
0dd080  jmpr cc_C,0x0dd016
0dd082  mov r15,#0x0
0dd084  LAB_0dd084: mov r3,r13
0dd086  mov r4,r14
0dd088  add r3,#0x30
0dd08c  addc r4,#0x0
0dd08e  mov r1,r15
0dd090  mov r5,#0x3
0dd092  mulu r1,r5
0dd094  mov r2,0xfe0c
0dd098  mov r1,0xfe0e
0dd09c  add r3,r1
0dd09e  addc r4,r2
0dd0a0  exts r4, #0x1
0dd0a2  movb RL6,[r3]
0dd0a4  mov r3,r1
0dd0a6  mov r4,r2
0dd0a8  mov r1,r13
0dd0aa  mov r2,r14
0dd0ac  add r1,r3
0dd0ae  addc r2,r4
0dd0b0  mov r10,r1
0dd0b2  mov r11,r2
0dd0b4  add r10,#0x31
0dd0b8  addc r11,#0x0
0dd0ba  exts r11, #0x1
0dd0bc  movb RL3,[r10]
0dd0be  subb RL3,#0x1
0dd0c0  cmpb RL3,RL6
0dd0c2  jmpr cc_NE,0x0dd0d8
0dd0c4  mov r10,r1
0dd0c6  mov r11,r2
0dd0c8  add r10,#0x32
0dd0cc  addc r11,#0x0
0dd0ce  exts r11, #0x1
0dd0d0  movb RL4,[r10]
0dd0d2  subb RL4,#0x2
0dd0d4  cmpb RL4,RL6
0dd0d6  jmpr cc_EQ,0x0dd0ea
0dd0d8  LAB_0dd0d8: bset r12.0xf
0dd0da  cmpb RL3,RL6
0dd0dc  jmpr cc_EQ,0x0dd0ea
0dd0de  add r1,#0x32
0dd0e2  addc r2,#0x0
0dd0e4  exts r2, #0x1
0dd0e6  movb RL6,[r1]
0dd0e8  subb RL6,#0x2
0dd0ea  LAB_0dd0ea: cmpb RL6,#0xff
0dd0ee  jmpr cc_EQ,0x0dd0f8
0dd0f0  mov r1,#0xfffe
0dd0f4  and 0xccf2,r1
0dd0f8  LAB_0dd0f8: movb [r15+#0xcc81],RL6
0dd0fc  add r15,#0x1
0dd0fe  cmp r15,#0xc
0dd102  jmpr cc_C,0x0dd084
0dd104  mov r15,#0x0
0dd106  LAB_0dd106: mov r3,r13
0dd108  mov r4,r14
0dd10a  add r3,#0x54
0dd10e  addc r4,#0x0
0dd110  mov r1,r15
0dd112  mov r5,#0x3
0dd114  mulu r1,r5
0dd116  mov r2,0xfe0c
0dd11a  mov r1,0xfe0e
0dd11e  add r3,r1
0dd120  addc r4,r2
0dd122  exts r4, #0x1
0dd124  movb RL6,[r3]
0dd126  mov r3,r1
0dd128  mov r4,r2
0dd12a  mov r1,r13
0dd12c  mov r2,r14
0dd12e  add r1,r3
0dd130  addc r2,r4
0dd132  mov r10,r1
0dd134  mov r11,r2
0dd136  add r10,#0x55
0dd13a  addc r11,#0x0
0dd13c  exts r11, #0x1
0dd13e  movb RL3,[r10]
0dd140  subb RL3,#0x1
0dd142  cmpb RL3,RL6
0dd144  jmpr cc_NE,0x0dd15a
0dd146  mov r10,r1
0dd148  mov r11,r2
0dd14a  add r10,#0x56
0dd14e  addc r11,#0x0
0dd150  exts r11, #0x1
0dd152  movb RL4,[r10]
0dd154  subb RL4,#0x2
0dd156  cmpb RL4,RL6
0dd158  jmpr cc_EQ,0x0dd16c
0dd15a  LAB_0dd15a: bset r12.0xf
0dd15c  cmpb RL3,RL6
0dd15e  jmpr cc_EQ,0x0dd16c
0dd160  add r1,#0x56
0dd164  addc r2,#0x0
0dd166  exts r2, #0x1
0dd168  movb RL6,[r1]
0dd16a  subb RL6,#0x2
0dd16c  LAB_0dd16c: cmpb RL6,#0xff
0dd170  jmpr cc_EQ,0x0dd17a
0dd172  mov r1,#0xfffe
0dd176  and 0xccf2,r1
0dd17a  LAB_0dd17a: movb [r15+#0xcc8d],RL6
0dd17e  add r15,#0x1
0dd180  cmp r15,#0xc
0dd184  jmpr cc_C,0x0dd106
0dd186  mov r4,r13
0dd188  mov r5,r14
0dd18a  add r4,#0x7e
0dd18e  addc r5,#0x0
0dd190  calls 0x0dff00
0dd194  mov 0xccee,r10
0dd198  mov 0xccf0,r11
0dd19c  mov r4,r13
0dd19e  mov r5,r14
0dd1a0  add r4,#0x82
0dd1a4  addc r5,#0x0
0dd1a6  calls 0x0dff00
0dd1aa  mov r15,r10
0dd1ac  mov r1,r11
0dd1ae  sub r15,#0x1
0dd1b0  subc r1,#0x0
0dd1b2  mov r6,r15
0dd1b4  mov r2,r1
0dd1b6  sub r6,0xccee
0dd1ba  subc r2,0xccf0
0dd1be  jmpr cc_NE,0x0dd1dc
0dd1c0  mov r4,r13
0dd1c2  mov r5,r14
0dd1c4  add r4,#0x86
0dd1c8  addc r5,#0x0
0dd1ca  calls 0x0dff00
0dd1ce  sub r10,#0x2
0dd1d0  subc r11,#0x0
0dd1d2  sub r10,0xccee
0dd1d6  subc r11,0xccf0
0dd1da  jmpr cc_EQ,0x0dd202
0dd1dc  LAB_0dd1dc: bset r12.0xf
0dd1de  sub r15,0xccee
0dd1e2  subc r1,0xccf0
0dd1e6  jmpr cc_EQ,0x0dd202
0dd1e8  mov r4,r13
0dd1ea  mov r5,r14
0dd1ec  add r4,#0x86
0dd1f0  addc r5,#0x0
0dd1f2  calls 0x0dff00
0dd1f6  sub r10,#0x2
0dd1f8  subc r11,#0x0
0dd1fa  mov 0xccee,r10
0dd1fe  mov 0xccf0,r11
0dd202  LAB_0dd202: mov r6,0xccee
0dd206  mov r15,0xccf0
0dd20a  sub r6,#0xffff
0dd20e  subc r15,#0xffff
0dd212  jmpr cc_EQ,0x0dd21c
0dd214  mov r6,#0xfffc
0dd218  and 0xccf2,r6
0dd21c  LAB_0dd21c: mov r6,r13
0dd21e  mov r15,r14
0dd220  add r6,#0x8b
0dd224  addc r15,#0x0
0dd226  exts r15, #0x1
0dd228  movb RL6,[r6]
0dd22a  movb 0xcca1,RL6
0dd22e  mov r15,r13
0dd230  mov r1,r14
0dd232  add r15,#0x78
0dd236  addc r1,#0x0
0dd238  exts r1, #0x1
0dd23a  mov r15,[r15]
0dd23c  mov 0xccec,r15
0dd240  mov r1,r13
0dd242  mov r2,r14
0dd244  add r1,#0x7a
0dd248  addc r2,#0x0
0dd24a  exts r2, #0x1
0dd24c  mov r15,[r1]
0dd24e  sub r15,#0x1
0dd250  cmp r15,0xccec
0dd254  jmpr cc_NE,0x0dd26c
0dd256  mov r1,r13
0dd258  mov r2,r14
0dd25a  add r1,#0x7c
0dd25e  addc r2,#0x0
0dd260  exts r2, #0x1
0dd262  mov r1,[r1]
0dd264  sub r1,#0x2
0dd266  cmp r1,0xccec
0dd26a  jmpr cc_EQ,0x0dd288
0dd26c  LAB_0dd26c: bset r12.0xf
0dd26e  cmp r15,0xccec
0dd272  jmpr cc_EQ,0x0dd288
0dd274  mov r6,r13
0dd276  mov r15,r14
0dd278  add r6,#0x7c
0dd27c  addc r15,#0x0
0dd27e  exts r15, #0x1
0dd280  mov r6,[r6]
0dd282  sub r6,#0x2
0dd284  mov 0xccec,r6
0dd288  LAB_0dd288: mov r6,0xccec
0dd28c  cmp r6,#0xffff
0dd290  jmpr cc_EQ,0x0dd29a
0dd292  mov r15,#0xfffe
0dd296  and 0xccf2,r15
0dd29a  LAB_0dd29a: mov r6,r13
0dd29c  mov r15,r14
0dd29e  add r6,#0x9a
0dd2a2  addc r15,#0x0
0dd2a4  exts r15, #0x1
0dd2a6  movb RL6,[r6]
0dd2a8  movb 0xcca3,RL6
0dd2ac  mov r15,r13
0dd2ae  mov r1,r14
0dd2b0  add r15,#0x9b
0dd2b4  addc r1,#0x0
0dd2b6  exts r1, #0x1
0dd2b8  movb RL1,[r15]
0dd2ba  subb RL1,#0x1
0dd2bc  cmpb RL1,0xcca3
0dd2c0  jmpr cc_NE,0x0dd2d8
0dd2c2  mov r15,r13
0dd2c4  mov r2,r14
0dd2c6  add r15,#0x9c
0dd2ca  addc r2,#0x0
0dd2cc  exts r2, #0x1
0dd2ce  movb RL2,[r15]
0dd2d0  subb RL2,#0x2
0dd2d2  cmpb RL2,0xcca3
0dd2d6  jmpr cc_EQ,0x0dd2f4
0dd2d8  LAB_0dd2d8: bset r12.0xf
0dd2da  cmpb RL1,0xcca3
0dd2de  jmpr cc_EQ,0x0dd2f4
0dd2e0  mov r6,r13
0dd2e2  mov r15,r14
0dd2e4  add r6,#0x9c
0dd2e8  addc r15,#0x0
0dd2ea  exts r15, #0x1
0dd2ec  movb RL6,[r6]
0dd2ee  subb RL6,#0x2
0dd2f0  movb 0xcca3,RL6
0dd2f4  LAB_0dd2f4: mov r6,r13
0dd2f6  mov r15,r14
0dd2f8  add r6,#0x9d
0dd2fc  addc r15,#0x0
0dd2fe  exts r15, #0x1
0dd300  movb RL6,[r6]
0dd302  cplb RL6
0dd304  cmpb RL6,0xcca3
0dd308  jmpr cc_EQ,0x0dd310
0dd30a  bset r12.0xf
0dd30c  movb 0xcca3,0xff1c
0dd310  LAB_0dd310: mov r4,r13
0dd312  mov r5,r14
0dd314  add r4,#0x92
0dd318  addc r5,#0x0
0dd31a  calls 0x0dff00
0dd31e  mov 0xccf8,r10
0dd322  mov 0xccfa,r11
0dd326  mov r4,r13
0dd328  mov r5,r14
0dd32a  add r4,#0x96
0dd32e  addc r5,#0x0
0dd330  calls 0x0dff00
0dd334  mov 0xccfc,r10
0dd338  mov 0xccfe,r11
0dd33c  mov r6,r13
0dd33e  mov r15,r14
0dd340  add r6,#0x8d
0dd344  addc r15,#0x0
0dd346  exts r15, #0x1
0dd348  movb RL6,[r6]
0dd34a  movb 0xcc9f,RL6
0dd34e  mov r15,r13
0dd350  mov r1,r14
0dd352  add r15,#0x8c
0dd356  addc r1,#0x0
0dd358  exts r1, #0x1
0dd35a  movb RL1,[r15]
0dd35c  movb 0xcc80,RL1
0dd360  mov r15,r13
0dd362  mov r2,r14
0dd364  add r15,#0x8e
0dd368  addc r2,#0x0
0dd36a  exts r2, #0x1
0dd36c  movb RL2,[r15]
0dd36e  movb 0xcca0,RL2
0dd372  movb RL6,#0x0
0dd374  movb 0xcc99,0xff1c
0dd378  LAB_0dd378: mov r1,r13
0dd37a  mov r2,r14
0dd37c  add r1,#0x7d4
0dd380  addc r2,#0x0
0dd382  movbz r3,RL6
0dd384  shl r3,#0x1
0dd386  mov r4,r3
0dd388  ashr r4,#0xf
0dd38a  add r1,r3
0dd38c  addc r2,r4
0dd38e  exts r2, #0x1
0dd390  mov r15,[r1]
0dd392  prior r1,r15
0dd394  movbz r15,0xcc99
0dd398  add r15,r1
0dd39a  mov r1,r15
0dd39c  movb 0xcc99,RL1
0dd3a0  addb RL6,#0x1
0dd3a2  cmpb RL6,#0xe
0dd3a6  jmpr cc_C,0x0dd378
0dd3a8  movb RL6,#0x55
0dd3ac  movb 0xcc9a,RL6
0dd3b0  movbz r13,RL1
0dd3b2  cmp r13,#0xc9
0dd3b6  jmpr cc_SLE,0x0dd3c0
0dd3b8  movb 0xcc9a,0xff1c
0dd3bc  movb 0xcc99,0xff1c
0dd3c0  LAB_0dd3c0: jnb r12.0xf,0x0dd44c
0dd3c4  extp 0x0, #0x1
0dd3c8  movb RL6,0x3d00
0dd3cc  cmpb RL6,#0xff
0dd3d0  jmpr cc_EQ,0x0dd3d6
0dd3d2  calls 0x0b1e20
0dd3d6  LAB_0dd3d6: mov r6,0xccfa
0dd3da  or r6,0xccf8
0dd3de  jmpr cc_NE,0x0dd3ee
0dd3e0  movbz r6,0xccb1
0dd3e4  mov r12,#0x0
0dd3e6  mov 0xccf8,r6
0dd3ea  mov 0xccfa,r12
0dd3ee  LAB_0dd3ee: mov r6,0xccfe
0dd3f2  or r6,0xccfc
0dd3f6  jmpr cc_NE,0x0dd406
0dd3f8  movbz r6,0xccb5
0dd3fc  mov r12,#0x0
0dd3fe  mov 0xccfc,r6
0dd402  mov 0xccfe,r12
0dd406  LAB_0dd406: movb RL6,0xcca0
0dd40a  and r6,#0xf
0dd40e  cmp r6,#0xa
0dd412  jmpr cc_SLT,0x0dd41a
0dd414  movb RL6,#0xa
0dd416  movb 0xcca0,RL6
0dd41a  LAB_0dd41a: movb RL6,0xcc80
0dd41e  cmpb RL6,#0xff
0dd422  jmpr cc_EQ,0x0dd428
0dd424  movb 0xcc80,0xff1c
0dd428  LAB_0dd428: movb 0xcc9a,0xff1c
0dd42c  movb 0xcc99,0xff1c
0dd430  movb RL6,0xcc9f
0dd434  cmpb RL6,#0x32
0dd438  jmpr cc_UGT,0x0dd444
0dd43a  movb RL1,0xcc80
0dd43e  cmpb RL1,#0xff
0dd442  jmpr cc_EQ,0x0dd448
0dd444  LAB_0dd444: movb 0xcc9f,0xff1c
0dd448  LAB_0dd448: mov 0xccf2,0xff1c
0dd44c  LAB_0dd44c: movb RL6,0xcc9a
0dd450  cmpb RL6,#0x55
0dd454  jmpr cc_NE,0x0dd4c0
0dd456  movbz r12,0xcc99
0dd45a  cmp r12,#0xc8
0dd45e  jmpr cc_SGT,0x0dd4c8
0dd460  mov r12,0xf3a0
0dd464  jb r12.0x0,0x0dd4c8
0dd468  movb RL1,0xe7e2
0dd46c  jmpr cc_NE,0x0dd4c8
0dd46e  subb 0xcc99,0xff1e
0dd472  extp 0x0, #0x1
0dd476  movb RL2,0x3d00
0dd47a  cmpb RL2,#0xff
0dd47e  jmpr cc_EQ,0x0dd4c8
0dd480  movb RL3,#0x65
0dd484  movb 0xf3b6,RL3
0dd488  movb RL4,#0xac
0dd48c  movb 0xf3b7,RL4
0dd490  movb RL5,#0xca
0dd494  movb 0xf3b8,RL5
0dd498  movb RL6,#0x35
0dd49c  movb 0xf3b9,RL6
0dd4a0  bclr 0xff10.0xb
0dd4a2  calls 0x094166
0dd4a6  calls 0x0de8c0
0dd4aa  calls 0x097ada
0dd4ae  movb 0xf3b9,0xff1c
0dd4b2  movb 0xf3b8,0xff1c
0dd4b6  movb 0xf3b7,0xff1c
0dd4ba  movb 0xf3b6,0xff1c
0dd4be  jmpr cc_UC,0x0dd4c8
0dd4c0  LAB_0dd4c0: movb RL6,#0x55
0dd4c4  movb 0xcc9a,RL6
0dd4c8  LAB_0dd4c8: mov r6,[r0+]
0dd4ca  rets
*/
