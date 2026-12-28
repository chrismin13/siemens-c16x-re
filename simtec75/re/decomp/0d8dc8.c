// lam_ready_task @ 0d8dc8  (170 bytes)

/* task 0x28 (100 ms): count down 0xE734->0xFD7E.7, 0xCBF9->0xFD7E.6, set front O2 ready bit
   0xF4C8.0 from 0xF4CA/0xF550 vs 0x7083C..44/0x706C8/0x707B6 (verified) */

void lam_ready_task(void)

{
  ushort uVar1;
  
  if ((v_eng_flags & 1) == 0) {
    if (((v_eng_flags3 & 0x80) == 0) && (v_o2_ready_tmr = v_o2_ready_tmr + -1, v_o2_ready_tmr == 0))
    {
      v_eng_flags3 = v_eng_flags3 | 0x80;
    }
    if (((v_eng_flags3 & 0x40) == 0) && (v_o2_heat_tmr = v_o2_heat_tmr + -1, v_o2_heat_tmr == '\0'))
    {
      v_eng_flags3 = v_eng_flags3 | 0x40;
    }
    if ((v_eng_flags3 & 0x40) != 0) {
      if (((DAT_0734c8 >> 1 & 1) == 0 && (DAT_00fdaa & 0x4000) == 0) && (DAT_00fdaa & 0x400) == 0) {
        if ((DAT_0734c8 & 1) != 0) {
          return;
        }
        if (((c_o2_up_rdy_v_lo <= DAT_0734ca) && (v_lam_o2_up_adc <= c_o2_up_rdy_v_hi)) &&
           (c_o2_up_rdy_ri_max <= DAT_073550)) {
          return;
        }
      }
      else {
        uVar1 = DAT_0734c8 | 2;
        if (v_exh_temp <= c_o2_up_diag_exhtemp_min) {
          DAT_0734c8 = DAT_0734c8 & 0xfffe | 2;
          return;
        }
        DAT_0734c8 = uVar1;
        if ((DAT_0734ca < c_o2_up_rdy_v_hi_flt) && (c_o2_up_rdy_v_lo_flt <= DAT_0734ca)) {
          return;
        }
      }
      DAT_0734c8 = DAT_0734c8 | 1;
    }
  }
  return;
}


/* ---- disassembly ----
0d8dc8  jb 0xfdbe.0x0,0x0d8e70
0d8dcc  jb 0xfd7e.0x7,0x0d8ddc
0d8dd0  add 0xe734,0xff1e
0d8dd4  mov r12,0xe734
0d8dd8  jmpr cc_NE,0x0d8ddc
0d8dda  bset 0xfd7e.0x7
0d8ddc  LAB_0d8ddc: jb 0xfd7e.0x6,0x0d8dec
0d8de0  addb 0xcbf9,0xff1e
0d8de4  movb RL1,0xcbf9
0d8de8  jmpr cc_NE,0x0d8dec
0d8dea  bset 0xfd7e.0x6
0d8dec  LAB_0d8dec: jnb 0xfd7e.0x6,0x0d8e70
0d8df0  mov r12,#0xf460
0d8df4  mov r13,r12
0d8df6  add r13,#0x68
0d8dfa  mov r14,[r13]
0d8dfc  shr r14,#0x1
0d8dfe  and r14,#0x1
0d8e00  mov r15,#0x0
0d8e02  bmov r15.0x0,0xfdaa.0xe
0d8e06  or r14,r15
0d8e08  mov r15,#0x0
0d8e0a  bmov r15.0x0,0xfdaa.0xa
0d8e0e  or r14,r15
0d8e10  jmpr cc_EQ,0x0d8e44
0d8e12  mov r14,[r13]
0d8e14  or r14,#0x2
0d8e16  mov [r13],r14
0d8e18  mov r14,0xe458
0d8e1c  cmp r14,0x7b6
0d8e20  jmpr cc_ULE,0x0d8e3a
0d8e22  mov r14,r12
0d8e24  add r14,#0x6a
0d8e28  mov r12,[r14]
0d8e2a  cmp r12,0x842
0d8e2e  jmpr cc_NC,0x0d8e6a
0d8e30  mov r12,[r14]
0d8e32  cmp r12,0x83c
0d8e36  jmpr cc_NC,0x0d8e70
0d8e38  jmpr cc_UC,0x0d8e6a
0d8e3a  LAB_0d8e3a: mov r12,[r13]
0d8e3c  and r12,#0xfffe
0d8e40  mov [r13],r12
0d8e42  rets
0d8e44  LAB_0d8e44: mov r14,[r13]
0d8e46  jb r14.0x0,0x0d8e70
0d8e4a  mov r14,r12
0d8e4c  add r14,#0x6a
0d8e50  mov r15,[r14]
0d8e52  cmp r15,0x83e
0d8e56  jmpr cc_C,0x0d8e6a
0d8e58  mov r14,[r14]
0d8e5a  cmp r14,0x844
0d8e5e  jmpr cc_UGT,0x0d8e6a
0d8e60  mov r14,[r12+#0xf0]
0d8e64  cmp r14,0x6c8
0d8e68  jmpr cc_NC,0x0d8e70
0d8e6a  LAB_0d8e6a: mov r12,[r13]
0d8e6c  or r12,#0x1
0d8e6e  mov [r13],r12
0d8e70  LAB_0d8e70: rets
*/
