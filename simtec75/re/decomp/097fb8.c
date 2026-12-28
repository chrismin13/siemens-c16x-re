// crk_sync_mgr @ 097fb8  (492 bytes)

/* Main start/stop state machine of the engine, called from task 0x22 (0d5040) and task 0x29. It
   measures the battery voltage, reacts to ignition on/off (0dfd7c, 0dfe06), then works through the
   6 states of 0xF3BE (jump table 0x9316C): 0 waiting for crank teeth, 1 cranking and not
   synchronised, 2 running, 3 ignition off and engine running down, 4 after-run, 5 outputs blocked
   because 0xCE0C is not 0. When the crank signal is lost (0xFD8C.3) it sets up crank, injection and
   ignition again and goes back to 0; with ignition off or blocked it parks the injectors and coils
    */

void crk_sync_mgr(void)

{
  bool bVar1;
  short sVar2;
  
  io_ubatt_eval();
  if ((v_pwr_flags & 0x800) == 0) {
    if ((v_sys_flags & 0x200) != 0) {
      v_sys_flags = v_sys_flags & 0xfdff;
      sys_pwr_hook_kl15_off();
    }
    sys_pwr_hook_kl15off_cyclic();
  }
  else {
    if ((v_sys_flags & 0x200) == 0) {
      v_sys_flags = v_sys_flags | 0x200;
      sys_pwr_hook_kl15_on();
    }
    sys_pwr_hook_kl15on_cyclic();
  }
  switch(v_crk_sync_state) {
  case 0:
    sys_pwr_hook_stopped_cyclic();
    if ((v_pwr_flags & 0x800) == 0) {
      crk_capture_stop();
      goto LAB_098014;
    }
    if (v_sys_mode == '\0') {
      if ((v_crk_flags & 8) != 0) {
        crk_capture_stop();
        inj_hw_off();
        ign_hw_off();
        sys_pwr_hook_resync0();
        inj_hw_init();
        ign_hw_init();
        crk_capture_init();
        goto LAB_0981a0;
      }
      if ((v_crk_flags & 0x10) == 0) goto LAB_0981a0;
      sys_pwr_hook_first_tooth();
      if ((v_crk_flags & 0x20) == 0) {
        v_crk_sync_state = 1;
        goto LAB_0981a0;
      }
LAB_0980ce:
      sys_pwr_hook_synced();
      goto LAB_09811e;
    }
    crk_capture_stop();
    inj_hw_off();
    ign_hw_off();
    sys_pwr_hook_0to5();
    break;
  case 1:
    sys_pwr_hook_crank_cyclic();
    if ((v_pwr_flags & 0x800) == 0) {
      crk_capture_stop();
      inj_hw_off();
      ign_hw_off();
      sys_pwr_hook_crank_kl15off();
      goto LAB_098148;
    }
    if (v_sys_mode == '\0') {
      if ((v_crk_flags & 8) == 0) {
        if ((v_crk_flags & 0x20) == 0) goto LAB_0981a0;
        goto LAB_0980ce;
      }
      inj_hw_off();
      ign_hw_off();
      sys_pwr_hook_crank_lost();
      goto LAB_098174;
    }
    crk_capture_stop();
    inj_hw_off();
    ign_hw_off();
    sys_pwr_hook_crank_lost();
    break;
  case 2:
    if (v_sys_mode == '\0') {
      if ((v_pwr_flags & 0x800) == 0) {
        sys_pwr_hook_run_kl15off();
        v_crk_sync_timer = -1;
        v_crk_sync_state = 3;
        goto LAB_0981a0;
      }
      if ((v_crk_flags & 8) == 0) goto LAB_0981a0;
      inj_hw_off();
      ign_hw_off();
      sys_pwr_hook_stall();
LAB_098174:
      inj_hw_init();
      ign_hw_init();
      crk_capture_init();
      v_crk_sync_state = 0;
      goto LAB_0981a0;
    }
    crk_capture_stop();
    inj_hw_off();
    ign_hw_off();
    sys_pwr_hook_stall();
    break;
  case 3:
    if ((v_pwr_flags & 0x800) != 0) {
      sys_pwr_hook_rundown_kl15on();
LAB_09811e:
      v_crk_sync_state = 2;
      goto LAB_0981a0;
    }
    if (((v_crk_flags & 8) == 0) &&
       (sVar2 = v_crk_sync_timer + -1, bVar1 = v_crk_sync_timer != 0, v_crk_sync_timer = sVar2,
       bVar1)) goto LAB_0981a0;
    crk_capture_stop();
    inj_hw_off();
    ign_hw_off();
    sys_pwr_hook_rundown_end();
    goto LAB_098148;
  case 4:
    sys_pwr_hook_afterrun_cyclic();
    if (((v_pwr_flags & 0x800) == 0) || ((v_sys_flags & 0x100) != 0)) goto LAB_0981a0;
    sys_pwr_hook_afterrun_kl15on();
    if (v_sys_mode == '\0') goto LAB_098174;
    break;
  case 5:
    sys_pwr_hook_state5_cyclic();
    if ((v_pwr_flags & 0x800) != 0) {
      if (v_sys_mode != '\0') goto LAB_0981a0;
      inj_hw_off();
      ign_hw_off();
      sys_pwr_hook_5to0();
      goto LAB_098174;
    }
LAB_098014:
    inj_hw_off();
    ign_hw_off();
    sys_pwr_hook_stop_kl15off();
LAB_098148:
    v_crk_sync_state = 4;
    goto LAB_0981a0;
  default:
    crk_capture_stop();
    inj_hw_off();
    ign_hw_off();
    sys_pwr_hook_bad_state();
  }
  sys_trapvec_68();
  sys_trapvec_69();
  v_crk_sync_state = 5;
LAB_0981a0:
  v_sys_flags = v_sys_flags & 0xff7f;
  return;
}


/* ---- disassembly ----
097fb8  calls 0x0941fe
097fbc  jb 0xfd8a.0xb,0x097fd0
097fc0  jnb 0xfd96.0x9,0x097fca
097fc4  bclr 0xfd96.0x9
097fc6  calls 0x0dfe06
097fca  LAB_097fca: calls 0x0dfd7a
097fce  jmpr cc_UC,0x097fde
097fd0  LAB_097fd0: jb 0xfd96.0x9,0x097fda
097fd4  bset 0xfd96.0x9
097fd6  calls 0x0dfd7c
097fda  LAB_097fda: calls 0x0dfd78
097fde  LAB_097fde: movb RL1,0xf3be
097fe2  cmpb RL1,#0x5
097fe4  default: jmpa cc_UGT,0x098186
097fe8  movbz r12,RL1
097fea  shl r12,#0x1
097fec  add r12,#0xb16c
097ff0  mov r12,[r12]
097ff2  switchD: jmpi cc_UC,[r12]
097ff4  caseD_5: calls 0x0dfd6c
097ff8  jnb 0xfd8a.0xb,0x098014
097ffc  movb RL1,0xce0c
098000  jmpa cc_NE,0x0981a0
098004  jmpa cc_UC,0x098168
098008  caseD_0: calls 0x0dfcbc
09800c  caseD_eb: jb 0xfd8a.0xb,0x098024
098010  calls 0x094396
098014  LAB_098014: calls 0x095f7e
098018  calls 0x095c94
09801c  calls 0x0dfa86
098020  caseD_a3: jmpa cc_UC,0x098148
098024  LAB_098024: movb RL1,0xce0c
098028  jmpr cc_EQ,0x09803e
09802a  calls 0x094396
09802e  calls 0x095f7e
098032  calls 0x095c94
098036  calls 0x0dfb46
09803a  jmpa cc_UC,0x098196
09803e  LAB_09803e: jnb 0xfd8c.0x3,0x098062
098042  calls 0x094396
098046  calls 0x095f7e
09804a  calls 0x095c94
09804e  calls 0x0dfb2a
098052  calls 0x095eda
098056  calls 0x095c02
09805a  calls 0x0942c8
09805e  jmpa cc_UC,0x0981a0
098062  LAB_098062: jb 0xfd8c.0x4,0x09806a
098066  jmpa cc_UC,0x0981a0
09806a  LAB_09806a: calls 0x0dfb04
09806e  jb 0xfd8c.0x5,0x0980ce
098072  movb RL1,#0x1
098074  movb 0xf3be,RL1
098078  jmpa cc_UC,0x0981a0
09807c  caseD_1: calls 0x0dfd3a
098080  jb 0xfd8a.0xb,0x098098
098084  calls 0x094396
098088  calls 0x095f7e
09808c  calls 0x095c94
098090  calls 0x0dfb4c
098094  jmpa cc_UC,0x098148
098098  LAB_098098: movb RL1,0xce0c
09809c  jmpr cc_EQ,0x0980b2
09809e  calls 0x094396
0980a2  calls 0x095f7e
0980a6  calls 0x095c94
0980aa  calls 0x0dfbae
0980ae  jmpa cc_UC,0x098196
0980b2  LAB_0980b2: jnb 0xfd8c.0x3,0x0980c6
0980b6  calls 0x095f7e
0980ba  calls 0x095c94
0980be  calls 0x0dfbae
0980c2  jmpa cc_UC,0x098174
0980c6  LAB_0980c6: jb 0xfd8c.0x5,0x0980ce
0980ca  jmpa cc_UC,0x0981a0
0980ce  LAB_0980ce: calls 0x0dfba4
0980d2  jmpr cc_UC,0x09811e
0980d4  caseD_2: movb RL1,0xce0c
0980d8  jmpr cc_EQ,0x0980ee
0980da  calls 0x094396
0980de  calls 0x095f7e
0980e2  calls 0x095c94
0980e6  calls 0x0dfbd8
0980ea  jmpa cc_UC,0x098196
0980ee  LAB_0980ee: jb 0xfd8a.0xb,0x098104
0980f2  calls 0x0dfc12
0980f6  mov 0xf986,0xff1e
0980fa  movb RL1,#0x3
0980fc  movb 0xf3be,RL1
098100  jmpa cc_UC,0x0981a0
098104  LAB_098104: jnb 0xfd8c.0x3,0x0981a0
098108  calls 0x095f7e
09810c  calls 0x095c94
098110  calls 0x0dfbd8
098114  jmpr cc_UC,0x098174
098116  caseD_3: jnb 0xfd8a.0xb,0x098128
09811a  calls 0x0dfc80
09811e  LAB_09811e: movb RL1,#0x2
098120  movb 0xf3be,RL1
098124  jmpa cc_UC,0x0981a0
098128  LAB_098128: jb 0xfd8c.0x3,0x098138
09812c  mov r12,0xf986
098130  add 0xf986,0xff1e
098134  cmp r12,#0x0
098136  jmpr cc_NE,0x0981a0
098138  LAB_098138: calls 0x094396
09813c  calls 0x095f7e
098140  calls 0x095c94
098144  calls 0x0dfc24
098148  LAB_098148: movb RL1,#0x4
09814a  movb 0xf3be,RL1
09814e  jmpr cc_UC,0x0981a0
098150  caseD_4: calls 0x0dfd40
098154  jnb 0xfd8a.0xb,0x0981a0
098158  jb 0xfd96.0x8,0x0981a0
09815c  calls 0x0dfc92
098160  movb RL1,0xce0c
098164  jmpr cc_EQ,0x098174
098166  jmpr cc_UC,0x098196
098168  LAB_098168: calls 0x095f7e
09816c  calls 0x095c94
098170  calls 0x0dfb38
098174  LAB_098174: calls 0x095eda
098178  calls 0x095c02
09817c  calls 0x0942c8
098180  movb 0xf3be,0xff1c
098184  jmpr cc_UC,0x0981a0
098186  LAB_098186: calls 0x094396
09818a  calls 0x095f7e
09818e  calls 0x095c94
098192  calls 0x0dfd6e
098196  LAB_098196: trap #0x0001a0
098198  trap #0x0001a4
09819a  movb RL1,#0x5
09819c  movb 0xf3be,RL1
0981a0  LAB_0981a0: bclr 0xfd96.0x7
0981a2  rets
*/
