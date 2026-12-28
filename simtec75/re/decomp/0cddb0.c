// sens_pedal_task_10ms @ 0cddb0  (236 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* task 0x3D (10 ms): reads dual pedal ADCs 0xF9BC/0xF9BA, applies hysteresis (cal 0x703F0=0),
   scales with deadzones (0x703F8/0x703F9) -> 0xCB37/0xCB38, calls 0cdf7e */

void sens_pedal_task_10ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  
  v_pedal1_adc = DAT_00f9bc & 0x3ff;
  v_pedal2_adc = DAT_00f9ba & 0x3ff;
  uVar1 = lib_absdiff_u16(v_pedal1_adc_hyst);
  if (c_ped_hyst_adc <= uVar1) {
    v_pedal1_adc_hyst = v_pedal1_adc;
  }
  uVar1 = lib_absdiff_u16(v_pedal2_adc,_v_pedal2_adc_hyst);
  if (c_ped_hyst_adc <= uVar1) {
    _v_pedal2_adc_hyst = v_pedal2_adc;
  }
  if ((v_pedal1_kd_adc < v_pedal1_adc_hyst) && (v_pedal2_kd_adc < _v_pedal2_adc_hyst)) {
    PSW = PSW | 0x40;
  }
  else {
    PSW = PSW & 0xffbf;
  }
  v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0x7fff | ((PSW & 0x40) >> 6) << 0xf;
  uVar2 = lib_add_sat_u16((ushort)c_ped1_min_u8 << 2,c_ped1_bot_dead);
  sVar3 = lib_sub_sat_u16(v_pedal1_full_adc,uVar2);
  if (sVar3 == 0) {
    v_pedal1_pct = 0;
  }
  else {
    uVar2 = lib_sub_sat_u16(v_pedal1_adc_hyst,uVar2);
    v_pedal1_pct = lib_div_shl8_sat_u8(uVar2,sVar3);
  }
  uVar2 = lib_add_sat_u16((ushort)c_ped2_min_u8 << 2,c_ped2_bot_dead);
  sVar3 = lib_sub_sat_u16(v_pedal2_full_adc,uVar2);
  if (sVar3 == 0) {
    v_pedal2_pct = 0;
  }
  else {
    uVar2 = lib_sub_sat_u16(_v_pedal2_adc_hyst,uVar2);
    v_pedal2_pct = lib_div_shl8_sat_u8(uVar2,sVar3);
  }
  sens_pedal_select();
  return;
}


/* ---- disassembly ----
0cddb0  mov [-r0],r8
0cddb2  mov r12,0xf9bc
0cddb6  and r12,#0x3ff
0cddba  mov 0xe43e,r12
0cddbe  mov r13,0xf9ba
0cddc2  and r13,#0x3ff
0cddc6  mov 0xe440,r13
0cddca  mov r13,0xe44a
0cddce  calls 0x0a4ea8
0cddd2  movbz r8,0x3f0
0cddd6  cmp r4,r8
0cddd8  jmpr cc_C,0x0cdde2
0cddda  mov r8,0xe43e
0cddde  mov 0xe44a,r8
0cdde2  LAB_0cdde2: mov r12,0xe440
0cdde6  mov r13,0xe44c
0cddea  calls 0x0a4ea8
0cddee  movbz r8,0x3f0
0cddf2  cmp r4,r8
0cddf4  jmpr cc_C,0x0cddfe
0cddf6  mov r8,0xe440
0cddfa  mov 0xe44c,r8
0cddfe  LAB_0cddfe: mov r8,0xe44a
0cde02  cmp r8,0xe446
0cde06  jmpr cc_ULE,0x0cde16
0cde08  mov r8,0xe44c
0cde0c  cmp r8,0xe448
0cde10  jmpr cc_ULE,0x0cde16
0cde12  bset 0xff10.0x6
0cde14  jmpr cc_UC,0x0cde18
0cde16  LAB_0cde16: bclr 0xff10.0x6
0cde18  LAB_0cde18: bmov 0xfd64.0xf,0xff10.0x6
0cde1c  movbz r12,0x3f4
0cde20  shl r12,#0x2
0cde22  movbz r13,0x3f8
0cde26  calls 0x0a42e6
0cde2a  mov r8,r4
0cde2c  mov r12,0xe442
0cde30  mov r13,r8
0cde32  calls 0x0a4eb2
0cde36  mov r12,r4
0cde38  jmpr cc_NE,0x0cde40
0cde3a  movb 0xcb37,0xff1c
0cde3e  jmpr cc_UC,0x0cde58
0cde40  LAB_0cde40: mov [-r0],r12
0cde42  mov r12,0xe44a
0cde46  mov r13,r8
0cde48  calls 0x0a4eb2
0cde4c  mov r12,r4
0cde4e  mov r13,[r0+]
0cde50  calls 0x0a44e6
0cde54  movb 0xcb37,RL4
0cde58  LAB_0cde58: movbz r12,0x3f5
0cde5c  shl r12,#0x2
0cde5e  movbz r13,0x3f9
0cde62  calls 0x0a42e6
0cde66  mov r8,r4
0cde68  mov r12,0xe444
0cde6c  mov r13,r8
0cde6e  calls 0x0a4eb2
0cde72  mov r12,r4
0cde74  jmpr cc_NE,0x0cde7c
0cde76  movb 0xcb38,0xff1c
0cde7a  jmpr cc_UC,0x0cde94
0cde7c  LAB_0cde7c: mov [-r0],r12
0cde7e  mov r12,0xe44c
0cde82  mov r13,r8
0cde84  calls 0x0a4eb2
0cde88  mov r12,r4
0cde8a  mov r13,[r0+]
0cde8c  calls 0x0a44e6
0cde90  movb 0xcb38,RL4
0cde94  LAB_0cde94: calls 0x0cdf7e
0cde98  mov r8,[r0+]
0cde9a  rets
*/
