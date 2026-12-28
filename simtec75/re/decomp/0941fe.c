// io_ubatt_eval @ 0941fe  (140 bytes)

/* Battery voltage and KL15 state, every 10 ms from 097fb8 (0d5040) and per segment while cranking:
   v_ubatt CD3A (copy CD3B) = F71A x 242 / 1024 in 0.1 V; F71A is the mean of 8 one-ms samples of
   ADC channel 14 (0a1bce to 0a1bf4). Sets FD8A.12 = U > 0x70417 (stock 0; nothing reads this bit),
   .13 = U >= 0x7041C (8.8 V), .14 = U >= 0x7041D (9.8 V), .11 = KL15 on. With KL15 off (FD8C.0)
   bits 11, 13 and 14 are cleared. If program and calibration do not match (CE0C.0) the limits are
   1.0 to 1.5 V instead */

void io_ubatt_eval(void)

{
  ushort uVar1;
  
  uVar1 = lib_mul_u16_shrn_sat(v_kl15_adc_avg,0xf2,8);
  v_ubatt = (byte)(uVar1 >> 2);
  v_ubatt_copy = v_ubatt;
  if ((v_sys_mode & 1) == 0) {
    if (v_ubatt <= c_ubatt_min) goto LAB_094240;
LAB_09423c:
    v_pwr_flags = v_pwr_flags | 0x1000;
  }
  else {
    if (0xf < v_ubatt) goto LAB_09423c;
LAB_094240:
    v_pwr_flags = v_pwr_flags & 0xefff;
  }
  if ((v_crk_flags & 1) != 0) {
    v_pwr_flags = v_pwr_flags & 0x97ff;
    return;
  }
  if ((v_sys_mode & 1) == 0) {
    if (v_ubatt < c_ubatt_flag13_v) {
      v_pwr_flags = v_pwr_flags & 0xdfff;
    }
    else {
      v_pwr_flags = v_pwr_flags | 0x2000;
    }
    if (v_ubatt < c_ubatt_ok_hi) goto LAB_09427e;
  }
  else {
    if (v_ubatt < 10) {
      v_pwr_flags = v_pwr_flags & 0xdfff;
LAB_09427e:
      v_pwr_flags = v_pwr_flags & 0xbfff;
      goto LAB_094286;
    }
    v_pwr_flags = v_pwr_flags | 0x2000;
  }
  v_pwr_flags = v_pwr_flags | 0x4000;
LAB_094286:
  v_pwr_flags = v_pwr_flags | 0x800;
  return;
}


/* ---- disassembly ----
0941fe  mov r12,0xf71a
094202  mov r13,#0xf2
094206  mov r14,#0x8
094208  calls 0x0a4b52
09420c  mov r12,r4
09420e  shr r12,#0x2
094210  mov r1,r12
094212  movb 0xcd3a,RL1
094216  movb RL1,0xcd3a
09421a  movb 0xcd3b,RL1
09421e  movb RL1,0xce0c
094222  jb r1.0x0,0x094232
094226  movb RL2,0xcd3a
09422a  cmpb RL2,0x417
09422e  jmpr cc_ULE,0x094240
094230  jmpr cc_UC,0x09423c
094232  LAB_094232: movb RL1,0xcd3a
094236  cmpb RL1,#0xf
09423a  jmpr cc_ULE,0x094240
09423c  LAB_09423c: bset 0xfd8a.0xc
09423e  jmpr cc_UC,0x094242
094240  LAB_094240: bclr 0xfd8a.0xc
094242  LAB_094242: jnb 0xfd8c.0x0,0x09424e
094246  bclr 0xfd8a.0xd
094248  bclr 0xfd8a.0xe
09424a  bclr 0xfd8a.0xb
09424c  rets
09424e  LAB_09424e: movb RL1,0xce0c
094252  jb r1.0x0,0x094272
094256  movb RL2,0xcd3a
09425a  cmpb RL2,0x41c
09425e  jmpr cc_NC,0x094264
094260  bclr 0xfd8a.0xd
094262  jmpr cc_UC,0x094266
094264  LAB_094264: bset 0xfd8a.0xd
094266  LAB_094266: movb RL1,0xcd3a
09426a  cmpb RL1,0x41d
09426e  jmpr cc_NC,0x094284
094270  jmpr cc_UC,0x09427e
094272  LAB_094272: movb RL1,0xcd3a
094276  cmpb RL1,#0xa
09427a  jmpr cc_NC,0x094282
09427c  bclr 0xfd8a.0xd
09427e  LAB_09427e: bclr 0xfd8a.0xe
094280  jmpr cc_UC,0x094286
094282  LAB_094282: bset 0xfd8a.0xd
094284  LAB_094284: bset 0xfd8a.0xe
094286  LAB_094286: bset 0xfd8a.0xb
094288  rets
*/
