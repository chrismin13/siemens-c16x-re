// sys_pwr_hook_stop_kl15off @ 0dfa86  (126 bytes)

/* Engine off and ignition off: starts the after-run. Sets 100 ms timer 0xF628, whose end 0d4ef4
   stores the learned values and switches off: 10 = 1 s, or 0xE6DA x 10 when FD16.1 and bit 2 of
   0xF1DE are both 0, or 50 = 5 s when 0xCE0C.0 is set. Without FD82.14 (set by the ignition-off
   routine 0dfe0a) no timer is started. Ends with 0b11f8 (immobiliser) */

void sys_pwr_hook_stop_kl15off(void)

{
  knk_window_off();
  if ((v_sys_mode & 1) == 0) {
    sys_clear_fd88_0_3();
    fuel_cut_pattern();
    if (DAT_003d00 == -1) {
      if ((DAT_00fd82 & 0x4000) != 0) {
        v_afterrun_tmr = 10;
        imm_state_clear();
        goto LAB_0dfafe;
      }
    }
    else if ((DAT_00fd82 & 0x4000) != 0) {
      if (((DAT_00fd16 & 2) == 0) && ((short)(DAT_0731de & 4) >> 2 == 0)) {
        v_afterrun_tmr = lib_mul_sat_u16(v_afterrun_s,10);
        v_eng_flags3 = v_eng_flags3 | 0x2000;
      }
      else {
        v_afterrun_tmr = 10;
      }
      goto LAB_0dfafe;
    }
  }
  else if ((DAT_00fd82 & 0x4000) != 0) {
    v_afterrun_tmr = 0x32;
    goto LAB_0dfafe;
  }
  v_afterrun_tmr = 0;
  DAT_00e6d8 = 0;
  v_eng_flags3 = v_eng_flags3 & 0xdfff;
LAB_0dfafe:
  imm_stop_kl15off_hook();
  return;
}


/* ---- disassembly ----
0dfa86  calls 0x09b0d8
0dfa8a  movb RL1,0xce0c
0dfa8e  jb r1.0x0,0x0dfae6
0dfa92  calls 0x0d4fa6
0dfa96  calls 0x0bb0dc
0dfa9a  extp 0x0, #0x1
0dfa9e  movb RL1,0x3d00
0dfaa2  cmpb RL1,#0xff
0dfaa6  jmpr cc_EQ,0x0dfad6
0dfaa8  jnb 0xfd82.0xe,0x0dfaf4
0dfaac  jb 0xfd16.0x1,0x0dface
0dfab0  mov r12,#0xf1de
0dfab4  movb RL2,[r12]
0dfab6  and r2,#0x4
0dfab8  ashr r2,#0x2
0dfaba  jmpr cc_NE,0x0dface
0dfabc  mov r12,0xe6da
0dfac0  mov r13,#0xa
0dfac2  calls 0x0a4bfa
0dfac6  mov 0xf628,r4
0dfaca  bset 0xfd7e.0xd
0dfacc  jmpr cc_UC,0x0dfafe
0dface  LAB_0dface: mov r12,#0xa
0dfad0  mov 0xf628,r12
0dfad4  jmpr cc_UC,0x0dfafe
0dfad6  LAB_0dfad6: jnb 0xfd82.0xe,0x0dfaf4
0dfada  mov r12,#0xa
0dfadc  mov 0xf628,r12
0dfae0  calls 0x0b1452
0dfae4  jmpr cc_UC,0x0dfafe
0dfae6  LAB_0dfae6: jnb 0xfd82.0xe,0x0dfaf4
0dfaea  mov r12,#0x32
0dfaee  mov 0xf628,r12
0dfaf2  jmpr cc_UC,0x0dfafe
0dfaf4  LAB_0dfaf4: mov 0xf628,0xff1c
0dfaf8  mov 0xe6d8,0xff1c
0dfafc  bclr 0xfd7e.0xd
0dfafe  LAB_0dfafe: calls 0x0b11f8
0dfb02  rets
*/
