// sens_pedal_calc_10ms @ 0d0008  (966 bytes)

/* WARNING: Removing unreachable block (ram,0x0d002e) */
/* Task 0x0E (10 ms): decodes APP1 PWM (0xF78A/8C -> freq 0xD204, duty16 0xD206 -> 0xD1FE) & APP2
   ADC (0xC94C -> 0xD200), slew filter 0xF1D68/6A, deadzone 0xF1D5C (8/1023), fault arbitration &
   50% degraded clamp 0xF1D6E (512), brake-override ramp 0xF1D70/72 -> 0xD1F6 (10b) & 0xE2D7 (u8) */

void sens_pedal_calc_10ms(void)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  char cVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  ushort uVar10;
  ushort uVar11;
  short sVar12;
  ushort uVar13;
  ushort local_a;
  
  uVar11 = DAT_00fd94;
  if (((uVar11 & 0x40) == 0) || (uVar11 = DAT_00fd94, (uVar11 & 0x80) != 0)) {
    v_app1_pwm_freq = 0;
    v_app1_pwm_duty = 0;
  }
  else {
    __atomic(4);
    uVar9 = v_app1_pwm_high;
    uVar11 = v_app1_pwm_per;
    uVar8 = lib_div_u32_u16_rnd_sat
                      (0xd090,3,(ushort)((uint)uVar11 * 0x5555) >> 0xf |
                                (short)((uint)uVar11 * 0x5555 >> 0x10) << 1);
    v_app1_pwm_freq = uVar8;
    uVar9 = lib_div_u32_u16_rnd_sat(0,uVar9,uVar11);
    v_app1_pwm_duty = uVar9;
  }
  uVar11 = v_pedal_flags_a;
  uVar13 = c_app1_pwm_min_deg;
  if ((uVar11 & 0x200) == 0) {
    uVar13 = c_app1_pwm_min_norm;
  }
  uVar11 = v_app1_pwm_duty;
  if (uVar13 < uVar11) {
    if (uVar13 < c_app1_pwm_max) {
      sVar12 = v_app1_pwm_duty;
      uVar11 = lib_muldiv_u16_rnd_sat(sVar12 - uVar13,0x3ff,c_app1_pwm_max - uVar13);
      if (0x3fe < uVar11) {
        uVar11 = 0x3ff;
      }
      v_app1_raw_10b = uVar11;
    }
    else {
      v_app1_raw_10b = 0;
    }
  }
  else {
    v_app1_raw_10b = 0;
  }
  uVar11 = v_pedal_flags_a;
  if ((uVar11 & 0x100) == 0) {
    uVar9 = v_app1_raw_10b;
    DAT_00d208 = uVar9;
  }
  else {
    uVar13 = DAT_00d208;
    uVar11 = v_app1_raw_10b;
    if (uVar11 <= uVar13) {
      uVar9 = v_app1_raw_10b;
      DAT_00d208 = uVar9;
    }
  }
  uVar11 = DAT_00fd94;
  if ((uVar11 & 0x40) == 0) {
    uVar11 = 0;
  }
  else {
    uVar11 = DAT_00d208;
  }
  uVar13 = v_pedal_flags_a;
  uVar10 = c_app2_adc_min_deg;
  if ((uVar13 & 0x200) == 0) {
    uVar10 = c_app2_adc_min_norm;
  }
  uVar13 = DAT_00c94c;
  if (uVar10 < uVar13) {
    if (uVar10 < c_app2_adc_max) {
      sVar12 = DAT_00c94c;
      uVar13 = lib_muldiv_u16_rnd_sat(sVar12 - uVar10,0x3ff,c_app2_adc_max - uVar10);
      if (0x3fe < uVar13) {
        uVar13 = 0x3ff;
      }
      v_app2_raw_10b = uVar13;
    }
    else {
      v_app2_raw_10b = 0;
    }
  }
  else {
    v_app2_raw_10b = 0;
  }
  uVar13 = v_pedal_flags_a;
  if ((uVar13 & 0x100) == 0) {
    uVar9 = v_app2_raw_10b;
    DAT_00d20a = uVar9;
  }
  else {
    uVar10 = DAT_00d20a;
    uVar13 = v_app2_raw_10b;
    if (uVar13 <= uVar10) {
      uVar9 = v_app2_raw_10b;
      DAT_00d20a = uVar9;
    }
  }
  uVar13 = v_can_rx_flags_a;
  if ((uVar13 & 4) == 0) {
    local_a = 0;
  }
  else {
    local_a = DAT_00d20a;
  }
  uVar9 = DAT_00d20c;
  uVar10 = lib_sub_sat_u16(uVar11,uVar9);
  uVar13 = uVar11;
  if (c_ped_app1_slew_max < uVar10) {
    uVar13 = DAT_00d20c;
  }
  DAT_00d20c = uVar11;
  uVar9 = DAT_00d20e;
  uVar10 = lib_sub_sat_u16(local_a,uVar9);
  uVar11 = local_a;
  if (c_ped_app2_slew_max < uVar10) {
    uVar11 = DAT_00d20e;
  }
  DAT_00d20e = local_a;
  if (c_ped_deadzone < uVar13) {
    uVar10 = uVar13 - c_ped_deadzone;
  }
  else {
    uVar10 = 0;
  }
  uVar4 = v_app1_deadz_10b;
  uVar5 = v_app1_deadz_10b;
  if (uVar10 == uVar5 || uVar10 < uVar4) {
    uVar10 = v_app1_deadz_10b;
    if (uVar13 < uVar10) {
      v_app1_deadz_10b = uVar13;
    }
  }
  else {
    v_app1_deadz_10b = uVar10;
  }
  if (c_ped_deadzone < uVar11) {
    uVar13 = uVar11 - c_ped_deadzone;
  }
  else {
    uVar13 = 0;
  }
  uVar10 = v_app2_deadz_10b;
  uVar4 = v_app2_deadz_10b;
  if (uVar13 == uVar4 || uVar13 < uVar10) {
    uVar13 = v_app2_deadz_10b;
    if (uVar11 < uVar13) {
      v_app2_deadz_10b = uVar11;
    }
  }
  else {
    v_app2_deadz_10b = uVar13;
  }
  uVar11 = v_imm_sec_flags;
  if ((uVar11 & 0x80) == 0) {
    sVar12 = v_app1_deadz_10b;
  }
  else {
    sVar12 = v_app2_deadz_10b;
  }
  uVar11 = v_imm_sec_flags;
  if ((((uVar11 & 0x80) == 0) || (uVar11 = v_imm_sec_flags, (uVar11 & 0x100) != 0)) &&
     ((uVar11 = v_imm_sec_flags, (uVar11 & 0x100) == 0 ||
      (uVar11 = v_imm_sec_flags, (uVar11 & 0x80) != 0)))) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  uVar11 = v_imm_sec_flags;
  bVar1 = DAT_0f190d;
  if ((((uVar11 & 0x80) != 0) || (uVar11 = v_imm_sec_flags, (uVar11 & 0x100) != 0)) &&
     (uVar11 = v_imm_sec_flags, (uVar11 & 0x200) == 0)) {
    bVar1 = DAT_0f190c;
  }
  if (((bVar3) && (uVar11 = v_pedal_flags_a, (uVar11 & 0x10) == 0)) ||
     ((sVar12 != 0 && (bVar6 = DAT_00e2d8, bVar6 < bVar1)))) {
    DAT_00e2d8 = 0;
  }
  else if (((bVar1 != 0) && (sVar12 == 0)) && (bVar6 = DAT_00e2d8, bVar6 < bVar1)) {
    cVar7 = DAT_00e2d8;
    DAT_00e2d8 = cVar7 + '\x01';
  }
  uVar11 = PSW;
  uVar13 = PSW;
  PSW = uVar13 & 0xffbf | ((uVar11 & 8) >> 3 ^ 1) << 6;
  uVar13 = PSW;
  uVar11 = v_pedal_flags_a;
  v_pedal_flags_a = uVar11 & 0xffef | ((uVar13 & 0x40) >> 6) << 4;
  bVar6 = DAT_00e2d8;
  if ((bVar6 < bVar1) && (bVar3)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  if ((bVar3) || (uVar11 = v_imm_sec_flags, (uVar11 & 0x200) != 0)) {
    uVar11 = v_pedal_flags_a;
    v_pedal_flags_a = uVar11 | 2;
  }
  else {
    uVar11 = v_pedal_flags_a;
    v_pedal_flags_a = uVar11 & 0xfffd;
  }
  uVar11 = v_imm_sec_flags;
  if (((uVar11 & 0x80) == 0) || (uVar11 = v_imm_sec_flags, (uVar11 & 0x100) == 0)) {
    uVar11 = v_pedal_flags_a;
    v_pedal_flags_a = uVar11 & 0xfffb;
  }
  else {
    uVar11 = v_pedal_flags_a;
    v_pedal_flags_a = uVar11 | 4;
  }
  uVar11 = v_pedal_flags_a;
  if ((((uVar11 & 4) != 0) || (bVar2)) ||
     ((uVar11 = v_pedal_flags_a, (uVar11 & 2) != 0 &&
      (((uVar11 = v_mon_ped_flags, (uVar11 & 0x200) != 0 ||
        (uVar11 = v_can_rx_flags_a, (uVar11 & 8) != 0)) ||
       (uVar11 = v_eng_thst_flags, (uVar11 & 0x10) != 0)))))) {
    v_pedal_arb_10b = 0;
  }
  else {
    uVar11 = v_imm_sec_flags;
    if ((((uVar11 & 0x200) == 0) || (uVar11 = v_imm_sec_flags, (uVar11 & 0x80) != 0)) ||
       (uVar11 = v_imm_sec_flags, (uVar11 & 0x100) != 0)) {
      v_pedal_arb_10b = sVar12;
    }
    else {
      uVar11 = v_app1_deadz_10b;
      uVar13 = v_app2_deadz_10b;
      if (uVar11 < uVar13) {
        uVar9 = v_app1_deadz_10b;
      }
      else {
        uVar9 = v_app2_deadz_10b;
      }
      v_pedal_arb_10b = uVar9;
    }
  }
  if ((bVar3) || (uVar11 = v_imm_sec_flags, (uVar11 & 0x200) != 0)) {
    uVar9 = DAT_00d210;
    uVar10 = lib_add_sat_u16(uVar9,c_ped_deg_ramp_up);
    uVar11 = v_pedal_arb_10b;
    uVar13 = v_pedal_arb_10b;
    if (uVar10 != uVar13 && uVar11 <= uVar10) {
      uVar10 = v_pedal_arb_10b;
    }
  }
  else {
    uVar10 = v_pedal_arb_10b;
  }
  DAT_00d210 = uVar10;
  if (((bVar3) || (uVar11 = v_imm_sec_flags, uVar13 = uVar10, (uVar11 & 0x200) != 0)) &&
     (uVar13 = c_ped_deg_clamp_max, uVar10 <= c_ped_deg_clamp_max)) {
    uVar13 = uVar10;
  }
  v_pedal_pre_brk = uVar13;
  uVar11 = v_pedal_flags_b;
  if ((uVar11 & 0x80) == 0) {
    uVar13 = DAT_00d212;
    uVar11 = v_pedal_pre_brk;
    if (uVar11 <= uVar13) goto LAB_0d0356;
    uVar11 = v_pedal_flags_b;
    if (((uVar11 & 0x80) == 0) && (uVar11 = v_pedal_flags_a, (uVar11 & 8) != 0)) {
      uVar11 = v_pedal_flags_a;
      v_pedal_flags_a = uVar11 | 0x20;
    }
  }
  else {
LAB_0d0356:
    uVar11 = v_pedal_flags_a;
    v_pedal_flags_a = uVar11 & 0xffdf;
  }
  uVar13 = v_pedal_flags_b;
  uVar11 = v_pedal_flags_a;
  v_pedal_flags_a = uVar11 & 0xfff7 | ((uVar13 & 0x80) >> 7) << 3;
  uVar11 = v_pedal_flags_b;
  if ((uVar11 & 0x80) != 0) {
    uVar11 = v_pedal_pre_brk;
    uVar13 = DAT_00d212;
    if (uVar13 <= uVar11) {
      uVar9 = DAT_00d212;
      uVar11 = lib_sub_sat_u16(uVar9,c_ped_brk_ovr_ramp_dn);
      if (uVar11 == 0) {
        uVar11 = 0;
      }
      goto LAB_0d0396;
    }
  }
  uVar11 = v_pedal_pre_brk;
LAB_0d0396:
  uVar13 = v_pedal_flags_a;
  uVar10 = uVar11;
  if ((uVar13 & 0x20) != 0) {
    uVar9 = DAT_00d212;
    uVar10 = lib_add_sat_u16(uVar9,c_ped_brk_ovr_ramp_up);
    if (uVar11 <= uVar10) {
      uVar10 = uVar11;
    }
  }
  DAT_00d212 = uVar10;
  v_pedal_10b = uVar10;
  v_pedal_u8 = (char)(uVar10 >> 2);
  return;
}


/* ---- disassembly ----
0d0008  mov [-r0],r9
0d000a  mov [-r0],r8
0d000c  mov [-r0],r7
0d000e  mov [-r0],r6
0d0010  sub r0,#0x2
0d0012  jnb 0xfd94.0x6,0x0d0078
0d0016  jb 0xfd94.0x7,0x0d0078
0d001a  atomic #0x4
0d001c  mov r8,0xf78a
0d0020  mov r7,0xf78c
0d0024  mov r4,r7
0d0026  mov r5,#0x0
0d0028  sub r4,#0x7ffe
0d002c  subc r5,#0x1
0d002e  jmpr cc_UGT,0x0d004e
0d0030  mov r4,r7
0d0032  mov r2,#0x5555
0d0036  mulu r4,r2
0d0038  mov r5,0xfe0c
0d003c  mov r4,0xfe0e
0d0040  mov r2,r5
0d0042  shr r4,#0xf
0d0044  shr r5,#0xf
0d0046  shl r2,#0x1
0d0048  or r4,r2
0d004a  mov r9,r4
0d004c  jmpr cc_UC,0x0d0052
0d004e  LAB_0d004e: mov r9,#0xffff
0d0052  LAB_0d0052: mov r12,#0xd090
0d0056  mov r13,#0x3
0d0058  mov r14,r9
0d005a  calls 0x09888e
0d005e  mov 0xd204,r4
0d0062  mov r12,r8
0d0064  mov r13,#0x0
0d0066  mov r13,r12
0d0068  mov r12,0xff1c
0d006c  mov r14,r7
0d006e  calls 0x09888e
0d0072  mov 0xd206,r4
0d0076  jmpr cc_UC,0x0d0080
0d0078  LAB_0d0078: mov 0xd204,0xff1c
0d007c  mov 0xd206,0xff1c
0d0080  LAB_0d0080: jnb 0xfd60.0x9,0x0d008a
0d0084  mov r8,0x198c
0d0088  jmpr cc_UC,0x0d008e
0d008a  LAB_0d008a: mov r8,0x198e
0d008e  LAB_0d008e: cmp r8,0xd206
0d0092  jmpr cc_NC,0x0d00cc
0d0094  cmp r8,0x198a
0d0098  jmpr cc_NC,0x0d00c6
0d009a  mov r12,0xd206
0d009e  sub r12,r8
0d00a0  mov r13,#0x3ff
0d00a4  mov r14,0x198a
0d00a8  sub r14,r8
0d00aa  calls 0x098794
0d00ae  mov r6,r4
0d00b0  cmp r6,#0x3ff
0d00b4  jmpr cc_NC,0x0d00bc
0d00b6  jmpr cc_UC,0x0d00b8
0d00b8  LAB_0d00b8: mov r4,r6
0d00ba  jmpr cc_UC,0x0d00c0
0d00bc  LAB_0d00bc: mov r4,#0x3ff
0d00c0  LAB_0d00c0: mov 0xd1fe,r4
0d00c4  jmpr cc_UC,0x0d00d0
0d00c6  LAB_0d00c6: mov 0xd1fe,0xff1c
0d00ca  jmpr cc_UC,0x0d00d0
0d00cc  LAB_0d00cc: mov 0xd1fe,0xff1c
0d00d0  LAB_0d00d0: jnb 0xfd60.0x8,0x0d00ec
0d00d4  mov r4,0xd208
0d00d8  cmp r4,0xd1fe
0d00dc  jmpr cc_NC,0x0d00e2
0d00de  jmpr cc_UC,0x0d00e0
0d00e0  LAB_0d00e0: jmpr cc_UC,0x0d00ea
0d00e2  LAB_0d00e2: mov r4,0xd1fe
0d00e6  mov 0xd208,r4
0d00ea  LAB_0d00ea: jmpr cc_UC,0x0d00f4
0d00ec  LAB_0d00ec: mov r4,0xd1fe
0d00f0  mov 0xd208,r4
0d00f4  LAB_0d00f4: jnb 0xfd94.0x6,0x0d00fe
0d00f8  mov r6,0xd208
0d00fc  jmpr cc_UC,0x0d0100
0d00fe  LAB_0d00fe: mov r6,#0x0
0d0100  LAB_0d0100: jnb 0xfd60.0x9,0x0d010a
0d0104  mov r8,0x210e
0d0108  jmpr cc_UC,0x0d010e
0d010a  LAB_0d010a: mov r8,0x2110
0d010e  LAB_0d010e: cmp r8,0xc94c
0d0112  jmpr cc_NC,0x0d014c
0d0114  cmp r8,0x210c
0d0118  jmpr cc_NC,0x0d0146
0d011a  mov r12,0xc94c
0d011e  sub r12,r8
0d0120  mov r13,#0x3ff
0d0124  mov r14,0x210c
0d0128  sub r14,r8
0d012a  calls 0x098794
0d012e  mov [r0],r4
0d0130  cmp r4,#0x3ff
0d0134  jmpr cc_NC,0x0d013c
0d0136  jmpr cc_UC,0x0d0138
0d0138  LAB_0d0138: mov r4,[r0]
0d013a  jmpr cc_UC,0x0d0140
0d013c  LAB_0d013c: mov r4,#0x3ff
0d0140  LAB_0d0140: mov 0xd200,r4
0d0144  jmpr cc_UC,0x0d0150
0d0146  LAB_0d0146: mov 0xd200,0xff1c
0d014a  jmpr cc_UC,0x0d0150
0d014c  LAB_0d014c: mov 0xd200,0xff1c
0d0150  LAB_0d0150: jnb 0xfd60.0x8,0x0d016c
0d0154  mov r4,0xd20a
0d0158  cmp r4,0xd200
0d015c  jmpr cc_NC,0x0d0162
0d015e  jmpr cc_UC,0x0d0160
0d0160  LAB_0d0160: jmpr cc_UC,0x0d016a
0d0162  LAB_0d0162: mov r4,0xd200
0d0166  mov 0xd20a,r4
0d016a  LAB_0d016a: jmpr cc_UC,0x0d0174
0d016c  LAB_0d016c: mov r4,0xd200
0d0170  mov 0xd20a,r4
0d0174  LAB_0d0174: mov r4,0xc946
0d0178  jnb r4.0x2,0x0d0182
0d017c  mov [r0],0xd20a
0d0180  jmpr cc_UC,0x0d0186
0d0182  LAB_0d0182: mov r4,#0x0
0d0184  mov [r0],r4
0d0186  LAB_0d0186: mov r12,r6
0d0188  mov r13,0xd20c
0d018c  calls 0x09909e
0d0190  mov r8,r4
0d0192  cmp r8,0x1d68
0d0196  jmpr cc_ULE,0x0d019e
0d0198  mov r8,0xd20c
0d019c  jmpr cc_UC,0x0d01a0
0d019e  LAB_0d019e: mov r8,r6
0d01a0  LAB_0d01a0: mov 0xd20c,r6
0d01a4  mov r12,[r0]
0d01a6  mov r13,0xd20e
0d01aa  calls 0x09909e
0d01ae  mov r7,r4
0d01b0  cmp r7,0x1d6a
0d01b4  jmpr cc_ULE,0x0d01bc
0d01b6  mov r7,0xd20e
0d01ba  jmpr cc_UC,0x0d01be
0d01bc  LAB_0d01bc: mov r7,[r0]
0d01be  LAB_0d01be: mov 0xd20e,[r0]
0d01c2  cmp r8,0x1d5c
0d01c6  jmpr cc_ULE,0x0d01d0
0d01c8  mov r9,r8
0d01ca  sub r9,0x1d5c
0d01ce  jmpr cc_UC,0x0d01d2
0d01d0  LAB_0d01d0: mov r9,#0x0
0d01d2  LAB_0d01d2: cmp r9,0xd1fa
0d01d6  jmpr cc_ULE,0x0d01de
0d01d8  mov 0xd1fa,r9
0d01dc  jmpr cc_UC,0x0d01e8
0d01de  LAB_0d01de: cmp r8,0xd1fa
0d01e2  jmpr cc_NC,0x0d01e8
0d01e4  mov 0xd1fa,r8
0d01e8  LAB_0d01e8: cmp r7,0x1d5c
0d01ec  jmpr cc_ULE,0x0d01f6
0d01ee  mov r9,r7
0d01f0  sub r9,0x1d5c
0d01f4  jmpr cc_UC,0x0d01f8
0d01f6  LAB_0d01f6: mov r9,#0x0
0d01f8  LAB_0d01f8: cmp r9,0xd1fc
0d01fc  jmpr cc_ULE,0x0d0204
0d01fe  mov 0xd1fc,r9
0d0202  jmpr cc_UC,0x0d020e
0d0204  LAB_0d0204: cmp r7,0xd1fc
0d0208  jmpr cc_NC,0x0d020e
0d020a  mov 0xd1fc,r7
0d020e  LAB_0d020e: jnb 0xfdfe.0x7,0x0d0218
0d0212  mov r8,0xd1fc
0d0216  jmpr cc_UC,0x0d021c
0d0218  LAB_0d0218: mov r8,0xd1fa
0d021c  LAB_0d021c: jnb 0xfdfe.0x7,0x0d0224
0d0220  jnb 0xfdfe.0x8,0x0d022c
0d0224  LAB_0d0224: jnb 0xfdfe.0x8,0x0d0230
0d0228  jb 0xfdfe.0x7,0x0d0230
0d022c  LAB_0d022c: mov r7,#0x1
0d022e  jmpr cc_UC,0x0d0232
0d0230  LAB_0d0230: mov r7,#0x0
0d0232  LAB_0d0232: jb 0xfdfe.0x7,0x0d023a
0d0236  jnb 0xfdfe.0x8,0x0d0244
0d023a  LAB_0d023a: jb 0xfdfe.0x9,0x0d0244
0d023e  movbz r9,0x190c
0d0242  jmpr cc_UC,0x0d0248
0d0244  LAB_0d0244: movbz r9,0x190d
0d0248  LAB_0d0248: cmp r7,#0x0
0d024a  jmpr cc_EQ,0x0d0250
0d024c  jnb 0xfd60.0x4,0x0d025c
0d0250  LAB_0d0250: cmp r8,#0x0
0d0252  jmpr cc_EQ,0x0d0262
0d0254  movbz r4,0xe2d8
0d0258  cmp r4,r9
0d025a  jmpr cc_NC,0x0d0262
0d025c  LAB_0d025c: movb 0xe2d8,0xff1c
0d0260  jmpr cc_UC,0x0d0276
0d0262  LAB_0d0262: cmp r9,#0x0
0d0264  jmpr cc_EQ,0x0d0276
0d0266  cmp r8,#0x0
0d0268  jmpr cc_NE,0x0d0276
0d026a  movbz r4,0xe2d8
0d026e  cmp r4,r9
0d0270  jmpr cc_NC,0x0d0276
0d0272  subb 0xe2d8,0xff1e
0d0276  LAB_0d0276: cmp r7,#0x0
0d0278  jmpr cc_EQ,0x0d0280
0d027a  jmpr cc_UC,0x0d027c
0d027c  LAB_0d027c: movb RL4,#0x1
0d027e  jmpr cc_UC,0x0d0282
0d0280  LAB_0d0280: movb RL4,#0x0
0d0282  LAB_0d0282: cmpb RL4,#0x0
0d0284  bmovn 0xff10.0x6,0xff10.0x3
0d0288  bmov 0xfd60.0x4,0xff10.0x6
0d028c  movbz r4,0xe2d8
0d0290  cmp r4,r9
0d0292  jmpr cc_NC,0x0d029c
0d0294  cmp r7,#0x0
0d0296  jmpr cc_EQ,0x0d029c
0d0298  mov r9,#0x1
0d029a  jmpr cc_UC,0x0d029e
0d029c  LAB_0d029c: mov r9,#0x0
0d029e  LAB_0d029e: cmp r7,#0x0
0d02a0  jmpr cc_NE,0x0d02a6
0d02a2  jnb 0xfdfe.0x9,0x0d02aa
0d02a6  LAB_0d02a6: bset 0xfd60.0x1
0d02a8  jmpr cc_UC,0x0d02ac
0d02aa  LAB_0d02aa: bclr 0xfd60.0x1
0d02ac  LAB_0d02ac: jnb 0xfdfe.0x7,0x0d02b8
0d02b0  jnb 0xfdfe.0x8,0x0d02b8
0d02b4  bset 0xfd60.0x2
0d02b6  jmpr cc_UC,0x0d02ba
0d02b8  LAB_0d02b8: bclr 0xfd60.0x2
0d02ba  LAB_0d02ba: jb 0xfd60.0x2,0x0d02d6
0d02be  cmp r9,#0x0
0d02c0  jmpr cc_NE,0x0d02d6
0d02c2  jnb 0xfd60.0x1,0x0d02dc
0d02c6  jb 0xfd64.0x9,0x0d02d6
0d02ca  mov r4,0xc946
0d02ce  jb r4.0x3,0x0d02d6
0d02d2  jnb 0xfd1e.0x4,0x0d02dc
0d02d6  LAB_0d02d6: mov 0xd202,0xff1c
0d02da  jmpr cc_UC,0x0d0308
0d02dc  LAB_0d02dc: jnb 0xfdfe.0x9,0x0d0304
0d02e0  jb 0xfdfe.0x7,0x0d0304
0d02e4  jb 0xfdfe.0x8,0x0d0304
0d02e8  mov r4,0xd1fa
0d02ec  cmp r4,0xd1fc
0d02f0  jmpr cc_NC,0x0d02fa
0d02f2  jmpr cc_UC,0x0d02f4
0d02f4  LAB_0d02f4: mov r4,0xd1fa
0d02f8  jmpr cc_UC,0x0d02fe
0d02fa  LAB_0d02fa: mov r4,0xd1fc
0d02fe  LAB_0d02fe: mov 0xd202,r4
0d0302  jmpr cc_UC,0x0d0308
0d0304  LAB_0d0304: mov 0xd202,r8
0d0308  LAB_0d0308: cmp r7,#0x0
0d030a  jmpr cc_NE,0x0d0310
0d030c  jnb 0xfdfe.0x9,0x0d032a
0d0310  LAB_0d0310: mov r12,0xd210
0d0314  mov r13,0x1d6c
0d0318  calls 0x09854e
0d031c  mov r9,r4
0d031e  cmp r9,0xd202
0d0322  jmpr cc_ULE,0x0d032e
0d0324  mov r9,0xd202
0d0328  jmpr cc_UC,0x0d032e
0d032a  LAB_0d032a: mov r9,0xd202
0d032e  LAB_0d032e: mov 0xd210,r9
0d0332  cmp r7,#0x0
0d0334  jmpr cc_NE,0x0d033a
0d0336  jnb 0xfdfe.0x9,0x0d0344
0d033a  LAB_0d033a: cmp r9,0x1d6e
0d033e  jmpr cc_ULE,0x0d0344
0d0340  mov r9,0x1d6e
0d0344  LAB_0d0344: mov 0xd1f8,r9
0d0348  jb 0xfd62.0x7,0x0d0356
0d034c  mov r4,0xd212
0d0350  cmp r4,0xd1f8
0d0354  jmpr cc_C,0x0d035a
0d0356  LAB_0d0356: bclr 0xfd60.0x5
0d0358  jmpr cc_UC,0x0d0364
0d035a  LAB_0d035a: jb 0xfd62.0x7,0x0d0364
0d035e  jnb 0xfd60.0x3,0x0d0364
0d0362  bset 0xfd60.0x5
0d0364  LAB_0d0364: bmov 0xfd60.0x3,0xfd62.0x7
0d0368  jnb 0xfd62.0x7,0x0d0392
0d036c  mov r4,0xd1f8
0d0370  cmp r4,0xd212
0d0374  jmpr cc_C,0x0d0392
0d0376  mov r12,0xd212
0d037a  mov r13,0x1d70
0d037e  calls 0x09909e
0d0382  mov r7,r4
0d0384  cmp r7,#0x0
0d0386  jmpr cc_ULE,0x0d038e
0d0388  jmpr cc_UC,0x0d038a
0d038a  LAB_0d038a: mov r9,r7
0d038c  jmpr cc_UC,0x0d0390
0d038e  LAB_0d038e: mov r9,#0x0
0d0390  LAB_0d0390: jmpr cc_UC,0x0d0396
0d0392  LAB_0d0392: mov r9,0xd1f8
0d0396  LAB_0d0396: jnb 0xfd60.0x5,0x0d03b2
0d039a  mov r12,0xd212
0d039e  mov r13,0x1d72
0d03a2  calls 0x09854e
0d03a6  mov r7,r4
0d03a8  cmp r7,r9
0d03aa  jmpr cc_NC,0x0d03b2
0d03ac  jmpr cc_UC,0x0d03ae
0d03ae  LAB_0d03ae: mov r9,r7
0d03b0  jmpr cc_UC,0x0d03b2
0d03b2  LAB_0d03b2: mov 0xd212,r9
0d03b6  mov 0xd1f6,r9
0d03ba  mov r4,r9
0d03bc  shr r4,#0x2
0d03be  movb 0xe2d7,RL4
0d03c2  add r0,#0x2
0d03c4  mov r6,[r0+]
0d03c6  mov r7,[r0+]
0d03c8  mov r8,[r0+]
0d03ca  mov r9,[r0+]
0d03cc  rets
*/
