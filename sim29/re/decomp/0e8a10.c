// io_ubatt_plaus_task @ 0e8a10  (140 bytes)

/* Task 0x2B (30 ms, Q2): checks KL15 supply 0xFB4E in [0xF2162..0xF2160], main-relay supply 0xFB50
   in [0xF2166..0xF2164], and |0xFB4E-0xFB50| <= cal 0xF1940; sets supply fault flags 0xFD92.0..4 */

void io_ubatt_plaus_task(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  
  if (DAT_00f424 == '\0') {
    uVar3 = DAT_00fd92;
    DAT_00fd92 = uVar3 & 0xfffe;
    uVar3 = DAT_00fd92;
    DAT_00fd92 = uVar3 & 0xfffd;
  }
  else {
    DAT_00f424 = DAT_00f424 + -1;
    uVar3 = DAT_00fd92;
    if ((uVar3 & 4) == 0) {
      uVar3 = DAT_00fd92;
      DAT_00fd92 = uVar3 | 1;
    }
    else {
      uVar3 = DAT_00fd92;
      DAT_00fd92 = uVar3 & 0xfffe;
    }
  }
  uVar3 = v_mon_ped_flags2;
  if ((((uVar3 & 2) == 0) || (uVar3 = v_adc_kl15_avg, uVar3 <= c_ubatt_kl15_min)) ||
     (uVar3 = v_adc_kl15_avg, c_ubatt_kl15_max <= uVar3)) {
    uVar3 = DAT_00fd92;
    DAT_00fd92 = uVar3 & 0xfffd;
    uVar3 = DAT_00fd92;
    DAT_00fd92 = uVar3 & 0xffef;
    DAT_00f423 = 0;
    return;
  }
  if (DAT_00f423 < 4) {
    DAT_00f423 = DAT_00f423 + 1;
    return;
  }
  uVar3 = DAT_00fd92;
  DAT_00fd92 = uVar3 | 0x10;
  uVar3 = v_adc_mrel_avg;
  if ((c_ubatt_mrel_min <= uVar3) && (uVar3 = v_adc_mrel_avg, uVar3 <= c_ubatt_mrel_max)) {
    sVar1 = v_adc_kl15_avg;
    sVar2 = v_adc_mrel_avg;
    uVar3 = lib_abs_s16_rt(sVar1 - sVar2);
    if (uVar3 <= c_ubatt_mrel_diff_max) {
      return;
    }
  }
  DAT_00f424 = c_ubatt_plaus_deb;
  uVar3 = DAT_00fd92;
  if ((uVar3 & 2) == 0) {
    uVar3 = DAT_00fd92;
    DAT_00fd92 = uVar3 | 2;
    return;
  }
  uVar3 = DAT_00fd92;
  DAT_00fd92 = uVar3 | 4;
  uVar3 = DAT_00fd92;
  DAT_00fd92 = uVar3 | 8;
  return;
}


/* ---- disassembly ----
0e8a10  movb RL4,0xf424
0e8a14  cmpb RL4,#0x0
0e8a16  jmpr cc_EQ,0x0e8a2a
0e8a18  subb RL4,#0x1
0e8a1a  movb 0xf424,RL4
0e8a1e  jb 0xfd92.0x2,0x0e8a26
0e8a22  bset 0xfd92.0x0
0e8a24  jmpr cc_UC,0x0e8a2e
0e8a26  LAB_0e8a26: bclr 0xfd92.0x0
0e8a28  jmpr cc_UC,0x0e8a2e
0e8a2a  LAB_0e8a2a: bclr 0xfd92.0x0
0e8a2c  bclr 0xfd92.0x1
0e8a2e  LAB_0e8a2e: jnb 0xfd66.0x1,0x0e8a92
0e8a32  mov r4,0x2162
0e8a36  cmp r4,0xfb4e
0e8a3a  jmpr cc_NC,0x0e8a92
0e8a3c  mov r5,0xfb4e
0e8a40  cmp r5,0x2160
0e8a44  jmpr cc_NC,0x0e8a92
0e8a46  movb RL4,0xf423
0e8a4a  cmpb RL4,#0x4
0e8a4c  jmpr cc_C,0x0e8a8c
0e8a4e  bset 0xfd92.0x4
0e8a50  mov r4,0xfb50
0e8a54  cmp r4,0x2166
0e8a58  jmpr cc_C,0x0e8a76
0e8a5a  mov r4,0xfb50
0e8a5e  cmp r4,0x2164
0e8a62  jmpr cc_UGT,0x0e8a76
0e8a64  mov r12,0xfb4e
0e8a68  sub r12,0xfb50
0e8a6c  calls 0x0df434
0e8a70  cmp r4,0x1940
0e8a74  jmpr cc_ULE,0x0e8a9a
0e8a76  LAB_0e8a76: movb RL4,0x1e58
0e8a7a  movb 0xf424,RL4
0e8a7e  jnb 0xfd92.0x1,0x0e8a88
0e8a82  bset 0xfd92.0x2
0e8a84  bset 0xfd92.0x3
0e8a86  rets
0e8a88  LAB_0e8a88: bset 0xfd92.0x1
0e8a8a  rets
0e8a8c  LAB_0e8a8c: subb 0xf423,0xff1e
0e8a90  rets
0e8a92  LAB_0e8a92: movb 0xf423,0xff1c
0e8a96  bclr 0xfd92.0x1
0e8a98  bclr 0xfd92.0x4
0e8a9a  LAB_0e8a9a: rets
*/
