// ac_press_autodetect_100ms @ 0a4dec  (96 bytes)

/* 100 ms (0d29d4): when A/C disabled (0xFDF2.0==0) & 0xF2225==1, counts ACPS ADC > 14 (0xF17C0)
   over 10 samples (0xF18F9); >=5 (0xF18F8) sets 0xFD22.4 (ACPS present) and latches 0xFD22.5 */

void ac_press_autodetect_100ms(void)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar1 = v_diag_hist_flags;
  if (((((uVar1 & 1) == 0) && (uVar1 = v_mon_flags_fd22, (uVar1 & 4) == 0)) &&
      (uVar1 = DAT_00fdaa, (uVar1 & 0x4000) != 0)) &&
     ((c_ac_tq_mode == '\x01' && (uVar1 = v_mon_flags_fd22, (uVar1 & 0x20) == 0)))) {
    uVar1 = v_adc_ac_press;
    if (c_ac_press_adc_min < (uVar1 & 0x3ff)) {
      uVar2 = v_acps_det_hits;
      uVar2 = lib_add_sat_u8(uVar2,1);
      v_acps_det_hits = uVar2;
    }
    uVar2 = v_acps_det_total;
    bVar3 = lib_add_sat_u8(uVar2,1);
    v_acps_det_total = bVar3;
    if (c_acps_det_samples <= bVar3) {
      bVar3 = v_acps_det_hits;
      if (bVar3 < c_acps_det_min_hits) {
        uVar1 = v_mon_flags_fd22;
        v_mon_flags_fd22 = uVar1 & 0xffef;
      }
      else {
        uVar1 = v_mon_flags_fd22;
        v_mon_flags_fd22 = uVar1 | 0x10;
      }
      uVar1 = v_mon_flags_fd22;
      v_mon_flags_fd22 = uVar1 | 0x20;
    }
  }
  return;
}


/* ---- disassembly ----
0a4dec  mov [-r0],r9
0a4dee  jb 0xfdf2.0x0,0x0a4e48
0a4df2  jb 0xfd22.0x2,0x0a4e48
0a4df6  jnb 0xfdaa.0xe,0x0a4e48
0a4dfa  movb RL4,0x2225
0a4dfe  cmpb RL4,#0x1
0a4e00  jmpr cc_NE,0x0a4e48
0a4e02  jb 0xfd22.0x5,0x0a4e48
0a4e06  mov r9,0xf922
0a4e0a  and r9,#0x3ff
0a4e0e  cmp r9,0x17c0
0a4e12  jmpr cc_ULE,0x0a4e22
0a4e14  movbz r12,0xe09c
0a4e18  mov r13,#0x1
0a4e1a  calls 0x09853e
0a4e1e  movb 0xe09c,RL4
0a4e22  LAB_0a4e22: movbz r12,0xe09b
0a4e26  mov r13,#0x1
0a4e28  calls 0x09853e
0a4e2c  movb 0xe09b,RL4
0a4e30  cmpb RL4,0x18f9
0a4e34  jmpr cc_C,0x0a4e48
0a4e36  movb RL5,0xe09c
0a4e3a  cmpb RL5,0x18f8
0a4e3e  jmpr cc_C,0x0a4e44
0a4e40  bset 0xfd22.0x4
0a4e42  jmpr cc_UC,0x0a4e46
0a4e44  LAB_0a4e44: bclr 0xfd22.0x4
0a4e46  LAB_0a4e46: bset 0xfd22.0x5
0a4e48  LAB_0a4e48: mov r9,[r0+]
0a4e4a  rets
*/
