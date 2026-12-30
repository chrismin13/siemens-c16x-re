// fuel_mass_calc @ 0c9a96  (440 bytes)

/* 10 ms (0d3c3a) & segment (0d3ca2, 440B): computes final cylinder fuel mass 0xD0FA/0xD100 from
   base stoich 0xD102, target lambda 0xD022, PI 0xCE2C, enrichment 0xD2C8/0xD29C, add LTFT 0xCE3A,
   wall-film v_fuel_tc_corr (0xD47C), EVAP 0xC98C, mult LTFT 0xCE46, and 12x16 trim map 0xFB472
   (flat 1.0000); uses crank mass 0xD106 during cranking */

void fuel_mass_calc(void)

{
  ushort uVar1;
  short sVar2;
  undefined1 uVar3;
  ushort uVar4;
  byte bVar5;
  byte bVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  short sVar12;
  
  uVar11 = v_eng_state_flags;
  if ((uVar11 & 0x8000) == 0) {
    uVar11 = v_eng_state_flags;
    if ((uVar11 & 0x200) == 0) {
      DAT_00d100 = 0;
      v_fuel_mass_final = 0;
    }
    else {
      uVar11 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar11 | 0x20;
      uVar7 = v_fuel_mass_crank;
      bVar5 = v_fuel_soak_fac;
      bVar6 = DAT_00e315;
      uVar7 = lib_mul_u16_shrn_sat(uVar7,(ushort)bVar5 * (ushort)bVar6,0xe);
      bVar5 = DAT_00e31c;
      uVar7 = lib_mul_u16_shr8_sat(uVar7,(ushort)bVar5 << 2);
      v_fuel_mass_final = uVar7;
      DAT_00d100 = uVar7;
    }
  }
  else {
    uVar11 = DAT_00fd74;
    if ((uVar11 & 0x80) == 0) {
      uVar7 = v_lam_target;
      uVar7 = lib_div_u32_u16_rnd_sat(0xff80,0x7f,uVar7);
      sVar12 = v_lam_pi_out;
      uVar8 = lib_add_u16_s16_sat_u16(uVar7,sVar12 >> 3);
      uVar7 = v_fuel_mass_base;
      uVar7 = lib_mul_u16_shrn_sat(uVar7,uVar8,0xd);
      uVar10 = v_fuel_warmup_fac;
      uVar11 = DAT_00d29c;
      uVar9 = lib_mul_u16_shrn_sat(uVar7,(uVar10 >> 1) + (uVar11 >> 1),0xd);
      DAT_00d0fc = uVar9;
      uVar1 = v_lam_ltft_add;
      uVar4 = v_fuel_tc_corr;
      uVar11 = uVar9 + uVar1 + uVar4;
      uVar10 = DAT_00c98c;
      sVar12 = uVar11 - uVar10;
      uVar11 = (((short)uVar1 >> 0xf) + (ushort)CARRY2(uVar9,uVar1) + ((short)uVar4 >> 0xf) +
               (ushort)CARRY2(uVar9 + uVar1,uVar4)) - (ushort)(uVar11 < uVar10);
      if (uVar11 == (sVar12 != -1) && sVar12 == -1 || (short)uVar11 < (short)(ushort)(sVar12 != -1))
      {
        if ((short)uVar11 < 0) {
          sVar12 = 0;
        }
      }
      else {
        sVar12 = -1;
      }
      sVar2 = v_lam_ltft_mult;
      uVar8 = lib_mul_u16_shr15_sat(sVar12,(sVar2 >> 1) + -0x8000);
      uVar7 = v_air_charge;
      lib_axis_set_a_u16(0x370,0x3d,uVar7);
      uVar7 = v_rpm_u16;
      lib_axis_set_b_u16(0x4e4,0x3d,uVar7);
      uVar7 = lib_split2d_u16(0x3472,0x3e);
      bVar5 = DAT_00e1ad;
      uVar7 = lib_add_sat_u16(uVar7,(ushort)bVar5 << 7);
      uVar7 = lib_mul_u16_shr15_sat(uVar8,uVar7);
      uVar3 = DAT_00d104;
      uVar8 = lib_add_sat_u16(0x80,uVar3);
      uVar7 = lib_mul_u16_shrn_sat(uVar7,uVar8,7);
      DAT_00d0fe = uVar7;
      uVar7 = DAT_0f1c04;
      if (DAT_0f2292 == '\0') {
        uVar7 = DAT_00d0fe;
      }
      uVar10 = lib_add_sat_u16(uVar7,DAT_0f1c02);
      uVar11 = v_mon_flags_fd52;
      if ((uVar11 & 0x20) == 0) {
        v_fuel_mass_final = uVar10;
      }
      else {
        uVar7 = v_fuel_mass_final;
        uVar8 = DAT_00e4d4;
        uVar11 = lib_sub_sat_u16(uVar7,uVar8);
        if (uVar10 < uVar11) {
          v_fuel_mass_final = uVar11;
        }
        else {
          uVar11 = v_mon_flags_fd52;
          v_mon_flags_fd52 = uVar11 & 0xffdf;
          v_fuel_mass_final = uVar10;
        }
      }
      uVar7 = v_fuel_mass_final;
      DAT_00d100 = uVar7;
    }
  }
  return;
}


/* ---- disassembly ----
0c9a96  mov [-r0],r9
0c9a98  mov [-r0],r8
0c9a9a  mov [-r0],r7
0c9a9c  sub r0,#0x4
0c9a9e  jb 0xfd30.0xf,0x0c9aa6
0c9aa2  jmpa cc_UC,0x0c9c06
0c9aa6  LAB_0c9aa6: jnb 0xfd74.0x7,0x0c9aae
0c9aaa  jmpa cc_UC,0x0c9c44
0c9aae  LAB_0c9aae: mov r12,#0xff80
0c9ab2  mov r13,#0x7f
0c9ab6  mov r14,0xd022
0c9aba  calls 0x09888e
0c9abe  mov r8,r4
0c9ac0  mov r12,r8
0c9ac2  mov r13,0xce2c
0c9ac6  ashr r13,#0x3
0c9ac8  calls 0x0984de
0c9acc  mov r8,r4
0c9ace  mov r12,0xd102
0c9ad2  mov r13,r8
0c9ad4  mov r14,#0xd
0c9ad6  calls 0x098cda
0c9ada  mov r8,r4
0c9adc  mov r12,r8
0c9ade  mov r13,0xd2c8
0c9ae2  shr r13,#0x1
0c9ae4  mov r4,0xd29c
0c9ae8  shr r4,#0x1
0c9aea  add r13,r4
0c9aec  mov r14,#0xd
0c9aee  calls 0x098cda
0c9af2  mov 0xd0fc,r4
0c9af6  mov r5,#0x0
0c9af8  mov r2,0xce3a
0c9afc  mov r3,r2
0c9afe  ashr r3,#0xf
0c9b00  add r4,r2
0c9b02  addc r5,r3
0c9b04  mov r3,0xd47c
0c9b08  mov r10,r3
0c9b0a  mov r11,r10
0c9b0c  ashr r11,#0xf
0c9b0e  add r4,r10
0c9b10  addc r5,r11
0c9b12  mov r1,0xc98c
0c9b16  mov r10,r1
0c9b18  mov r11,#0x0
0c9b1a  sub r4,r10
0c9b1c  subc r5,r11
0c9b1e  mov [r0],r4
0c9b20  mov [r0+#0x2],r5
0c9b24  sub r4,#0xffff
0c9b28  subc r5,#0x0
0c9b2a  jmpr cc_SLE,0x0c9b34
0c9b2c  jmpr cc_UC,0x0c9b2e
0c9b2e  LAB_0c9b2e: mov r8,#0xffff
0c9b32  jmpr cc_UC,0x0c9b48
0c9b34  LAB_0c9b34: mov r4,[r0]
0c9b36  mov r5,[r0+#0x2]
0c9b3a  sub r4,#0x0
0c9b3c  subc r5,#0x0
0c9b3e  jmpr cc_SGE,0x0c9b46
0c9b40  jmpr cc_UC,0x0c9b42
0c9b42  LAB_0c9b42: mov r8,#0x0
0c9b44  jmpr cc_UC,0x0c9b48
0c9b46  LAB_0c9b46: mov r8,[r0]
0c9b48  LAB_0c9b48: mov r12,r8
0c9b4a  mov r13,0xce46
0c9b4e  ashr r13,#0x1
0c9b50  add r13,#0x8000
0c9b54  calls 0x098c60
0c9b58  mov r8,r4
0c9b5a  mov r12,#0x370
0c9b5e  mov r13,#0x3d
0c9b62  mov r14,0xd046
0c9b66  calls 0x09749e
0c9b6a  mov r12,#0x4e4
0c9b6e  mov r13,#0x3d
0c9b72  mov r14,0xd198
0c9b76  calls 0x097440
0c9b7a  mov r12,#0x3472
0c9b7e  mov r13,#0x3e
0c9b82  calls 0x0974f2
0c9b86  mov r12,r4
0c9b88  movbz r13,0xe1ad
0c9b8c  shl r13,#0x7
0c9b8e  calls 0x09854e
0c9b92  mov r13,r4
0c9b94  mov r12,r8
0c9b96  calls 0x098c60
0c9b9a  mov r7,r4
0c9b9c  mov r12,#0x80
0c9ba0  movbz r13,0xd104
0c9ba4  calls 0x09854e
0c9ba8  mov r13,r4
0c9baa  mov r12,r7
0c9bac  mov r14,#0x7
0c9bae  calls 0x098cda
0c9bb2  mov 0xd0fe,r4
0c9bb6  movb RL4,0x2292
0c9bba  cmpb RL4,#0x0
0c9bbc  jmpr cc_EQ,0x0c9bc4
0c9bbe  mov r8,0x1c04
0c9bc2  jmpr cc_UC,0x0c9bc8
0c9bc4  LAB_0c9bc4: mov r8,0xd0fe
0c9bc8  LAB_0c9bc8: mov r12,r8
0c9bca  mov r13,0x1c02
0c9bce  calls 0x09854e
0c9bd2  mov r8,r4
0c9bd4  jnb 0xfd52.0x5,0x0c9bf8
0c9bd8  mov r12,0xd0fa
0c9bdc  mov r13,0xe4d4
0c9be0  calls 0x09909e
0c9be4  mov r9,r4
0c9be6  cmp r8,r9
0c9be8  jmpr cc_C,0x0c9bf2
0c9bea  bclr 0xfd52.0x5
0c9bec  mov 0xd0fa,r8
0c9bf0  jmpr cc_UC,0x0c9bfc
0c9bf2  LAB_0c9bf2: mov 0xd0fa,r9
0c9bf6  jmpr cc_UC,0x0c9bfc
0c9bf8  LAB_0c9bf8: mov 0xd0fa,r8
0c9bfc  LAB_0c9bfc: mov r4,0xd0fa
0c9c00  mov 0xd100,r4
0c9c04  jmpr cc_UC,0x0c9c44
0c9c06  LAB_0c9c06: jnb 0xfd30.0x9,0x0c9c3c
0c9c0a  bset 0xfd52.0x5
0c9c0c  mov r12,0xd106
0c9c10  movbz r13,0xe2ef
0c9c14  movbz r4,0xe315
0c9c18  mul r13,r4
0c9c1a  mov r13,0xfe0e
0c9c1e  mov r14,#0xe
0c9c20  calls 0x098cda
0c9c24  mov r7,r4
0c9c26  mov r12,r7
0c9c28  movbz r13,0xe31c
0c9c2c  shl r13,#0x2
0c9c2e  calls 0x098df0
0c9c32  mov 0xd0fa,r4
0c9c36  mov 0xd100,r4
0c9c3a  jmpr cc_UC,0x0c9c44
0c9c3c  LAB_0c9c3c: mov 0xd100,0xff1c
0c9c40  mov 0xd0fa,0xff1c
0c9c44  LAB_0c9c44: add r0,#0x4
0c9c46  mov r7,[r0+]
0c9c48  mov r8,[r0+]
0c9c4a  mov r9,[r0+]
0c9c4c  rets
*/
