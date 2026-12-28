// lam_cl_pi_regulator @ 0c30ae  (972 bytes)

/* narrowband O2 switching PI regulator: idle vs part-load rich/lean P-jump, I-ramp, and switching
   delay (shifted by rear-O2 asymmetry trim +0x48); +0x68.2==0 (rich, high V) subtracts fuel,
   +0x68.2==1 (lean, low V) adds fuel; adds evap purge jump 0xD024 on 0xFD26.0 rising edge;
   PT1-filters average +0x42 into +0x44 */

void lam_cl_pi_regulator(short param_1)

{
  short *psVar1;
  ushort uVar2;
  byte bVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined2 uVar7;
  short sVar8;
  
  uVar7 = v_evap_purge_jump;
  if (((v_eng_flags & 4) == 0) || ((v_lam_cl_flags & 0x100) != 0)) {
    bVar3 = (byte)(v_lam_cl_flags >> 8);
    if (((bool)((byte)((v_eng_flags & 8) >> 3) | (byte)((v_eng_flags & 0x10) >> 4))) ||
       ((bool)(bVar3 & 1 & (byte)((v_eng_flags & 4) >> 2)))) {
      if ((bool)(bVar3 & 1 & (byte)((v_eng_flags & 4) >> 2))) {
        if (c_lam_pi_idle_trans_cyc <=
            (byte)(*(char *)((uint3)(param_1 + 0x24U & 0x3fff) + 0x70000) -
                  *(char *)((uint3)(param_1 + 0x28U & 0x3fff) + 0x70000))) {
          v_lam_cl_flags = v_lam_cl_flags & 0xfeff;
        }
      }
      else {
        v_lam_cl_flags = v_lam_cl_flags | 0x100;
        *(undefined1 *)((uint3)(param_1 + 0x28U & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(param_1 + 0x24U & 0x3fff) + 0x70000);
      }
      lib_axis_set_a_u8(0xdb0,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xdb9,0x1c,v_air_charge_pred._1_1_);
      uVar6 = param_1 + 0x68;
      if ((*(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) & 8) != 0) {
        if ((*(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) & 4) == 0) {
          uVar5 = lib_split2d_u16(0x1580,0x1f);
          *(undefined2 *)((uint3)(param_1 + 0x2aU & 0x3fff) + 0x70000) = uVar5;
          uVar5 = lib_add_u16_s16_sat_u16
                            (*(undefined2 *)(param_1 + 0x2aU),
                             *(undefined2 *)((uint3)(param_1 + 0x48U & 0x3fff) + 0x70000));
          uVar2 = param_1 + 0x2c;
          *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = uVar5;
          if (*(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) == 0) {
            v_lam_cl_flags = v_lam_cl_flags | 0x200;
          }
          else {
            v_lam_cl_flags = v_lam_cl_flags & 0xfdff;
          }
          *(byte *)((uint3)(param_1 + 0x30U & 0x3fff) + 0x70000) =
               (byte)((ushort)*(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000) >> 9) + 1;
        }
        else {
          if ((v_lam_cl_flags & 0x200) == 0) {
            uVar5 = lib_split2d_u16(0x1500,0x1f);
            *(undefined2 *)((uint3)(param_1 + 0x2eU & 0x3fff) + 0x70000) = uVar5;
          }
          else {
            uVar5 = lib_add_u16_s16_sat_s16
                              (*(undefined2 *)((uint3)(param_1 + 0x2aU & 0x3fff) + 0x70000),
                               *(undefined2 *)((uint3)(param_1 + 0x48U & 0x3fff) + 0x70000));
            uVar4 = lib_split2d_u16(0x1500,0x1f);
            uVar5 = lib_sub_u16_s16_sat_u16(uVar4,uVar5);
            *(undefined2 *)((uint3)(param_1 + 0x2eU & 0x3fff) + 0x70000) = uVar5;
          }
          *(byte *)((uint3)(param_1 + 0x30U & 0x3fff) + 0x70000) =
               (byte)((ushort)*(undefined2 *)((uint3)(param_1 + 0x2eU & 0x3fff) + 0x70000) >> 9) + 1
          ;
        }
      }
      if (*(char *)((uint3)(param_1 + 0x30U & 0x3fff) + 0x70000) == '\0') {
        if ((*(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) & 4) != 0) {
          uVar6 = lib_split2d_u8(0x2e6e,0x1d);
          sVar8 = (uVar6 & 0xff) * (ushort)c_lam_pi_idle_i_mult;
          goto LAB_0c32da;
        }
        uVar6 = lib_split2d_u8(0x2dee,0x1d);
        sVar8 = (uVar6 & 0xff) * (ushort)c_lam_pi_idle_i_mult;
      }
      else {
        if (*(char *)((uint3)(param_1 + 0x30U & 0x3fff) + 0x70000) != '\x01') goto LAB_0c3346;
        if ((*(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) & 4) != 0) {
          uVar6 = lib_split2d_u8((short)&c_flt_rec_p2639_2eae,0x1d);
          uVar5 = lib_add_u16_s16_sat_s16
                            ((uVar6 & 0xff) * (ushort)c_lam_pi_idle_p_mult,
                             *(undefined2 *)((uint3)(param_1 + 0x40U & 0x3fff) + 0x70000));
          *(undefined2 *)((uint3)(param_1 + 0x40U & 0x3fff) + 0x70000) = uVar5;
          goto LAB_0c334e;
        }
        uVar6 = lib_split2d_u8(0x2e2e,0x1d);
        sVar8 = (uVar6 & 0xff) * (ushort)c_lam_pi_idle_p_mult;
      }
LAB_0c330e:
      uVar5 = lib_sub_s16_u16_sat_s16
                        (*(undefined2 *)((uint3)(param_1 + 0x40U & 0x3fff) + 0x70000),sVar8);
      *(undefined2 *)((uint3)(param_1 + 0x40U & 0x3fff) + 0x70000) = uVar5;
    }
  }
  else {
    uVar6 = param_1 + 0x68;
    if ((*(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) & 8) != 0) {
      if ((*(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) & 4) == 0) {
        *(undefined2 *)((uint3)(param_1 + 0x2aU & 0x3fff) + 0x70000) = c_lam_pi_idle_dly_rich;
        uVar5 = lib_add_u16_s16_sat_u16
                          (*(undefined2 *)(param_1 + 0x2aU),
                           *(undefined2 *)((uint3)(param_1 + 0x48U & 0x3fff) + 0x70000));
        uVar2 = param_1 + 0x2c;
        *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = uVar5;
        if (*(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) == 0) {
          v_lam_cl_flags = v_lam_cl_flags | 0x200;
        }
        else {
          v_lam_cl_flags = v_lam_cl_flags & 0xfdff;
        }
        *(byte *)((uint3)(param_1 + 0x30U & 0x3fff) + 0x70000) =
             (byte)((ushort)*(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000) >> 9) + 1;
      }
      else {
        if ((v_lam_cl_flags & 0x200) == 0) {
          *(undefined2 *)((uint3)(param_1 + 0x2eU & 0x3fff) + 0x70000) = c_lam_pi_idle_dly_lean;
        }
        else {
          uVar5 = lib_add_u16_s16_sat_s16
                            (*(undefined2 *)((uint3)(param_1 + 0x2aU & 0x3fff) + 0x70000),
                             *(undefined2 *)((uint3)(param_1 + 0x48U & 0x3fff) + 0x70000));
          uVar5 = lib_sub_u16_s16_sat_u16(c_lam_pi_idle_dly_lean,uVar5);
          *(undefined2 *)((uint3)(param_1 + 0x2eU & 0x3fff) + 0x70000) = uVar5;
        }
        *(byte *)((uint3)(param_1 + 0x30U & 0x3fff) + 0x70000) =
             (byte)((ushort)*(undefined2 *)((uint3)(param_1 + 0x2eU & 0x3fff) + 0x70000) >> 9) + 1;
      }
    }
    if (*(char *)((uint3)(param_1 + 0x30U & 0x3fff) + 0x70000) == '\0') {
      if ((*(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) & 4) == 0) {
        sVar8 = (ushort)c_lam_pi_idle_i_rich * (ushort)c_lam_pi_idle_i_mult;
        goto LAB_0c330e;
      }
      sVar8 = (ushort)c_lam_pi_idle_i_lean * (ushort)c_lam_pi_idle_i_mult;
    }
    else {
      if (*(char *)((uint3)(param_1 + 0x30U & 0x3fff) + 0x70000) != '\x01') {
LAB_0c3346:
        *(undefined2 *)((uint3)(param_1 + 0x40U & 0x3fff) + 0x70000) =
             *(undefined2 *)((uint3)(param_1 + 4U & 0x3fff) + 0x70000);
        goto LAB_0c334e;
      }
      if ((*(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) & 4) == 0) {
        sVar8 = (ushort)c_lam_pi_idle_p_rich * (ushort)c_lam_pi_idle_p_mult;
        goto LAB_0c330e;
      }
      sVar8 = (ushort)c_lam_pi_idle_p_lean * (ushort)c_lam_pi_idle_p_mult;
    }
LAB_0c32da:
    uVar5 = lib_add_u16_s16_sat_s16
                      (sVar8,*(undefined2 *)((uint3)(param_1 + 0x40U & 0x3fff) + 0x70000));
    *(undefined2 *)((uint3)(param_1 + 0x40U & 0x3fff) + 0x70000) = uVar5;
  }
LAB_0c334e:
  if (((v_evap_flags & 1) == 0) || ((v_lam_cl_flags & 0x4000) != 0)) {
    if ((DAT_00fd7a & 0x200) == 0) {
      if (((*(ushort *)((uint3)(param_1 + 0x68U & 0x3fff) + 0x70000) & 4) != 0) ||
         (c_evap_can_load_max <= v_evap_can_load)) {
        v_cam_flags = v_cam_flags & 0xbfff;
      }
      goto LAB_0c3382;
    }
  }
  else {
    uVar7 = lib_add_sat_s16(*(undefined2 *)((uint3)(param_1 + 0x40U & 0x3fff) + 0x70000),uVar7);
    *(undefined2 *)((uint3)(param_1 + 0x40U & 0x3fff) + 0x70000) = uVar7;
  }
  v_cam_flags = v_cam_flags | 0x4000;
LAB_0c3382:
  uVar6 = v_lam_cl_flags & 0xbfff | (v_evap_flags & 1) << 0xe;
  if (((v_lam_cl_flags & 4) == 0) && ((v_lam_cl_flags & 8) == 0)) {
    v_lam_cl_flags = uVar6;
    *(undefined2 *)((uint3)(param_1 + 0x32U & 0x3fff) + 0x70000) = 0;
    v_lam_cl_flags = v_lam_cl_flags & 0xffef;
  }
  else {
    v_lam_cl_flags = uVar6;
    obd_env_update(0xe344);
    uVar6 = param_1 + 0x32;
    if (*(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) < (ushort)c_lam_sat_dly * 10) {
      *(short *)((uint3)(uVar6 & 0x3fff) + 0x70000) =
           *(short *)((uint3)(uVar6 & 0x3fff) + 0x70000) + 1;
    }
    else {
      v_lam_cl_flags = v_lam_cl_flags | 0x10;
    }
  }
  uVar6 = param_1 + 0x40;
  if (*(short *)((uint3)(uVar6 & 0x3fff) + 0x70000) < *(short *)(param_1 + 0xe)) {
    sVar8 = *(short *)((uint3)(uVar6 & 0x3fff) + 0x70000);
    psVar1 = (short *)(param_1 + 0xc);
    if (sVar8 == *psVar1 || sVar8 < *psVar1) {
      *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)((ushort)(param_1 + 0xc) & 0x3fff) + 0x70000);
      v_lam_cl_flags = v_lam_cl_flags | 4;
    }
    else {
      v_lam_cl_flags = v_lam_cl_flags & 0xfff3;
    }
  }
  else {
    *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)((ushort)(param_1 + 0xe) & 0x3fff) + 0x70000);
    v_lam_cl_flags = v_lam_cl_flags | 8;
  }
  if ((((v_lam_cl_flags & 0x10) == 0) || (v_evap_state != 1)) || (v_evap_substate != 0)) {
    *(undefined2 *)((uint3)(param_1 + 0x34U & 0x3fff) + 0x70000) = 0;
    v_lam_cl_flags = v_lam_cl_flags & 0x7fff;
  }
  else {
    uVar2 = param_1 + 0x34;
    if (*(ushort *)((uint3)(uVar2 & 0x3fff) + 0x70000) < (ushort)c_lam_sat_p0170_dly * 10) {
      *(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
           *(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) + 1;
    }
    else {
      v_lam_cl_flags = v_lam_cl_flags | 0x8000;
    }
  }
  if (*(char *)((uint3)(param_1 + 0x30U & 0x3fff) + 0x70000) == '\x01') {
    *(short *)((uint3)(param_1 + 0x42U & 0x3fff) + 0x70000) =
         (*(short *)((uint3)(uVar6 & 0x3fff) + 0x70000) >> 1) +
         (*(short *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000) >> 1);
    *(undefined2 *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0x70000);
    *(char *)((uint3)(param_1 + 0x24U & 0x3fff) + 0x70000) =
         *(char *)((uint3)(param_1 + 0x24U & 0x3fff) + 0x70000) + '\x01';
  }
  uVar7 = lib_lerp_s16(*(undefined2 *)((uint3)(param_1 + 0x44U & 0x3fff) + 0x70000),
                       *(undefined2 *)((uint3)(param_1 + 0x42U & 0x3fff) + 0x70000),
                       (ushort)c_lam_pi_filt_k << 8);
  *(undefined2 *)((uint3)(param_1 + 0x44U & 0x3fff) + 0x70000) = uVar7;
  return;
}


/* ---- disassembly ----
0c30ae  mov [-r0],r9
0c30b0  mov [-r0],r8
0c30b2  mov [-r0],r7
0c30b4  mov [-r0],r6
0c30b6  mov r6,r12
0c30b8  mov r9,0xd024
0c30bc  jb 0xfdbe.0x2,0x0c30c4
0c30c0  jmpa cc_UC,0x0c31ae
0c30c4  LAB_0c30c4: jnb 0xfdb6.0x8,0x0c30cc
0c30c8  jmpa cc_UC,0x0c31ae
0c30cc  LAB_0c30cc: mov r7,r6
0c30ce  add r7,#0x68
0c30d2  mov r12,[r7]
0c30d4  jnb r12.0x3,0x0c3148
0c30d8  mov r12,[r7]
0c30da  jb r12.0x2,0x0c3112
0c30de  mov r12,r6
0c30e0  add r12,#0x2a
0c30e4  mov [r12],0x72e
0c30e8  mov r12,[r12]
0c30ea  mov r13,[r6+#0x48]
0c30ee  calls 0x0a42f4
0c30f2  mov r12,r6
0c30f4  add r12,#0x2c
0c30f8  mov [r12],r4
0c30fa  mov r8,[r12]
0c30fc  jmpr cc_EQ,0x0c3102
0c30fe  bclr 0xfdb6.0x9
0c3100  jmpr cc_UC,0x0c3104
0c3102  LAB_0c3102: bset 0xfdb6.0x9
0c3104  LAB_0c3104: mov r8,[r12]
0c3106  shr r8,#0x9
0c3108  mov r1,r8
0c310a  addb RL1,#0x1
0c310c  movb [r6+#0x30],RL1
0c3110  jmpr cc_UC,0x0c3148
0c3112  LAB_0c3112: jnb 0xfdb6.0x9,0x0c3132
0c3116  mov r12,[r6+#0x2a]
0c311a  mov r13,[r6+#0x48]
0c311e  calls 0x0a4280
0c3122  mov r13,r4
0c3124  mov r12,0x72c
0c3128  calls 0x0a4eda
0c312c  mov [r6+#0x2e],r4
0c3130  jmpr cc_UC,0x0c313a
0c3132  LAB_0c3132: mov r8,0x72c
0c3136  mov [r6+#0x2e],r8
0c313a  LAB_0c313a: mov r8,[r6+#0x2e]
0c313e  shr r8,#0x9
0c3140  mov r1,r8
0c3142  addb RL1,#0x1
0c3144  movb [r6+#0x30],RL1
0c3148  LAB_0c3148: mov r12,r6
0c314a  add r12,#0x30
0c314e  movb RL1,[r12]
0c3150  jmpr cc_NE,0x0c317c
0c3152  mov r8,[r7]
0c3154  jb r8.0x2,0x0c316a
0c3158  movbz r7,0x1ea
0c315c  movbz r12,0x1e6
0c3160  mul r7,r12
0c3162  mov r8,0xfe0e
0c3166  jmpa cc_UC,0x0c330e
0c316a  LAB_0c316a: movbz r7,0x1ee
0c316e  movbz r12,0x1e6
0c3172  mul r7,r12
0c3174  mov r8,0xfe0e
0c3178  jmpa cc_UC,0x0c32da
0c317c  LAB_0c317c: movb RL1,[r12]
0c317e  cmpb RL1,#0x1
0c3180  jmpa cc_NE,0x0c3346
0c3184  mov r8,[r7]
0c3186  jb r8.0x2,0x0c319c
0c318a  movbz r7,0x1eb
0c318e  movbz r12,0x1e7
0c3192  mul r7,r12
0c3194  mov r8,0xfe0e
0c3198  jmpa cc_UC,0x0c330e
0c319c  LAB_0c319c: movbz r7,0x1ef
0c31a0  movbz r12,0x1e7
0c31a4  mul r7,r12
0c31a6  mov r8,0xfe0e
0c31aa  jmpa cc_UC,0x0c32da
0c31ae  LAB_0c31ae: bcmp 0xfdbe.0x3,0xfdbe.0x4
0c31b2  jmpr cc_V,0x0c31bc
0c31b4  bcmp 0xfdb6.0x8,0xfdbe.0x2
0c31b8  jmpa cc_NC,0x0c334e
0c31bc  LAB_0c31bc: bcmp 0xfdb6.0x8,0xfdbe.0x2
0c31c0  jmpr cc_NC,0x0c31d8
0c31c2  movb RL7,[r6+#0x24]
0c31c6  movb RL1,[r6+#0x28]
0c31ca  subb RL7,RL1
0c31cc  movb RL1,0x1f0
0c31d0  cmpb RL7,RL1
0c31d2  jmpr cc_C,0x0c31e2
0c31d4  bclr 0xfdb6.0x8
0c31d6  jmpr cc_UC,0x0c31e2
0c31d8  LAB_0c31d8: bset 0xfdb6.0x8
0c31da  movb RL7,[r6+#0x24]
0c31de  movb [r6+#0x28],RL7
0c31e2  LAB_0c31e2: mov r12,#0xdb0
0c31e6  mov r13,#0x1c
0c31ea  movbz r14,0xcada
0c31ee  calls 0x0a3002
0c31f2  mov r12,#0xdb9
0c31f6  mov r13,#0x1c
0c31fa  movbz r14,0xd6df
0c31fe  calls 0x0a3058
0c3202  mov r8,r6
0c3204  add r8,#0x68
0c3208  mov r7,[r8]
0c320a  jnb r7.0x3,0x0c3298
0c320e  mov r7,[r8]
0c3210  jb r7.0x2,0x0c3250
0c3214  mov r12,#0x1580
0c3218  mov r13,#0x1f
0c321c  calls 0x0a3296
0c3220  mov r12,r6
0c3222  add r12,#0x2a
0c3226  mov [r12],r4
0c3228  mov r12,[r12]
0c322a  mov r13,[r6+#0x48]
0c322e  calls 0x0a42f4
0c3232  mov r12,r6
0c3234  add r12,#0x2c
0c3238  mov [r12],r4
0c323a  mov r7,[r12]
0c323c  jmpr cc_EQ,0x0c3242
0c323e  bclr 0xfdb6.0x9
0c3240  jmpr cc_UC,0x0c3244
0c3242  LAB_0c3242: bset 0xfdb6.0x9
0c3244  LAB_0c3244: mov r7,[r12]
0c3246  shr r7,#0x9
0c3248  addb RL7,#0x1
0c324a  movb [r6+#0x30],RL7
0c324e  jmpr cc_UC,0x0c3298
0c3250  LAB_0c3250: jnb 0xfdb6.0x9,0x0c327c
0c3254  mov r12,[r6+#0x2a]
0c3258  mov r13,[r6+#0x48]
0c325c  calls 0x0a4280
0c3260  mov r7,r4
0c3262  mov r12,#0x1500
0c3266  mov r13,#0x1f
0c326a  calls 0x0a3296
0c326e  mov r12,r4
0c3270  mov r13,r7
0c3272  calls 0x0a4eda
0c3276  mov [r6+#0x2e],r4
0c327a  jmpr cc_UC,0x0c328c
0c327c  LAB_0c327c: mov r12,#0x1500
0c3280  mov r13,#0x1f
0c3284  calls 0x0a3296
0c3288  mov [r6+#0x2e],r4
0c328c  LAB_0c328c: mov r7,[r6+#0x2e]
0c3290  shr r7,#0x9
0c3292  addb RL7,#0x1
0c3294  movb [r6+#0x30],RL7
0c3298  LAB_0c3298: mov r12,r6
0c329a  add r12,#0x30
0c329e  movb RL7,[r12]
0c32a0  jmpr cc_NE,0x0c32ea
0c32a2  mov r7,[r8]
0c32a4  jb r7.0x2,0x0c32c2
0c32a8  mov r12,#0x2dee
0c32ac  mov r13,#0x1d
0c32b0  calls 0x0a31d8
0c32b4  movbz r7,RL4
0c32b6  movbz r12,0x1e6
0c32ba  mul r7,r12
0c32bc  mov r8,0xfe0e
0c32c0  jmpr cc_UC,0x0c330e
0c32c2  LAB_0c32c2: mov r12,#0x2e6e
0c32c6  mov r13,#0x1d
0c32ca  calls 0x0a31d8
0c32ce  movbz r7,RL4
0c32d0  movbz r12,0x1e6
0c32d4  mul r7,r12
0c32d6  mov r8,0xfe0e
0c32da  LAB_0c32da: mov r12,r8
0c32dc  mov r13,[r6+#0x40]
0c32e0  calls 0x0a4280
0c32e4  mov [r6+#0x40],r4
0c32e8  jmpr cc_UC,0x0c334e
0c32ea  LAB_0c32ea: movb RL7,[r12]
0c32ec  cmpb RL7,#0x1
0c32ee  jmpr cc_NE,0x0c3346
0c32f0  mov r7,[r8]
0c32f2  jb r7.0x2,0x0c331e
0c32f6  mov r12,#0x2e2e
0c32fa  mov r13,#0x1d
0c32fe  calls 0x0a31d8
0c3302  movbz r7,RL4
0c3304  movbz r12,0x1e7
0c3308  mul r7,r12
0c330a  mov r8,0xfe0e
0c330e  LAB_0c330e: mov r12,[r6+#0x40]
0c3312  mov r13,r8
0c3314  calls 0x0a4e3a
0c3318  mov [r6+#0x40],r4
0c331c  jmpr cc_UC,0x0c334e
0c331e  LAB_0c331e: mov r12,#0x2eae
0c3322  mov r13,#0x1d
0c3326  calls 0x0a31d8
0c332a  movbz r7,RL4
0c332c  movbz r12,0x1e7
0c3330  mul r7,r12
0c3332  mov r8,0xfe0e
0c3336  mov r12,r8
0c3338  mov r13,[r6+#0x40]
0c333c  calls 0x0a4280
0c3340  mov [r6+#0x40],r4
0c3344  jmpr cc_UC,0x0c334e
0c3346  LAB_0c3346: mov r8,[r6+#0x4]
0c334a  mov [r6+#0x40],r8
0c334e  LAB_0c334e: jnb 0xfd26.0x0,0x0c3366
0c3352  jb 0xfdb6.0xe,0x0c3366
0c3356  mov r12,[r6+#0x40]
0c335a  mov r13,r9
0c335c  calls 0x0a4270
0c3360  mov [r6+#0x40],r4
0c3364  jmpr cc_UC,0x0c336a
0c3366  LAB_0c3366: jnb 0xfd7a.0x9,0x0c336e
0c336a  LAB_0c336a: bset 0xfd50.0xe
0c336c  jmpr cc_UC,0x0c3382
0c336e  LAB_0c336e: mov r8,[r6+#0x68]
0c3372  jb r8.0x2,0x0c3380
0c3376  mov r8,0xd02a
0c337a  cmp r8,0x526
0c337e  jmpr cc_C,0x0c3382
0c3380  LAB_0c3380: bclr 0xfd50.0xe
0c3382  LAB_0c3382: bmov 0xfdb6.0xe,0xfd26.0x0
0c3386  jb 0xfdb6.0x2,0x0c338e
0c338a  jnb 0xfdb6.0x3,0x0c33ba
0c338e  LAB_0c338e: mov r12,#0xe344
0c3392  calls 0x0c9210
0c3396  mov r12,r6
0c3398  add r12,#0x32
0c339c  mov r8,[r12]
0c339e  movbz r9,0x1e5
0c33a2  mov r7,r9
0c33a4  shl r7,#0x2
0c33a6  add r7,r9
0c33a8  shl r7,#0x1
0c33aa  cmp r8,r7
0c33ac  jmpr cc_C,0x0c33b2
0c33ae  bset 0xfdb6.0x4
0c33b0  jmpr cc_UC,0x0c33c2
0c33b2  LAB_0c33b2: mov r8,[r12]
0c33b4  add r8,#0x1
0c33b6  mov [r12],r8
0c33b8  jmpr cc_UC,0x0c33c2
0c33ba  LAB_0c33ba: mov r8,#0x0
0c33bc  mov [r6+#0x32],r8
0c33c0  bclr 0xfdb6.0x4
0c33c2  LAB_0c33c2: mov r12,r6
0c33c4  add r12,#0x40
0c33c8  mov r8,[r12]
0c33ca  mov r13,r6
0c33cc  add r13,#0xe
0c33d0  mov r1,r13
0c33d2  cmp r8,[r1]
0c33d4  jmpr cc_SLT,0x0c33dc
0c33d6  mov [r12],[r13]
0c33d8  bset 0xfdb6.0x3
0c33da  jmpr cc_UC,0x0c33f4
0c33dc  LAB_0c33dc: mov r8,[r12]
0c33de  mov r13,r6
0c33e0  add r13,#0xc
0c33e4  mov r1,r13
0c33e6  cmp r8,[r1]
0c33e8  jmpr cc_SGT,0x0c33f0
0c33ea  mov [r12],[r13]
0c33ec  bset 0xfdb6.0x2
0c33ee  jmpr cc_UC,0x0c33f4
0c33f0  LAB_0c33f0: bclr 0xfdb6.0x3
0c33f2  bclr 0xfdb6.0x2
0c33f4  LAB_0c33f4: jnb 0xfdb6.0x4,0x0c342a
0c33f8  mov r8,0xd01e
0c33fc  cmp r8,#0x1
0c33fe  jmpr cc_NE,0x0c342a
0c3400  mov r9,0xd020
0c3404  jmpr cc_NE,0x0c342a
0c3406  mov r13,r6
0c3408  add r13,#0x34
0c340c  mov r7,[r13]
0c340e  movbz r14,0x1e4
0c3412  mov r15,r14
0c3414  shl r15,#0x2
0c3416  add r15,r14
0c3418  shl r15,#0x1
0c341a  cmp r7,r15
0c341c  jmpr cc_C,0x0c3422
0c341e  bset 0xfdb6.0xf
0c3420  jmpr cc_UC,0x0c3432
0c3422  LAB_0c3422: mov r8,[r13]
0c3424  add r8,#0x1
0c3426  mov [r13],r8
0c3428  jmpr cc_UC,0x0c3432
0c342a  LAB_0c342a: mov r8,#0x0
0c342c  mov [r6+#0x34],r8
0c3430  bclr 0xfdb6.0xf
0c3432  LAB_0c3432: movb RL7,[r6+#0x30]
0c3436  cmpb RL7,#0x1
0c3438  jmpr cc_NE,0x0c345a
0c343a  mov r8,[r12]
0c343c  ashr r8,#0x1
0c343e  mov r13,r6
0c3440  add r13,#0x6
0c3442  mov r9,[r13]
0c3444  ashr r9,#0x1
0c3446  add r8,r9
0c3448  mov [r6+#0x42],r8
0c344c  mov [r13],[r12]
0c344e  mov r8,r6
0c3450  add r8,#0x24
0c3454  movb RL7,[r8]
0c3456  addb RL7,#0x1
0c3458  movb [r8],RL7
0c345a  LAB_0c345a: mov r12,[r6+#0x44]
0c345e  mov r13,[r6+#0x42]
0c3462  movbz r14,0x1e8
0c3466  shl r14,#0x8
0c3468  calls 0x0a4352
0c346c  mov [r6+#0x44],r4
0c3470  mov r6,[r0+]
0c3472  mov r7,[r0+]
0c3474  mov r8,[r0+]
0c3476  mov r9,[r0+]
0c3478  rets
*/
