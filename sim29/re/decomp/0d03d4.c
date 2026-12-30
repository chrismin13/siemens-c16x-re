// sens_pedal_kickdn_10ms @ 0d03d4  (110 bytes)

/* Task 0x15 (10 ms): evaluates AT kickdown flag 0xFD60.6/.7 from APP1 0xD206 > 0xF1990 & APP2
   0xC94C > 0xF2112 (hyst 0xF1984/0xF2106) when AT bit 0xFDF4.3 set */

void sens_pedal_kickdn_10ms(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = v_app1_pwm_duty;
  if (((c_app1_pwm_kickdn < uVar3) && (uVar3 = DAT_00c94c, c_app2_adc_kickdn < uVar3)) &&
     (uVar3 = v_sys_cfg_flags, (uVar3 & 8) != 0)) {
    uVar3 = v_pedal_flags_a;
    v_pedal_flags_a = uVar3 | 0x40;
  }
  else {
    uVar3 = v_pedal_flags_a;
    v_pedal_flags_a = uVar3 & 0xffbf;
  }
  if (c_app1_pwm_kick_hys < c_app1_pwm_kickdn) {
    uVar3 = c_app1_pwm_kickdn - c_app1_pwm_kick_hys;
  }
  else {
    uVar3 = 0;
  }
  if (c_app2_adc_kick_hys < c_app2_adc_kickdn) {
    uVar4 = c_app2_adc_kickdn - c_app2_adc_kick_hys;
  }
  else {
    uVar4 = 0;
  }
  uVar1 = v_pedal_flags_a;
  if ((((uVar1 & 0x100) == 0) && (uVar1 = v_pedal_flags_a, (uVar1 & 0x200) == 0)) &&
     (uVar1 = v_pedal_flags_a, (uVar1 & 0x40) != 0)) {
    uVar3 = v_pedal_flags_a;
    v_pedal_flags_a = uVar3 | 0x80;
    return;
  }
  uVar1 = v_pedal_flags_a;
  if (((uVar1 & 0x100) == 0) && (uVar1 = v_pedal_flags_a, (uVar1 & 0x200) == 0)) {
    uVar1 = v_app1_pwm_duty;
    uVar2 = v_app1_pwm_duty;
    if (uVar3 == uVar2 || uVar3 < uVar1) {
      return;
    }
    uVar3 = DAT_00c94c;
    uVar1 = DAT_00c94c;
    if (uVar4 == uVar1 || uVar4 < uVar3) {
      return;
    }
  }
  uVar3 = v_pedal_flags_a;
  v_pedal_flags_a = uVar3 & 0xff7f;
  return;
}


/* ---- disassembly ----
0d03d4  mov r4,0xd206
0d03d8  cmp r4,0x1990
0d03dc  jmpr cc_ULE,0x0d03f0
0d03de  mov r5,0xc94c
0d03e2  cmp r5,0x2112
0d03e6  jmpr cc_ULE,0x0d03f0
0d03e8  jnb 0xfdf4.0x3,0x0d03f0
0d03ec  bset 0xfd60.0x6
0d03ee  jmpr cc_UC,0x0d03f2
0d03f0  LAB_0d03f0: bclr 0xfd60.0x6
0d03f2  LAB_0d03f2: mov r4,0x1990
0d03f6  cmp r4,0x1984
0d03fa  jmpr cc_ULE,0x0d0404
0d03fc  mov r12,r4
0d03fe  sub r12,0x1984
0d0402  jmpr cc_UC,0x0d0406
0d0404  LAB_0d0404: mov r12,#0x0
0d0406  LAB_0d0406: mov r4,0x2112
0d040a  cmp r4,0x2106
0d040e  jmpr cc_ULE,0x0d0418
0d0410  mov r13,r4
0d0412  sub r13,0x2106
0d0416  jmpr cc_UC,0x0d041a
0d0418  LAB_0d0418: mov r13,#0x0
0d041a  LAB_0d041a: jb 0xfd60.0x8,0x0d042a
0d041e  jb 0xfd60.0x9,0x0d042a
0d0422  jnb 0xfd60.0x6,0x0d042a
0d0426  bset 0xfd60.0x7
0d0428  rets
0d042a  LAB_0d042a: jb 0xfd60.0x8,0x0d043e
0d042e  jb 0xfd60.0x9,0x0d043e
0d0432  cmp r12,0xd206
0d0436  jmpr cc_ULE,0x0d0440
0d0438  cmp r13,0xc94c
0d043c  jmpr cc_ULE,0x0d0440
0d043e  LAB_0d043e: bclr 0xfd60.0x7
0d0440  LAB_0d0440: rets
*/
