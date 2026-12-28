// lam_ltft_adapt @ 0c2b8a  (1082 bytes)

/* task 0x26: cold-hold branch when coolant <= 0x703AB (80.25 C) scaling LTFT by
   0x77C60/0x77C79/0x751AD (all flat 255 = 1.0); warm learn branch updating idle additive (+0x1A) or
   4-cell multiplicative (+0x12..18) every 6/8 switch cycles; computes +0x1C/+0x1E/+0x20 and final
   factor +0x22 = clamp_u16(0x7FFF + ((+0x1C + +0x04) >> 1)) */

void lam_ltft_adapt(void)

{
  bool bVar1;
  short sVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  short sVar7;
  short unaff_r8;
  
  sVar2 = v_lam_obj_ptr;
  if ((v_obd_mon_inhibit & 0x800) != 0) {
    *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x1aU & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar2 + 0x10U & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar2 + 0x12U & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar2 + 0x14U & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar2 + 0x16U & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar2 + 0x18U & 0x3fff) + 0x70000) = 0;
  }
  if (((DAT_00fd82 & 0x8000) == 0) && (v_ect <= c_lam_ltft_cool_min)) {
    v_lam_oil_flags = v_lam_oil_flags | 2;
    v_lam_cl_flags = v_lam_cl_flags & 0xfffd;
    lib_axis_set_a_u8(0xd9e,0x1c,v_ect);
    lib_axis_set_b_u16(0x1380,0x1c,*(short *)((uint3)(sVar2 + 0x1aU & 0x3fff) + 0x70000) + -0x8000);
    uVar4 = lib_split2d_u8(0x3c60,0x1d);
    uVar6 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar2 + 0x1aU & 0x3fff) + 0x70000),uVar4);
    uVar6 = lib_clamp_s16(uVar6,c_lam_ltft_add_min,c_lam_ltft_add_max);
    *(undefined2 *)((uint3)(sVar2 + 0x3cU & 0x3fff) + 0x70000) = uVar6;
    lib_axis_set_a_u8(0xd9e,0x1c,v_ect);
    lib_axis_set_b_u16(0x1374,0x1c,*(short *)((uint3)(sVar2 + 0x10U & 0x3fff) + 0x70000) + -0x8000);
    uVar4 = lib_split2d_u8(0x3c79,0x1d);
    uVar6 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar2 + 0x10U & 0x3fff) + 0x70000),uVar4);
    uVar6 = lib_clamp_s16(uVar6,c_lam_ltft_mul_min,c_lam_ltft_mul_max);
    *(undefined2 *)((uint3)(sVar2 + 0x3eU & 0x3fff) + 0x70000) = uVar6;
  }
  else {
    v_lam_oil_flags = v_lam_oil_flags & 0xfffd;
    if ((v_lam_cl_flags & 1) == 0) {
      v_lam_cl_flags = v_lam_cl_flags & 0xfffd;
    }
    else if (((DAT_00fd82 & 0x8000) == 0) &&
            ((((c_lam_ltft_iat_max <= v_iat || (c_lam_ltft_en_load_max <= v_air_charge_pred)) ||
              ((v_mon_faults_c & 0x10) == 0)) ||
             ((((v_mon_faults_c & 0x20) == 0 || ((v_mon_faults_c & 8) != 0)) ||
              (((v_air_flags & 8) != 0 || ((v_obd_mon_inhibit & 0x400) != 0)))))))) {
      v_lam_cl_flags = v_lam_cl_flags & 0xcffd;
    }
    else {
      if ((v_eng_flags & 4) == 0) {
        if ((v_lam_cl_flags & 0x1000) == 0) {
          v_lam_cl_flags = v_lam_cl_flags | 2;
          *(undefined1 *)((uint3)(sVar2 + 0x29U & 0x3fff) + 0x70000) =
               *(undefined1 *)((uint3)(sVar2 + 0x24U & 0x3fff) + 0x70000);
          v_lam_cl_flags = v_lam_cl_flags & 0xdfff | 0x1000;
        }
        else if ((byte)(*(char *)((uint3)(sVar2 + 0x24U & 0x3fff) + 0x70000) -
                       *(char *)((uint3)(sVar2 + 0x29U & 0x3fff) + 0x70000)) < c_lam_ltft_pl_cycles)
        {
LAB_0c2c74:
          v_lam_cl_flags = v_lam_cl_flags & 0xf7ff | 2;
        }
        else {
          v_lam_cl_flags = v_lam_cl_flags & 0xefff | 0x802;
          unaff_r8 = (ushort)c_lam_ltft_pl_gain << 8;
        }
      }
      else if ((v_lam_cl_flags & 0x2000) == 0) {
        v_lam_cl_flags = v_lam_cl_flags | 2;
        *(undefined1 *)((uint3)(sVar2 + 0x29U & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(sVar2 + 0x24U & 0x3fff) + 0x70000);
        v_lam_cl_flags = v_lam_cl_flags & 0xefff | 0x2000;
      }
      else {
        if ((byte)(*(char *)((uint3)(sVar2 + 0x24U & 0x3fff) + 0x70000) -
                  *(char *)((uint3)(sVar2 + 0x29U & 0x3fff) + 0x70000)) < c_lam_ltft_idle_cycles)
        goto LAB_0c2c74;
        v_lam_cl_flags = v_lam_cl_flags & 0xdfff | 0x802;
        unaff_r8 = (ushort)c_lam_ltft_idle_gain << 8;
      }
      if ((v_lam_cl_flags & 0x800) != 0) {
        v_lam_cl_flags = v_lam_cl_flags & 0xf7ff;
        if ((v_rpm < c_lam_ltft_add_rpm) && (v_air_charge_pred < c_lam_ltft_add_load)) {
          uVar6 = lib_mul_s16_u16_shr16
                            (*(undefined2 *)((uint3)(sVar2 + 0x42U & 0x3fff) + 0x70000),v_fuel_base)
          ;
          uVar6 = lib_mul_s16_u16_shr16(uVar6,unaff_r8);
          lib_add_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x1aU & 0x3fff) + 0x70000),uVar6);
          uVar6 = lib_clamp_s16(c_lam_ltft_add_min,c_lam_ltft_add_max);
          *(undefined2 *)((uint3)(sVar2 + 0x1aU & 0x3fff) + 0x70000) = uVar6;
LAB_0c2df0:
          bVar1 = true;
        }
        else {
          if ((((v_rpm < c_lam_ltft_mul_rpm_hi) && (c_lam_ltft_mul_rpm_lo < v_rpm)) &&
              (v_air_charge_pred < c_lam_ltft_mul_load_hi)) &&
             (c_lam_ltft_mul_load_lo < v_air_charge_pred)) {
            lib_axis_set_a_u16(0x138c,0x1c,v_rpm);
            lib_axis_set_b_u16(0x139e,0x1c,v_air_charge_pred);
            bVar3 = lib_split2d_u8(0x1d6c,0x1d);
            if (c_lam_ltft_cell0_wt_min <= bVar3) {
              uVar6 = lib_mul_s16_u16_shr16
                                (*(undefined2 *)((uint3)(sVar2 + 0x42U & 0x3fff) + 0x70000),unaff_r8
                                );
              uVar6 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x12U & 0x3fff) + 0x70000),
                                      uVar6);
              uVar6 = lib_clamp_s16(uVar6,c_lam_ltft_mul_min,c_lam_ltft_mul_max);
              *(undefined2 *)((uint3)(sVar2 + 0x12U & 0x3fff) + 0x70000) = uVar6;
            }
            bVar3 = lib_split2d_u8(0x1dac,0x1d);
            if (c_lam_ltft_cell1_wt_min <= bVar3) {
              uVar6 = lib_mul_s16_u16_shr16
                                (*(undefined2 *)((uint3)(sVar2 + 0x42U & 0x3fff) + 0x70000),unaff_r8
                                );
              uVar6 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x14U & 0x3fff) + 0x70000),
                                      uVar6);
              uVar6 = lib_clamp_s16(uVar6,c_lam_ltft_mul_min,c_lam_ltft_mul_max);
              *(undefined2 *)((uint3)(sVar2 + 0x14U & 0x3fff) + 0x70000) = uVar6;
            }
            bVar3 = lib_split2d_u8(0x1dec,0x1d);
            if (c_lam_ltft_cell2_wt_min <= bVar3) {
              uVar6 = lib_mul_s16_u16_shr16
                                (*(undefined2 *)((uint3)(sVar2 + 0x42U & 0x3fff) + 0x70000),unaff_r8
                                );
              uVar6 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x16U & 0x3fff) + 0x70000),
                                      uVar6);
              uVar6 = lib_clamp_s16(uVar6,c_lam_ltft_mul_min,c_lam_ltft_mul_max);
              *(undefined2 *)((uint3)(sVar2 + 0x16U & 0x3fff) + 0x70000) = uVar6;
            }
            bVar3 = lib_split2d_u8(0x1d);
            if (c_lam_ltft_cell3_wt_min <= bVar3) {
              uVar6 = lib_mul_s16_u16_shr16
                                (*(undefined2 *)((uint3)(sVar2 + 0x42U & 0x3fff) + 0x70000),unaff_r8
                                );
              lib_add_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x18U & 0x3fff) + 0x70000),uVar6);
              uVar6 = lib_clamp_s16(c_lam_ltft_mul_min,c_lam_ltft_mul_max);
              *(undefined2 *)((uint3)(sVar2 + 0x18U & 0x3fff) + 0x70000) = uVar6;
            }
            goto LAB_0c2df0;
          }
          bVar1 = false;
        }
        if (bVar1) {
          uVar6 = lib_mul_s16_u16_shr16
                            (*(undefined2 *)((uint3)(sVar2 + 0x42U & 0x3fff) + 0x70000),unaff_r8);
          uVar5 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x40U & 0x3fff) + 0x70000),uVar6);
          *(undefined2 *)((uint3)(sVar2 + 0x40U & 0x3fff) + 0x70000) = uVar5;
          uVar5 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x42U & 0x3fff) + 0x70000),uVar6);
          *(undefined2 *)((uint3)(sVar2 + 0x42U & 0x3fff) + 0x70000) = uVar5;
          uVar6 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x44U & 0x3fff) + 0x70000),uVar6);
          *(undefined2 *)((uint3)(sVar2 + 0x44U & 0x3fff) + 0x70000) = uVar6;
        }
      }
    }
  }
  if ((v_lam_oil_flags & 2) == 0) {
    *(undefined2 *)((uint3)(sVar2 + 0x1cU & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(sVar2 + 0x10U & 0x3fff) + 0x70000);
    uVar4 = lib_split1d_step_u8(0x11ad,0x1d);
    uVar6 = lib_muldiv_u16_s16_u16_rnd_sat
                      (c_lam_ltft_add_rpm,*(undefined2 *)((uint3)(sVar2 + 0x1aU & 0x3fff) + 0x70000)
                       ,v_rpm);
    uVar6 = lib_mul_s16_u8_shr8(uVar6,uVar4);
    *(undefined2 *)((uint3)(sVar2 + 0x1eU & 0x3fff) + 0x70000) = uVar6;
  }
  else {
    *(undefined2 *)((uint3)(sVar2 + 0x1cU & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(sVar2 + 0x3eU & 0x3fff) + 0x70000);
    uVar4 = lib_split1d_step_u8(0x11ad,0x1d);
    uVar6 = lib_muldiv_u16_s16_u16_rnd_sat
                      (c_lam_ltft_add_rpm,*(undefined2 *)((uint3)(sVar2 + 0x3cU & 0x3fff) + 0x70000)
                       ,v_rpm);
    uVar6 = lib_mul_s16_u8_shr8(uVar6,uVar4);
    *(undefined2 *)((uint3)(sVar2 + 0x1eU & 0x3fff) + 0x70000) = uVar6;
  }
  uVar6 = lib_div_s16_u16_rnd_l
                    (*(undefined2 *)((uint3)(sVar2 + 0x1eU & 0x3fff) + 0x70000),v_fuel_base << 1);
  *(undefined2 *)((uint3)(sVar2 + 0x20U & 0x3fff) + 0x70000) = uVar6;
  if (((DAT_00fd7a & 0x200) != 0) ||
     (((v_eng_flags & 0x10) != 0 && (c_lam_overrun_lean_rpm < v_rpm32)))) {
    if (*(short *)((uint3)(sVar2 + 0x40U & 0x3fff) + 0x70000) < *(short *)(sVar2 + 4)) {
      *(undefined2 *)((uint3)(sVar2 + 0x40U & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)((ushort)(sVar2 + 4) & 0x3fff) + 0x70000);
      goto LAB_0c2f8c;
    }
  }
  *(undefined2 *)((uint3)(sVar2 + 4U & 0x3fff) + 0x70000) =
       *(undefined2 *)((uint3)(sVar2 + 0x40U & 0x3fff) + 0x70000);
LAB_0c2f8c:
  *(undefined2 *)((uint3)(sVar2 + 8U & 0x3fff) + 0x70000) =
       *(undefined2 *)((uint3)(sVar2 + 0x42U & 0x3fff) + 0x70000);
  *(undefined2 *)((uint3)(sVar2 + 10U & 0x3fff) + 0x70000) =
       *(undefined2 *)((uint3)(sVar2 + 0x44U & 0x3fff) + 0x70000);
  sVar7 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x1cU & 0x3fff) + 0x70000),
                          *(undefined2 *)((uint3)(sVar2 + 4U & 0x3fff) + 0x70000));
  uVar6 = lib_add_u16_s16_sat_u16(0x7fff,sVar7 / 2);
  *(undefined2 *)((uint3)(sVar2 + 0x22U & 0x3fff) + 0x70000) = uVar6;
  return;
}


/* ---- disassembly ----
0c2b8a  mov [-r0],r9
0c2b8c  mov [-r0],r8
0c2b8e  mov r9,0xf5ec
0c2b92  jnb 0xfd44.0xb,0x0c2bb0
0c2b96  mov r12,#0x0
0c2b98  mov [r9+#0x1a],r12
0c2b9c  mov [r9+#0x10],r12
0c2ba0  mov [r9+#0x12],r12
0c2ba4  mov [r9+#0x14],r12
0c2ba8  mov [r9+#0x16],r12
0c2bac  mov [r9+#0x18],r12
0c2bb0  LAB_0c2bb0: jb 0xfd82.0xf,0x0c2bc0
0c2bb4  movb RL1,0xcb55
0c2bb8  cmpb RL1,0x3ab
0c2bbc  jmpa cc_ULE,0x0c2e44
0c2bc0  LAB_0c2bc0: bclr 0xfd52.0x1
0c2bc2  jb 0xfdb6.0x0,0x0c2bca
0c2bc6  jmpa cc_UC,0x0c2e3e
0c2bca  LAB_0c2bca: jb 0xfd82.0xf,0x0c2c0e
0c2bce  movb RL1,0xcb4f
0c2bd2  cmpb RL1,0x3ac
0c2bd6  jmpa cc_NC,0x0c2e34
0c2bda  mov r12,0xd6de
0c2bde  cmp r12,0x7c4
0c2be2  jmpa cc_NC,0x0c2e34
0c2be6  jb 0xfd28.0x4,0x0c2bee
0c2bea  jmpa cc_UC,0x0c2e34
0c2bee  LAB_0c2bee: jb 0xfd28.0x5,0x0c2bf6
0c2bf2  jmpa cc_UC,0x0c2e34
0c2bf6  LAB_0c2bf6: jnb 0xfd28.0x3,0x0c2bfe
0c2bfa  jmpa cc_UC,0x0c2e34
0c2bfe  LAB_0c2bfe: jnb 0xfd54.0x3,0x0c2c06
0c2c02  jmpa cc_UC,0x0c2e34
0c2c06  LAB_0c2c06: jnb 0xfd44.0xa,0x0c2c0e
0c2c0a  jmpa cc_UC,0x0c2e34
0c2c0e  LAB_0c2c0e: bset 0xfdb6.0x1
0c2c10  jnb 0xfdbe.0x2,0x0c2c44
0c2c14  jb 0xfdb6.0xd,0x0c2c26
0c2c18  movb RL1,[r9+#0x24]
0c2c1c  movb [r9+#0x29],RL1
0c2c20  bset 0xfdb6.0xd
0c2c22  bclr 0xfdb6.0xc
0c2c24  jmpr cc_UC,0x0c2c76
0c2c26  LAB_0c2c26: movb RL1,[r9+#0x24]
0c2c2a  movb RL2,[r9+#0x29]
0c2c2e  subb RL1,RL2
0c2c30  movb RL2,0x1e3
0c2c34  cmpb RL1,RL2
0c2c36  jmpr cc_C,0x0c2c74
0c2c38  bclr 0xfdb6.0xd
0c2c3a  bset 0xfdb6.0xb
0c2c3c  movbz r8,0x3a6
0c2c40  shl r8,#0x8
0c2c42  jmpr cc_UC,0x0c2c76
0c2c44  LAB_0c2c44: jb 0xfdb6.0xc,0x0c2c56
0c2c48  movb RL1,[r9+#0x24]
0c2c4c  movb [r9+#0x29],RL1
0c2c50  bset 0xfdb6.0xc
0c2c52  bclr 0xfdb6.0xd
0c2c54  jmpr cc_UC,0x0c2c76
0c2c56  LAB_0c2c56: movb RL1,[r9+#0x24]
0c2c5a  movb RL2,[r9+#0x29]
0c2c5e  subb RL1,RL2
0c2c60  movb RL2,0x1e2
0c2c64  cmpb RL1,RL2
0c2c66  jmpr cc_C,0x0c2c74
0c2c68  bclr 0xfdb6.0xc
0c2c6a  bset 0xfdb6.0xb
0c2c6c  movbz r8,0x3a5
0c2c70  shl r8,#0x8
0c2c72  jmpr cc_UC,0x0c2c76
0c2c74  LAB_0c2c74: bclr 0xfdb6.0xb
0c2c76  LAB_0c2c76: jb 0xfdb6.0xb,0x0c2c7e
0c2c7a  jmpa cc_UC,0x0c2ee0
0c2c7e  LAB_0c2c7e: bclr 0xfdb6.0xb
0c2c80  mov r12,0xe15a
0c2c84  cmp r12,0x7c8
0c2c88  jmpr cc_NC,0x0c2cc8
0c2c8a  mov r13,0xd6de
0c2c8e  cmp r13,0x7be
0c2c92  jmpr cc_NC,0x0c2cc8
0c2c94  mov r12,[r9+#0x42]
0c2c98  mov r13,0xcc74
0c2c9c  calls 0x0a4a42
0c2ca0  mov r12,r4
0c2ca2  mov r13,r8
0c2ca4  calls 0x0a4a42
0c2ca8  mov r13,r4
0c2caa  mov r12,[r9+#0x1a]
0c2cae  calls 0x0a4270
0c2cb2  mov r12,r4
0c2cb4  mov r13,0x95c
0c2cb8  mov r14,0x95a
0c2cbc  calls 0x0a4756
0c2cc0  mov [r9+#0x1a],r4
0c2cc4  jmpa cc_UC,0x0c2df0
0c2cc8  LAB_0c2cc8: mov r12,0xe15a
0c2ccc  cmp r12,0x7ca
0c2cd0  jmpa cc_NC,0x0c2df4
0c2cd4  cmp r12,0x7cc
0c2cd8  jmpa cc_ULE,0x0c2df4
0c2cdc  mov r13,0xd6de
0c2ce0  cmp r13,0x7c0
0c2ce4  jmpa cc_NC,0x0c2df4
0c2ce8  cmp r13,0x7c2
0c2cec  jmpa cc_ULE,0x0c2df4
0c2cf0  mov r12,#0x138c
0c2cf4  mov r13,#0x1c
0c2cf8  mov r14,0xe15a
0c2cfc  calls 0x0a30b6
0c2d00  mov r12,#0x139e
0c2d04  mov r13,#0x1c
0c2d08  mov r14,0xd6de
0c2d0c  calls 0x0a310a
0c2d10  mov r12,#0x1d6c
0c2d14  mov r13,#0x1d
0c2d18  calls 0x0a31d8
0c2d1c  cmpb RL4,0x3a1
0c2d20  jmpr cc_C,0x0c2d48
0c2d22  mov r12,[r9+#0x42]
0c2d26  mov r13,r8
0c2d28  calls 0x0a4a42
0c2d2c  mov r13,r4
0c2d2e  mov r12,[r9+#0x12]
0c2d32  calls 0x0a4270
0c2d36  mov r12,r4
0c2d38  mov r13,0x960
0c2d3c  mov r14,0x95e
0c2d40  calls 0x0a4756
0c2d44  mov [r9+#0x12],r4
0c2d48  LAB_0c2d48: mov r12,#0x1dac
0c2d4c  mov r13,#0x1d
0c2d50  calls 0x0a31d8
0c2d54  cmpb RL4,0x3a2
0c2d58  jmpr cc_C,0x0c2d80
0c2d5a  mov r12,[r9+#0x42]
0c2d5e  mov r13,r8
0c2d60  calls 0x0a4a42
0c2d64  mov r13,r4
0c2d66  mov r12,[r9+#0x14]
0c2d6a  calls 0x0a4270
0c2d6e  mov r12,r4
0c2d70  mov r13,0x960
0c2d74  mov r14,0x95e
0c2d78  calls 0x0a4756
0c2d7c  mov [r9+#0x14],r4
0c2d80  LAB_0c2d80: mov r12,#0x1dec
0c2d84  mov r13,#0x1d
0c2d88  calls 0x0a31d8
0c2d8c  cmpb RL4,0x3a3
0c2d90  jmpr cc_C,0x0c2db8
0c2d92  mov r12,[r9+#0x42]
0c2d96  mov r13,r8
0c2d98  calls 0x0a4a42
0c2d9c  mov r13,r4
0c2d9e  mov r12,[r9+#0x16]
0c2da2  calls 0x0a4270
0c2da6  mov r12,r4
0c2da8  mov r13,0x960
0c2dac  mov r14,0x95e
0c2db0  calls 0x0a4756
0c2db4  mov [r9+#0x16],r4
0c2db8  LAB_0c2db8: mov r12,#0x1e2c
0c2dbc  mov r13,#0x1d
0c2dc0  calls 0x0a31d8
0c2dc4  cmpb RL4,0x3a4
0c2dc8  jmpr cc_C,0x0c2df0
0c2dca  mov r12,[r9+#0x42]
0c2dce  mov r13,r8
0c2dd0  calls 0x0a4a42
0c2dd4  mov r13,r4
0c2dd6  mov r12,[r9+#0x18]
0c2dda  calls 0x0a4270
0c2dde  mov r12,r4
0c2de0  mov r13,0x960
0c2de4  mov r14,0x95e
0c2de8  calls 0x0a4756
0c2dec  mov [r9+#0x18],r4
0c2df0  LAB_0c2df0: bset r12.0xf
0c2df2  jmpr cc_UC,0x0c2df6
0c2df4  LAB_0c2df4: bclr r12.0xf
0c2df6  LAB_0c2df6: jnb r12.0xf,0x0c2ee0
0c2dfa  mov r12,[r9+#0x42]
0c2dfe  mov r13,r8
0c2e00  calls 0x0a4a42
0c2e04  mov r8,r4
0c2e06  mov r12,[r9+#0x40]
0c2e0a  mov r13,r8
0c2e0c  calls 0x0a4e2a
0c2e10  mov [r9+#0x40],r4
0c2e14  mov r12,[r9+#0x42]
0c2e18  mov r13,r8
0c2e1a  calls 0x0a4e2a
0c2e1e  mov [r9+#0x42],r4
0c2e22  mov r12,[r9+#0x44]
0c2e26  mov r13,r8
0c2e28  calls 0x0a4e2a
0c2e2c  mov [r9+#0x44],r4
0c2e30  jmpa cc_UC,0x0c2ee0
0c2e34  LAB_0c2e34: bclr 0xfdb6.0x1
0c2e36  bclr 0xfdb6.0xd
0c2e38  bclr 0xfdb6.0xc
0c2e3a  jmpa cc_UC,0x0c2ee0
0c2e3e  LAB_0c2e3e: bclr 0xfdb6.0x1
0c2e40  jmpa cc_UC,0x0c2ee0
0c2e44  LAB_0c2e44: bset 0xfd52.0x1
0c2e46  bclr 0xfdb6.0x1
0c2e48  mov r12,#0xd9e
0c2e4c  mov r13,#0x1c
0c2e50  movbz r14,0xcb55
0c2e54  calls 0x0a3002
0c2e58  mov r12,#0x1380
0c2e5c  mov r13,#0x1c
0c2e60  mov r14,[r9+#0x1a]
0c2e64  add r14,#0x8000
0c2e68  calls 0x0a310a
0c2e6c  mov r12,#0x3c60
0c2e70  mov r13,#0x1d
0c2e74  calls 0x0a31d8
0c2e78  movbz r13,RL4
0c2e7a  mov r12,[r9+#0x1a]
0c2e7e  calls 0x0a4970
0c2e82  mov r12,r4
0c2e84  mov r13,0x95c
0c2e88  mov r14,0x95a
0c2e8c  calls 0x0a4756
0c2e90  mov [r9+#0x3c],r4
0c2e94  mov r12,#0xd9e
0c2e98  mov r13,#0x1c
0c2e9c  movbz r14,0xcb55
0c2ea0  calls 0x0a3002
0c2ea4  mov r12,#0x1374
0c2ea8  mov r13,#0x1c
0c2eac  mov r14,[r9+#0x10]
0c2eb0  add r14,#0x8000
0c2eb4  calls 0x0a310a
0c2eb8  mov r12,#0x3c79
0c2ebc  mov r13,#0x1d
0c2ec0  calls 0x0a31d8
0c2ec4  movbz r13,RL4
0c2ec6  mov r12,[r9+#0x10]
0c2eca  calls 0x0a4970
0c2ece  mov r12,r4
0c2ed0  mov r13,0x960
0c2ed4  mov r14,0x95e
0c2ed8  calls 0x0a4756
0c2edc  mov [r9+#0x3e],r4
0c2ee0  LAB_0c2ee0: jb 0xfd52.0x1,0x0c2f18
0c2ee4  mov r8,[r9+#0x10]
0c2ee8  mov [r9+#0x1c],r8
0c2eec  mov r12,#0x11ad
0c2ef0  mov r13,#0x1d
0c2ef4  calls 0x0a3358
0c2ef8  movbz r8,RL4
0c2efa  mov r12,0x7c8
0c2efe  mov r13,[r9+#0x1a]
0c2f02  mov r14,0xe15a
0c2f06  calls 0x0a45be
0c2f0a  mov r12,r4
0c2f0c  mov r13,r8
0c2f0e  calls 0x0a4970
0c2f12  mov [r9+#0x1e],r4
0c2f16  jmpr cc_UC,0x0c2f4a
0c2f18  LAB_0c2f18: mov r8,[r9+#0x3e]
0c2f1c  mov [r9+#0x1c],r8
0c2f20  mov r12,#0x11ad
0c2f24  mov r13,#0x1d
0c2f28  calls 0x0a3358
0c2f2c  movbz r8,RL4
0c2f2e  mov r12,0x7c8
0c2f32  mov r13,[r9+#0x3c]
0c2f36  mov r14,0xe15a
0c2f3a  calls 0x0a45be
0c2f3e  mov r12,r4
0c2f40  mov r13,r8
0c2f42  calls 0x0a4970
0c2f46  mov [r9+#0x1e],r4
0c2f4a  LAB_0c2f4a: mov r12,[r9+#0x1e]
0c2f4e  mov r13,0xcc74
0c2f52  shl r13,#0x1
0c2f54  calls 0x0a444a
0c2f58  mov [r9+#0x20],r4
0c2f5c  jb 0xfd7a.0x9,0x0c2f6e
0c2f60  jnb 0xfdbe.0x4,0x0c2f80
0c2f64  movb RL1,0xcada
0c2f68  cmpb RL1,0x28e
0c2f6c  jmpr cc_ULE,0x0c2f80
0c2f6e  LAB_0c2f6e: mov r13,r9
0c2f70  add r13,#0x40
0c2f74  mov r8,[r13]
0c2f76  mov r12,r9
0c2f78  add r12,#0x4
0c2f7a  mov r1,r12
0c2f7c  cmp r8,[r1]
0c2f7e  jmpr cc_SLT,0x0c2f8a
0c2f80  LAB_0c2f80: mov r8,[r9+#0x40]
0c2f84  mov [r9+#0x4],r8
0c2f88  jmpr cc_UC,0x0c2f8c
0c2f8a  LAB_0c2f8a: mov [r13],[r12]
0c2f8c  LAB_0c2f8c: mov r8,[r9+#0x42]
0c2f90  mov [r9+#0x8],r8
0c2f94  mov r8,[r9+#0x44]
0c2f98  mov [r9+#0xa],r8
0c2f9c  mov r12,[r9+#0x1c]
0c2fa0  mov r13,[r9+#0x4]
0c2fa4  calls 0x0a4270
0c2fa8  mov r13,r4
0c2faa  mov r8,r13
0c2fac  shr r13,#0xf
0c2fae  add r13,r8
0c2fb0  ashr r13,#0x1
0c2fb2  mov r12,#0x7fff
0c2fb6  calls 0x0a42f4
0c2fba  mov [r9+#0x22],r4
0c2fbe  mov r8,[r0+]
0c2fc0  mov r9,[r0+]
0c2fc2  rets
*/
