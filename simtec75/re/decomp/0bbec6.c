// idle_cl_enable @ 0bbec6  (324 bytes)

/* idle closed-loop enable FD4E.2 (cal 0x704A3 = 1 state machine 0xC93F): 0 off; 1 after start
   (until rpm falling and < target + cal 0x70938 = 1000, or rpm > cal 0x70686 = 1400 after cal
   0x70326 = 3 s); 2 idle state (FDBE.2) -> on; 3 overrun (FDBE.4) -> on only when speed 0 or
   !FD40.13, after cal 0x70712 = 200 passes; part load -> off (state changes take effect on next
   pass) */

void idle_cl_enable(void)

{
  ushort uVar1;
  
  if (c_idle_cl_sm_en == '\0') {
    v_idle_cl_flags = v_idle_cl_flags & 0xfffb | v_eng_flags & 4;
    return;
  }
  if (v_idle_cl_state != '\0') {
    if (v_idle_cl_state == '\x01') {
      if ((v_eng_flags & 0x10) == 0) {
        if ((v_eng_flags & 4) == 0) {
          v_idle_cl_state = '\0';
        }
      }
      else {
        v_idle_cl_state = '\x03';
      }
      if (c_idle_start_grad_off == '\0') {
        v_idle_start_grad_f =
             lib_lerp_s16(v_idle_start_grad_f,(short)v_rpm_grad << 8,c_idle_start_grad_k);
        v_idle_start_grad = (undefined1)((ushort)v_idle_start_grad_f >> 8);
        if (v_idle_start_grad_f < 0) {
          v_idle_cl_flags = v_idle_cl_flags | 0x20;
          uVar1 = lib_add_u16_s16_sat_u16(v_idle_target,c_idle_start_rpm_ofs);
          if (uVar1 <= v_rpm) {
            return;
          }
        }
        else if (((v_idle_cl_flags & 0x20) == 0) &&
                ((v_rpm <= c_idle_start_rpm_max || (v_run_time_100ms <= c_idle_start_time)))) {
          return;
        }
      }
    }
    else {
      if (v_idle_cl_state != '\x02') {
        if (v_idle_cl_state != '\x03') {
          v_idle_cl_state = 0;
          v_idle_cl_flags = v_idle_cl_flags & 0xfffb;
          return;
        }
        if ((v_eng_flags & 4) == 0) {
          if ((v_eng_flags & 0x10) == 0) {
            v_idle_cl_state = '\0';
          }
        }
        else {
          v_idle_cl_state = '\x02';
        }
        if (((v_idle_cl_flags & 0x10) == 0) && ((v_eng_flags & 0x10) != 0)) {
          v_idle_overrun_delay = c_idle_overrun_delay;
        }
        else if (v_idle_overrun_delay != 0) {
          v_idle_overrun_delay = v_idle_overrun_delay + -1;
        }
        if (((v_vehicle_speed == '\0') || ((v_drv_flags & 0x2000) == 0)) &&
           (v_idle_overrun_delay == 0)) {
          v_idle_cl_flags = v_idle_cl_flags | 4;
        }
        else {
          v_idle_cl_flags = v_idle_cl_flags & 0xfffb;
        }
        v_idle_cl_flags = v_idle_cl_flags & 0xffef | v_eng_flags & 0x10;
        return;
      }
      if ((v_eng_flags & 0x10) == 0) {
        if ((v_eng_flags & 4) == 0) {
          v_idle_cl_state = '\0';
        }
      }
      else {
        v_idle_cl_state = '\x03';
      }
    }
    v_idle_cl_flags = v_idle_cl_flags | 4;
    return;
  }
  if ((((v_idle_cl_flags & 8) == 0) || ((v_eng_flags & 2) != 0)) || ((v_eng_flags & 4) == 0)) {
    if ((v_eng_flags & 4) == 0) {
      if ((v_eng_flags & 0x10) != 0) {
        v_idle_cl_state = '\x03';
      }
    }
    else {
      v_idle_cl_state = '\x02';
    }
  }
  else {
    v_idle_cl_state = '\x01';
    v_idle_cl_flags = v_idle_cl_flags & 0xffdf;
    v_idle_start_grad = 0;
    v_idle_start_grad_f = 0;
  }
  v_idle_cl_flags = v_idle_cl_flags & 0xffe3 | ((v_eng_flags & 2) >> 1) << 3;
  return;
}


/* ---- disassembly ----
0bbec6  movb RL1,0x4a3
0bbeca  jmpa cc_EQ,0x0bc004
0bbece  movb RL2,0xc93f
0bbed2  jmpr cc_EQ,0x0bbee8
0bbed4  cmpb RL2,#0x1
0bbed6  jmpr cc_EQ,0x0bbf26
0bbed8  cmpb RL2,#0x2
0bbeda  jmpa cc_EQ,0x0bbf98
0bbede  cmpb RL2,#0x3
0bbee0  jmpa cc_EQ,0x0bbfb0
0bbee4  jmpa cc_UC,0x0bbffc
0bbee8  LAB_0bbee8: jnb 0xfd4e.0x3,0x0bbf06
0bbeec  jb 0xfdbe.0x1,0x0bbf06
0bbef0  jnb 0xfdbe.0x2,0x0bbf06
0bbef4  movb RL1,#0x1
0bbef6  movb 0xc93f,RL1
0bbefa  bclr 0xfd4e.0x5
0bbefc  movb 0xc93e,0xff1c
0bbf00  mov 0xd3de,0xff1c
0bbf04  jmpr cc_UC,0x0bbf1c
0bbf06  LAB_0bbf06: jnb 0xfdbe.0x2,0x0bbf12
0bbf0a  movb RL1,#0x2
0bbf0c  movb 0xc93f,RL1
0bbf10  jmpr cc_UC,0x0bbf1c
0bbf12  LAB_0bbf12: jnb 0xfdbe.0x4,0x0bbf1c
0bbf16  movb RL1,#0x3
0bbf18  movb 0xc93f,RL1
0bbf1c  LAB_0bbf1c: bclr 0xfd4e.0x2
0bbf1e  bclr 0xfd4e.0x4
0bbf20  bmov 0xfd4e.0x3,0xfdbe.0x1
0bbf24  rets
0bbf26  LAB_0bbf26: jnb 0xfdbe.0x4,0x0bbf32
0bbf2a  movb RL1,#0x3
0bbf2c  movb 0xc93f,RL1
0bbf30  jmpr cc_UC,0x0bbf3a
0bbf32  LAB_0bbf32: jb 0xfdbe.0x2,0x0bbf3a
0bbf36  movb 0xc93f,0xff1c
0bbf3a  LAB_0bbf3a: movb RL1,0x4a2
0bbf3e  jmpa cc_NE,0x0bbfac
0bbf42  mov r12,0xd3de
0bbf46  movbs r13,0xcadb
0bbf4a  shl r13,#0x8
0bbf4c  mov r14,0x53c
0bbf50  calls 0x0a4352
0bbf54  mov 0xd3de,r4
0bbf58  ashr r4,#0x8
0bbf5a  movb 0xc93e,RL4
0bbf5e  cmpb RL4,#0x0
0bbf60  jmpr cc_SGE,0x0bbf7a
0bbf62  bset 0xfd4e.0x5
0bbf64  mov r12,0xe16a
0bbf68  mov r13,0x938
0bbf6c  calls 0x0a42f4
0bbf70  cmp r4,0xe15a
0bbf74  jmpa cc_ULE,0x0bc008
0bbf78  jmpr cc_UC,0x0bbfac
0bbf7a  LAB_0bbf7a: jb 0xfd4e.0x5,0x0bbfac
0bbf7e  mov r12,0xe15a
0bbf82  cmp r12,0x686
0bbf86  jmpa cc_ULE,0x0bc008
0bbf8a  movbz r13,0x326
0bbf8e  cmp r13,0xe742
0bbf92  jmpa cc_NC,0x0bc008
0bbf96  jmpr cc_UC,0x0bbfac
0bbf98  LAB_0bbf98: jnb 0xfdbe.0x4,0x0bbfa4
0bbf9c  movb RL1,#0x3
0bbf9e  movb 0xc93f,RL1
0bbfa2  jmpr cc_UC,0x0bbfac
0bbfa4  LAB_0bbfa4: jb 0xfdbe.0x2,0x0bbfac
0bbfa8  movb 0xc93f,0xff1c
0bbfac  LAB_0bbfac: bset 0xfd4e.0x2
0bbfae  rets
0bbfb0  LAB_0bbfb0: jnb 0xfdbe.0x2,0x0bbfbc
0bbfb4  movb RL1,#0x2
0bbfb6  movb 0xc93f,RL1
0bbfba  jmpr cc_UC,0x0bbfc4
0bbfbc  LAB_0bbfbc: jb 0xfdbe.0x4,0x0bbfc4
0bbfc0  movb 0xc93f,0xff1c
0bbfc4  LAB_0bbfc4: jb 0xfd4e.0x4,0x0bbfd6
0bbfc8  jnb 0xfdbe.0x4,0x0bbfd6
0bbfcc  mov r12,0x712
0bbfd0  mov 0xd3dc,r12
0bbfd4  jmpr cc_UC,0x0bbfe0
0bbfd6  LAB_0bbfd6: mov r12,0xd3dc
0bbfda  jmpr cc_EQ,0x0bbfe0
0bbfdc  add 0xd3dc,0xff1e
0bbfe0  LAB_0bbfe0: movb RL1,0xcbc6
0bbfe4  jmpr cc_EQ,0x0bbfea
0bbfe6  jb 0xfd40.0xd,0x0bbff4
0bbfea  LAB_0bbfea: mov r12,0xd3dc
0bbfee  jmpr cc_NE,0x0bbff4
0bbff0  bset 0xfd4e.0x2
0bbff2  jmpr cc_UC,0x0bbff6
0bbff4  LAB_0bbff4: bclr 0xfd4e.0x2
0bbff6  LAB_0bbff6: bmov 0xfd4e.0x4,0xfdbe.0x4
0bbffa  rets
0bbffc  LAB_0bbffc: movb 0xc93f,0xff1c
0bc000  bclr 0xfd4e.0x2
0bc002  rets
0bc004  LAB_0bc004: bmov 0xfd4e.0x2,0xfdbe.0x2
0bc008  LAB_0bc008: rets
*/
