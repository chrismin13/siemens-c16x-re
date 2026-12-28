// fuel_start_factor_select @ 0ab2ce  (196 bytes)

/* picks 0xC1CC from the band factors by coolant; sets FD22.7/.8 (apply flags) below cal
   0x7020B/0x70208 */

void fuel_start_factor_select(void)

{
  undefined2 uVar1;
  
  if ((v_ect < c_start_band_fade_hi) && (c_start_band_a < v_ect)) {
    DAT_00c1cb = lib_div_shl8_sat_u8((ushort)v_ect - (ushort)c_start_band_a,
                                     (ushort)c_start_band_fade_hi - (ushort)c_start_band_a);
    DAT_00fd24 = DAT_00fd24 | 0x80;
    uVar1 = lib_mul_s16_u8_shr8(v_start_adapt_warm - 0x80,DAT_00c1cb);
    uVar1 = lib_sub_u16_s16_sat_u16(v_start_adapt_warm,uVar1);
    v_start_enrich_fac = lib_u16_to_u8_sat(uVar1);
  }
  else {
    DAT_00c1cb = 0;
    if (v_ect <= c_start_band_a) {
      if (c_start_band_b < v_ect) {
        DAT_00fd24 = DAT_00fd24 | 0x100;
        v_start_enrich_fac = v_start_adapt_warm;
      }
      else if (c_start_band_c < v_ect) {
        DAT_00fd24 = DAT_00fd24 | 0x200;
        v_start_enrich_fac = v_start_adapt_mild;
      }
      else {
        v_start_enrich_fac = v_start_adapt_cold;
        if (c_start_band_d < v_ect) {
          DAT_00fd24 = DAT_00fd24 | 0x400;
        }
        else {
          DAT_00fd24 = DAT_00fd24 | 0x800;
        }
      }
    }
  }
  if ((((DAT_00fd24 & 0x100) != 0) || ((DAT_00fd24 & 0x200) != 0)) || ((DAT_00fd24 & 0x400) != 0)) {
    if (v_ect < c_start_apply_ect_tc) {
      v_mon_faults_b = v_mon_faults_b | 0x80;
    }
    if (v_ect < c_start_apply_ect_ase) {
      v_mon_faults_b = v_mon_faults_b | 0x100;
    }
  }
  return;
}


/* ---- disassembly ----
0ab2ce  movb RL1,0xcb55
0ab2d2  cmpb RL1,0x209
0ab2d6  jmpr cc_NC,0x0ab31e
0ab2d8  cmpb RL1,0x20a
0ab2dc  jmpr cc_ULE,0x0ab31e
0ab2de  movbz r12,RL1
0ab2e0  movbz r13,0x20a
0ab2e4  sub r12,r13
0ab2e6  movbz r13,0x209
0ab2ea  movbz r14,0x20a
0ab2ee  sub r13,r14
0ab2f0  calls 0x0a44e6
0ab2f4  movb 0xc1cb,RL4
0ab2f8  bset 0xfd24.0x7
0ab2fa  movbz r12,0xc1d7
0ab2fe  sub r12,#0x80
0ab302  movbz r13,RL4
0ab304  calls 0x0a4970
0ab308  mov r13,r4
0ab30a  movbz r12,0xc1d7
0ab30e  calls 0x0a4eda
0ab312  mov r12,r4
0ab314  calls 0x0a4c94
0ab318  movb 0xc1cc,RL4
0ab31c  jmpr cc_UC,0x0ab36c
0ab31e  LAB_0ab31e: movb 0xc1cb,0xff1c
0ab322  movb RL1,0xcb55
0ab326  cmpb RL1,0x20a
0ab32a  jmpr cc_UGT,0x0ab36c
0ab32c  cmpb RL1,0x20e
0ab330  jmpr cc_ULE,0x0ab33e
0ab332  bset 0xfd24.0x8
0ab334  movb RL2,0xc1d7
0ab338  movb 0xc1cc,RL2
0ab33c  jmpr cc_UC,0x0ab36c
0ab33e  LAB_0ab33e: movb RL1,0xcb55
0ab342  cmpb RL1,0x20f
0ab346  jmpr cc_ULE,0x0ab354
0ab348  bset 0xfd24.0x9
0ab34a  movb RL2,0xc1d8
0ab34e  movb 0xc1cc,RL2
0ab352  jmpr cc_UC,0x0ab36c
0ab354  LAB_0ab354: movb RL1,0xc1d9
0ab358  movb 0xc1cc,RL1
0ab35c  movb RL2,0xcb55
0ab360  cmpb RL2,0x210
0ab364  jmpr cc_ULE,0x0ab36a
0ab366  bset 0xfd24.0xa
0ab368  jmpr cc_UC,0x0ab36c
0ab36a  LAB_0ab36a: bset 0xfd24.0xb
0ab36c  LAB_0ab36c: jb 0xfd24.0x8,0x0ab378
0ab370  jb 0xfd24.0x9,0x0ab378
0ab374  jnb 0xfd24.0xa,0x0ab390
0ab378  LAB_0ab378: movb RL1,0xcb55
0ab37c  cmpb RL1,0x20b
0ab380  jmpr cc_NC,0x0ab384
0ab382  bset 0xfd22.0x7
0ab384  LAB_0ab384: movb RL1,0xcb55
0ab388  cmpb RL1,0x208
0ab38c  jmpr cc_NC,0x0ab390
0ab38e  bset 0xfd22.0x8
0ab390  LAB_0ab390: rets
*/
