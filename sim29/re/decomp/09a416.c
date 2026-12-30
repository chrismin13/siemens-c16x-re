// sys_ecu_state_sm @ 09a416  (584 bytes)

/* ECU operating-mode state machine (v_ecu_state 0xC04D: 0=KL15 on/stopped, 1=cranking, 2=running,
   3=KL15 off while spinning, 4=after-run, 5=actuator test mode 0xF425!=0): coordinates
   crk/ign/inj/PWM/APP1/knock HW across state transitions (segment 0d2714 & 10 ms 0d27d6) */

void sys_ecu_state_sm(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = v_ecu_state;
  switch(uVar1) {
  case 0:
    uVar2 = DAT_00fdaa;
    if ((uVar2 & 0x1000) == 0) {
      crk_capture_stop();
      io_pwm_stop();
      inj_hw_off();
      inj_prime_enable();
      io_cc28_app1_stop();
      sys_kl15_off_hook();
      v_ecu_state = 4;
    }
    else {
      uVar2 = v_crk_sync_flags;
      if ((uVar2 & 0x100) == 0) {
        if (DAT_00f425 == '\0') {
          uVar2 = v_crk_sync_flags;
          if ((uVar2 & 0x80) != 0) {
            ign_hw_off();
            inj_hw_off();
            ign_hw_init();
            inj_hw_init();
            crk_capture_init();
          }
        }
        else {
          ign_hw_off();
          inj_hw_off();
          inj_prime_enable();
          crk_capture_init();
          v_ecu_state = 5;
        }
      }
      else {
        sys_crank_start_hook();
        uVar2 = v_crk_sync_flags;
        if ((uVar2 & 0x200) == 0) {
          v_ecu_state = 1;
        }
        else {
          v_ecu_state = 2;
        }
      }
    }
    break;
  case 1:
    uVar2 = DAT_00fdaa;
    if ((uVar2 & 0x1000) == 0) {
      crk_capture_stop();
      io_pwm_stop();
      inj_hw_off();
      inj_prime_enable();
      io_cc28_app1_stop();
      sys_kl15_off_hook();
      sys_eng_stop_hook();
      v_ecu_state = 4;
    }
    else {
      uVar2 = v_crk_sync_flags;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = v_crk_sync_flags;
        if ((uVar2 & 0x80) != 0) {
          ign_coil_fault_decay(0x80);
          ign_hw_off();
          inj_hw_off();
          ign_hw_init();
          inj_hw_init();
          crk_capture_init();
          sys_eng_stop_hook();
          v_ecu_state = 0;
        }
      }
      else {
        v_ecu_state = 2;
      }
    }
    break;
  case 2:
    uVar2 = DAT_00fdaa;
    if ((uVar2 & 0x1000) == 0) {
      sys_kl15_off_run_flags();
      io_pwm_stop();
      io_cc28_app1_stop();
      sys_kl15_off_hook();
      v_ecu_state = 3;
    }
    else {
      uVar2 = v_crk_sync_flags;
      if ((uVar2 & 0x80) != 0) {
        ign_coil_fault_decay(0x80);
        ign_hw_off();
        inj_hw_off();
        ign_hw_init();
        inj_hw_init();
        crk_capture_init();
        knk_window_hw_stop();
        sys_eng_stop_hook();
        v_ecu_state = 0;
      }
    }
    break;
  case 3:
    uVar2 = DAT_00fdaa;
    if ((uVar2 & 0x1000) == 0) {
      uVar2 = v_crk_sync_flags;
      if ((uVar2 & 0x80) != 0) {
        inj_hw_off();
        uVar2 = DAT_00fd9e;
        DAT_00fd9e = uVar2 & 0xfff7;
        uVar2 = DAT_00fd9e;
        DAT_00fd9e = uVar2 & 0xffef;
        inj_prime_enable();
        sys_eng_stop_hook();
        v_ecu_state = 4;
      }
    }
    else {
      sys_kl15_on_run_flags();
      io_pwm_init();
      io_cc28_app1_init();
      sys_kl15_on_init_all();
      v_ecu_state = 2;
    }
    break;
  case 4:
    uVar2 = DAT_00fdaa;
    if (((uVar2 & 0x1000) != 0) && (uVar2 = DAT_00fd92, (uVar2 & 0x80) == 0)) {
      if (DAT_00f425 == '\0') {
        ign_coil_fault_decay(0x80);
        ign_hw_off();
        ign_hw_init();
        inj_hw_init();
        crk_capture_init();
        knk_window_hw_stop();
        io_pwm_init();
        io_cc28_app1_init();
        sys_kl15_on_init_all();
        v_ecu_state = 0;
      }
      else {
        io_pwm_init();
        io_cc28_app1_init();
        sys_kl15_on_init_all();
        v_ecu_state = 5;
      }
    }
    break;
  case 5:
    uVar2 = DAT_00fdaa;
    if ((uVar2 & 0x1000) == 0) {
      io_pwm_stop();
      io_cc28_app1_stop();
      sys_kl15_off_hook();
      v_ecu_state = 4;
    }
    else if (DAT_00f425 == '\0') {
      ign_coil_fault_decay(0x80);
      ign_hw_off();
      ign_hw_init();
      inj_hw_init();
      crk_capture_init();
      knk_window_hw_stop();
      v_ecu_state = 0;
    }
    break;
  default:
    crk_capture_stop();
    crk_capture_init();
    inj_hw_off();
    ign_hw_off();
    ign_hw_init();
    knk_window_hw_stop();
    inj_prime_enable();
    v_ecu_state = 0;
  }
  uVar2 = DAT_00fd92;
  DAT_00fd92 = uVar2 & 0xffbf;
  return;
}


/* ---- disassembly ----
09a416  movb RL4,0xc04d
09a41a  cmpb RL4,#0x5
09a41c  default: jmpa cc_UGT,0x09a63a
09a420  movbz r4,RL4
09a422  shl r4,#0x1
09a424  add r4,#0x49e8
09a428  mov r4,[r4]
09a42a  switchD: jmpi cc_UC,[r4]
09a42c  caseD_5: jb 0xfdaa.0xc,0x09a446
09a430  calls 0x0e859c
09a434  calls 0x0e82ea
09a438  calls 0x0ddc80
09a43c  movb RL4,#0x4
09a43e  movb 0xc04d,RL4
09a442  jmpa cc_UC,0x09a65a
09a446  LAB_09a446: movb RL4,0xf425
09a44a  cmpb RL4,#0x0
09a44c  jmpa cc_NE,0x09a65a
09a450  mov r12,#0x80
09a454  calls 0x0e6340
09a458  calls 0x0e621e
09a45c  calls 0x0e61d6
09a460  calls 0x0e6586
09a464  calls 0x0e5dcc
09a468  calls 0x0e68ac
09a46c  movb 0xc04d,0xff1c
09a470  jmpa cc_UC,0x09a65a
09a474  caseD_0: jb 0xfdaa.0xc,0x09a49a
09a478  calls 0x0e5ebc
09a47c  calls 0x0e859c
09a480  calls 0x0e6634
09a484  calls 0x0e6698
09a488  calls 0x0e82ea
09a48c  calls 0x0ddc80
09a490  movb RL4,#0x4
09a492  movb 0xc04d,RL4
09a496  jmpa cc_UC,0x09a65a
09a49a  LAB_09a49a: jnb 0xfdd4.0x8,0x09a4ba
09a49e  calls 0x0ddd88
09a4a2  jnb 0xfdd4.0x9,0x09a4b0
09a4a6  movb RL4,#0x2
09a4a8  movb 0xc04d,RL4
09a4ac  jmpa cc_UC,0x09a65a
09a4b0  LAB_09a4b0: movb RL4,#0x1
09a4b2  movb 0xc04d,RL4
09a4b6  jmpa cc_UC,0x09a65a
09a4ba  LAB_09a4ba: movb RL4,0xf425
09a4be  cmpb RL4,#0x0
09a4c0  jmpr cc_EQ,0x09a4dc
09a4c2  calls 0x0e621e
09a4c6  calls 0x0e6634
09a4ca  calls 0x0e6698
09a4ce  calls 0x0e5dcc
09a4d2  movb RL4,#0x5
09a4d4  movb 0xc04d,RL4
09a4d8  jmpa cc_UC,0x09a65a
09a4dc  LAB_09a4dc: jb 0xfdd4.0x7,0x09a4e4
09a4e0  jmpa cc_UC,0x09a65a
09a4e4  LAB_09a4e4: calls 0x0e621e
09a4e8  calls 0x0e6634
09a4ec  calls 0x0e61d6
09a4f0  calls 0x0e6586
09a4f4  calls 0x0e5dcc
09a4f8  jmpa cc_UC,0x09a65a
09a4fc  caseD_1: jb 0xfdaa.0xc,0x09a526
09a500  calls 0x0e5ebc
09a504  calls 0x0e859c
09a508  calls 0x0e6634
09a50c  calls 0x0e6698
09a510  calls 0x0e82ea
09a514  calls 0x0ddc80
09a518  calls 0x0ddcb2
09a51c  movb RL4,#0x4
09a51e  movb 0xc04d,RL4
09a522  jmpa cc_UC,0x09a65a
09a526  LAB_09a526: jnb 0xfdd4.0x9,0x09a534
09a52a  movb RL4,#0x2
09a52c  movb 0xc04d,RL4
09a530  jmpa cc_UC,0x09a65a
09a534  LAB_09a534: jb 0xfdd4.0x7,0x09a53c
09a538  jmpa cc_UC,0x09a65a
09a53c  LAB_09a53c: mov r12,#0x80
09a540  calls 0x0e6340
09a544  calls 0x0e621e
09a548  calls 0x0e6634
09a54c  calls 0x0e61d6
09a550  calls 0x0e6586
09a554  calls 0x0e5dcc
09a558  calls 0x0ddcb2
09a55c  movb 0xc04d,0xff1c
09a560  jmpa cc_UC,0x09a65a
09a564  caseD_2: jb 0xfdaa.0xc,0x09a582
09a568  calls 0x09a690
09a56c  calls 0x0e859c
09a570  calls 0x0e82ea
09a574  calls 0x0ddc80
09a578  movb RL4,#0x3
09a57a  movb 0xc04d,RL4
09a57e  jmpa cc_UC,0x09a65a
09a582  LAB_09a582: jnb 0xfdd4.0x7,0x09a65a
09a586  mov r12,#0x80
09a58a  calls 0x0e6340
09a58e  calls 0x0e621e
09a592  calls 0x0e6634
09a596  calls 0x0e61d6
09a59a  calls 0x0e6586
09a59e  calls 0x0e5dcc
09a5a2  calls 0x0e68ac
09a5a6  calls 0x0ddcb2
09a5aa  movb 0xc04d,0xff1c
09a5ae  jmpr cc_UC,0x09a65a
09a5b0  caseD_3: jnb 0xfdaa.0xc,0x09a5cc
09a5b4  calls 0x09a69e
09a5b8  calls 0x0e839c
09a5bc  calls 0x0e82aa
09a5c0  calls 0x0ddb62
09a5c4  movb RL4,#0x2
09a5c6  movb 0xc04d,RL4
09a5ca  jmpr cc_UC,0x09a65a
09a5cc  LAB_09a5cc: jnb 0xfdd4.0x7,0x09a65a
09a5d0  calls 0x0e6634
09a5d4  bclr 0xfd9e.0x3
09a5d6  bclr 0xfd9e.0x4
09a5d8  calls 0x0e6698
09a5dc  calls 0x0ddcb2
09a5e0  movb RL4,#0x4
09a5e2  movb 0xc04d,RL4
09a5e6  jmpr cc_UC,0x09a65a
09a5e8  caseD_4: jnb 0xfdaa.0xc,0x09a65a
09a5ec  jb 0xfd92.0x7,0x09a65a
09a5f0  movb RL4,0xf425
09a5f4  cmpb RL4,#0x0
09a5f6  jmpr cc_EQ,0x09a60c
09a5f8  calls 0x0e839c
09a5fc  calls 0x0e82aa
09a600  calls 0x0ddb62
09a604  movb RL4,#0x5
09a606  movb 0xc04d,RL4
09a60a  jmpr cc_UC,0x09a65a
09a60c  LAB_09a60c: mov r12,#0x80
09a610  calls 0x0e6340
09a614  calls 0x0e621e
09a618  calls 0x0e61d6
09a61c  calls 0x0e6586
09a620  calls 0x0e5dcc
09a624  calls 0x0e68ac
09a628  calls 0x0e839c
09a62c  calls 0x0e82aa
09a630  calls 0x0ddb62
09a634  movb 0xc04d,0xff1c
09a638  jmpr cc_UC,0x09a65a
09a63a  LAB_09a63a: calls 0x0e5ebc
09a63e  calls 0x0e5dcc
09a642  calls 0x0e6634
09a646  calls 0x0e621e
09a64a  calls 0x0e61d6
09a64e  calls 0x0e68ac
09a652  calls 0x0e6698
09a656  movb 0xc04d,0xff1c
09a65a  LAB_09a65a: bclr 0xfd92.0x6
09a65c  rets
*/
