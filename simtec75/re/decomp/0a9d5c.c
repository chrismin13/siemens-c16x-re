// cool_temp_rat_check @ 0a9d5c  (296 bytes)

/* once per drive, 1 s calls: looks for a thermostat that is stuck open. After the run time of map
   0x9093C it fails if engine and radiator-outlet coolant are within 1.5 K of each other; otherwise
   it waits until the radiator outlet has risen 25.5 K since start and fails if the engine coolant
   is still below c_rat_ect_max then. CORRECTS cool_temp_rat_check in 26_temps_losses.tsv: 0xC1B2 =
   1 is the FAILED result, cool_thst_diag turns it into symptom 4 of fault 0x68 (0b5d5e) */

void cool_temp_rat_check(void)

{
  ushort uVar1;
  ushort uVar2;
  
  if ((v_mon_faults_a & 0x80) != 0) {
    if (DAT_00cc62 != -1) {
      DAT_00cc62 = DAT_00cc62 + 1;
    }
    if (((v_eng_flags & 0x20) != 0) && (DAT_00cc64 != 0xffff)) {
      DAT_00cc64 = DAT_00cc64 + 1;
    }
    if (((v_mon_faults_a & 0x400) == 0) &&
       (uVar2 = lib_step1d_u16_x8(0x893c,v_ect_start), uVar2 < v_run_time_100ms)) {
      if (((short)((ushort)v_ect - (ushort)c_rat_ect_tol) < (short)(v_ect2 - 0x40)) &&
         ((short)(v_ect2 - 0x40) < (short)((ushort)v_ect + (ushort)c_rat_ect_tol + -0x80))) {
        v_thst_stuck_open = '\x01';
        if ((v_drv_flags2 & 0x40) != 0) {
          v_mon_faults_a = v_mon_faults_a | 0x100;
        }
      }
      else {
        v_thst_stuck_open = '\0';
        v_mon_faults_a = v_mon_faults_a | 0x400;
      }
    }
    if ((v_mon_faults_a & 0x400) != 0) {
      if ((v_thst_stuck_open == '\0') &&
         (((((v_mon_faults_a & 0x40) != 0 || (v_amb_temp < c_rat_amb_min)) ||
           (c_rat_fc_tmr_max < DAT_00cc64)) || (c_rat_thst_duty_max < v_thst_duty)))) {
        v_mon_faults_a = v_mon_faults_a | 0x200;
      }
      else if ((short)((ushort)v_ect2_start + (ushort)c_rat_ect2_rise_min + -0x80) <
               (short)(v_ect2 - 0x40)) {
        if (v_ect < c_rat_ect_max) {
          v_thst_stuck_open = '\x01';
          if ((v_drv_flags2 & 0x40) != 0) {
            v_mon_faults_a = v_mon_faults_a | 0x100;
          }
        }
        else {
          v_mon_faults_a = v_mon_faults_a | 0x100;
          v_thst_stuck_open = '\0';
        }
      }
    }
    if ((v_mon_faults_a & 0x200) == 0) {
      if ((v_drv_flags2 & 0x80) == 0) {
        if ((v_mon_faults_a & 0x100) == 0) {
          v_temp_rat_result = 0;
        }
        else {
          v_temp_rat_result = 1;
        }
      }
      else {
        v_temp_rat_result = 3;
      }
    }
    else {
      v_temp_rat_result = 2;
    }
    if (((((v_mon_faults_a & 0x100) != 0) || ((v_drv_flags2 & 0x80) != 0)) ||
        ((v_mon_faults_a & 0x200) != 0)) &&
       ((uVar2 = v_mon_faults_a & 0xff7f, (v_drv_flags2 & 0x80) != 0 ||
        (uVar1 = v_mon_faults_a & 0x200, v_mon_faults_a = uVar2, uVar1 != 0)))) {
      v_thst_stuck_open = '\0';
      v_mon_faults_a = uVar2;
    }
  }
  return;
}


/* ---- disassembly ----
0a9d5c  jb 0xfd20.0x7,0x0a9d64
0a9d60  jmpa cc_UC,0x0a9e82
0a9d64  LAB_0a9d64: mov r12,0xcc62
0a9d68  cmp r12,#0xffff
0a9d6c  jmpr cc_NC,0x0a9d72
0a9d6e  sub 0xcc62,0xff1e
0a9d72  LAB_0a9d72: jnb 0xfdbe.0x5,0x0a9d84
0a9d76  mov r12,0xcc64
0a9d7a  cmp r12,#0xffff
0a9d7e  jmpr cc_NC,0x0a9d84
0a9d80  sub 0xcc64,0xff1e
0a9d84  LAB_0a9d84: jb 0xfd20.0xa,0x0a9dd8
0a9d88  mov r12,#0x893c
0a9d8c  movbz r13,0xcb57
0a9d90  calls 0x0a404a
0a9d94  cmp r4,0xe742
0a9d98  jmpr cc_NC,0x0a9dd8
0a9d9a  movbz r12,0xcb55
0a9d9e  movbz r13,0x358
0a9da2  sub r12,r13
0a9da4  mov r13,r12
0a9da6  movbz r12,0xcb5c
0a9daa  sub r12,#0x40
0a9dae  cmp r13,r12
0a9db0  jmpr cc_SGE,0x0a9dd2
0a9db2  movbz r13,0xcb55
0a9db6  movbz r14,0x358
0a9dba  add r13,r14
0a9dbc  sub r13,#0x80
0a9dc0  cmp r13,r12
0a9dc2  jmpr cc_SLE,0x0a9dd2
0a9dc4  movb RL1,#0x1
0a9dc6  movb 0xc1b2,RL1
0a9dca  jnb 0xfd42.0x6,0x0a9dd8
0a9dce  bset 0xfd20.0x8
0a9dd0  jmpr cc_UC,0x0a9dd8
0a9dd2  LAB_0a9dd2: movb 0xc1b2,0xff1c
0a9dd6  bset 0xfd20.0xa
0a9dd8  LAB_0a9dd8: jnb 0xfd20.0xa,0x0a9e40
0a9ddc  movb RL1,0xc1b2
0a9de0  jmpr cc_NE,0x0a9e08
0a9de2  jb 0xfd20.0x6,0x0a9e04
0a9de6  movb RL2,0xcb44
0a9dea  cmpb RL2,0x34e
0a9dee  jmpr cc_C,0x0a9e04
0a9df0  mov r12,0xcc64
0a9df4  cmp r12,0x750
0a9df8  jmpr cc_UGT,0x0a9e04
0a9dfa  mov r13,0xd1c0
0a9dfe  cmp r13,0x584
0a9e02  jmpr cc_ULE,0x0a9e08
0a9e04  LAB_0a9e04: bset 0xfd20.0x9
0a9e06  jmpr cc_UC,0x0a9e40
0a9e08  LAB_0a9e08: movbz r12,0xcb5d
0a9e0c  movbz r13,0x35b
0a9e10  add r12,r13
0a9e12  sub r12,#0x80
0a9e16  movbz r13,0xcb5c
0a9e1a  sub r13,#0x40
0a9e1e  cmp r12,r13
0a9e20  jmpr cc_SGE,0x0a9e40
0a9e22  movb RL1,0xcb55
0a9e26  cmpb RL1,0x39c
0a9e2a  jmpr cc_NC,0x0a9e3a
0a9e2c  movb RL2,#0x1
0a9e2e  movb 0xc1b2,RL2
0a9e32  jnb 0xfd42.0x6,0x0a9e40
0a9e36  bset 0xfd20.0x8
0a9e38  jmpr cc_UC,0x0a9e40
0a9e3a  LAB_0a9e3a: bset 0xfd20.0x8
0a9e3c  movb 0xc1b2,0xff1c
0a9e40  LAB_0a9e40: jnb 0xfd20.0x9,0x0a9e4c
0a9e44  movb RL1,#0x2
0a9e46  movb 0xc1b3,RL1
0a9e4a  jmpr cc_UC,0x0a9e68
0a9e4c  LAB_0a9e4c: jnb 0xfd42.0x7,0x0a9e58
0a9e50  movb RL1,#0x3
0a9e52  movb 0xc1b3,RL1
0a9e56  jmpr cc_UC,0x0a9e68
0a9e58  LAB_0a9e58: jnb 0xfd20.0x8,0x0a9e64
0a9e5c  movb RL1,#0x1
0a9e5e  movb 0xc1b3,RL1
0a9e62  jmpr cc_UC,0x0a9e68
0a9e64  LAB_0a9e64: movb 0xc1b3,0xff1c
0a9e68  LAB_0a9e68: jb 0xfd20.0x8,0x0a9e74
0a9e6c  jb 0xfd42.0x7,0x0a9e74
0a9e70  jnb 0xfd20.0x9,0x0a9e82
0a9e74  LAB_0a9e74: bclr 0xfd20.0x7
0a9e76  jb 0xfd42.0x7,0x0a9e7e
0a9e7a  jnb 0xfd20.0x9,0x0a9e82
0a9e7e  LAB_0a9e7e: movb 0xc1b2,0xff1c
0a9e82  LAB_0a9e82: rets
*/
