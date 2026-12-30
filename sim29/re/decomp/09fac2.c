// diag_hist_slot_sm @ 09fac2  (356 bytes)

/* 5-state (0xC2AE 0..4) 4-slot fault-history recorder: stores 29-byte snapshots (ptr table 0x91264)
   into NVM slots 0xC207 (first-since-clear), 0xC224, 0xC241, 0xC25E */

void diag_hist_slot_sm(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar1 = v_nvm_hist_sm_state;
  switch(uVar1) {
  case 0:
    uVar2 = v_baro_hist_flags;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = v_baro_hist_flags;
      if ((uVar2 & 0x20) != 0) {
        uVar2 = v_baro_hist_flags;
        v_baro_hist_flags = uVar2 & 0xffdf;
      }
    }
    else {
      uVar2 = v_baro_hist_flags;
      v_baro_hist_flags = uVar2 & 0xffef;
      uVar2 = v_diag_hist_flags;
      v_diag_hist_flags = uVar2 | 0x8000;
      uVar2 = v_sys_cfg_flags;
      v_sys_cfg_flags = uVar2 | 1;
      diag_hist_snap_pack();
      diag_hist_gather_ptrs(0xc207,0x5264,0x1d);
      diag_hist_gather_ptrs(0xc224,0x5264,0x1d);
      v_nvm_hist_sm_state = 1;
    }
    break;
  case 1:
    uVar2 = v_baro_hist_flags;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = v_baro_hist_flags;
      if ((uVar2 & 0x20) != 0) {
        uVar2 = v_baro_hist_flags;
        v_baro_hist_flags = uVar2 & 0xffdf;
        uVar2 = v_diag_hist_flags;
        v_diag_hist_flags = uVar2 & 0x7fff;
        v_nvm_hist_sm_state = 3;
      }
    }
    else {
      uVar2 = v_baro_hist_flags;
      v_baro_hist_flags = uVar2 & 0xffef;
      uVar2 = v_sys_cfg_flags;
      v_sys_cfg_flags = uVar2 | 2;
      diag_hist_snap_pack();
      diag_hist_gather_ptrs(0xc241,0x5264,0x1d);
      v_nvm_hist_sm_state = 2;
    }
    break;
  case 2:
    uVar2 = v_baro_hist_flags;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = v_baro_hist_flags;
      if ((uVar2 & 0x20) != 0) {
        uVar2 = v_baro_hist_flags;
        v_baro_hist_flags = uVar2 & 0xffdf;
        uVar2 = v_diag_hist_flags;
        v_diag_hist_flags = uVar2 & 0x7fff;
        v_nvm_hist_sm_state = 4;
      }
    }
    else {
      uVar2 = v_sys_cfg_flags;
      v_sys_cfg_flags = uVar2 | 4;
      diag_hist_snap_pack();
      diag_hist_gather_ptrs(0xc25e,0x5264,0x1d);
      uVar2 = v_baro_hist_flags;
      v_baro_hist_flags = uVar2 & 0xffef;
    }
    break;
  case 3:
    uVar2 = v_baro_hist_flags;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = v_baro_hist_flags;
      if ((uVar2 & 0x40) != 0) {
        uVar2 = v_baro_hist_flags;
        v_baro_hist_flags = uVar2 & 0xffbf;
        uVar2 = v_diag_hist_flags;
        v_diag_hist_flags = uVar2 & 0x7fff;
        uVar2 = v_sys_cfg_flags;
        v_sys_cfg_flags = uVar2 & 0xfffe;
        uVar2 = v_sys_cfg_flags;
        v_sys_cfg_flags = uVar2 & 0xfffd;
        uVar2 = v_sys_cfg_flags;
        v_sys_cfg_flags = uVar2 & 0xfffb;
        v_nvm_hist_sm_state = 0;
      }
    }
    else {
      uVar2 = v_baro_hist_flags;
      v_baro_hist_flags = uVar2 & 0xffef;
      uVar2 = v_diag_hist_flags;
      v_diag_hist_flags = uVar2 | 0x8000;
      uVar2 = v_sys_cfg_flags;
      v_sys_cfg_flags = uVar2 | 2;
      diag_hist_snap_pack();
      diag_hist_gather_ptrs(0xc207,0x5264,0x1d);
      diag_hist_gather_ptrs(0xc241,0x5264,0x1d);
      v_nvm_hist_sm_state = 2;
    }
    break;
  case 4:
    uVar2 = v_baro_hist_flags;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = v_baro_hist_flags;
      if ((uVar2 & 0x40) != 0) {
        uVar2 = v_baro_hist_flags;
        v_baro_hist_flags = uVar2 & 0xffbf;
        uVar2 = v_diag_hist_flags;
        v_diag_hist_flags = uVar2 & 0x7fff;
        uVar2 = v_sys_cfg_flags;
        v_sys_cfg_flags = uVar2 & 0xfffe;
        uVar2 = v_sys_cfg_flags;
        v_sys_cfg_flags = uVar2 & 0xfffd;
        uVar2 = v_sys_cfg_flags;
        v_sys_cfg_flags = uVar2 & 0xfffb;
        v_nvm_hist_sm_state = 0;
      }
    }
    else {
      uVar2 = v_baro_hist_flags;
      v_baro_hist_flags = uVar2 & 0xffef;
      uVar2 = v_diag_hist_flags;
      v_diag_hist_flags = uVar2 | 0x8000;
      uVar2 = v_sys_cfg_flags;
      v_sys_cfg_flags = uVar2 | 4;
      diag_hist_snap_pack();
      diag_hist_gather_ptrs(0xc207,0x5264,0x1d);
      diag_hist_gather_ptrs(0xc25e,0x5264,0x1d);
      v_nvm_hist_sm_state = 2;
    }
    break;
  default:
    v_nvm_hist_sm_state = 0;
    uVar2 = v_diag_hist_flags;
    v_diag_hist_flags = uVar2 & 0x7fff;
    uVar2 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar2 & 0xfffe;
    uVar2 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar2 & 0xfffd;
    uVar2 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar2 & 0xfffb;
  }
  return;
}


/* ---- disassembly ----
09fac2  mov r4,0xc2ae
09fac6  cmp r4,#0x4
09fac8  default: jmpa cc_UGT,0x09fc18
09facc  shl r4,#0x1
09face  add r4,#0x529e
09fad2  mov r4,[r4]
09fad4  switchD: jmpi cc_UC,[r4]
09fad6  caseD_0: jnb 0xfd1c.0x4,0x09fb0e
09fada  bclr 0xfd1c.0x4
09fadc  bset 0xfdf2.0xf
09fade  bset 0xfdf4.0x0
09fae0  calls 0x09f742
09fae4  mov r12,#0xc207
09fae8  mov r13,#0x5264
09faec  mov r14,#0x1d
09faf0  calla cc_UC,0x09fe48
09faf4  mov r12,#0xc224
09faf8  mov r13,#0x5264
09fafc  mov r14,#0x1d
09fb00  calla cc_UC,0x09fe48
09fb04  mov r4,#0x1
09fb06  mov 0xc2ae,r4
09fb0a  jmpa cc_UC,0x09fc24
09fb0e  LAB_09fb0e: jb 0xfd1c.0x5,0x09fb16
09fb12  jmpa cc_UC,0x09fc24
09fb16  LAB_09fb16: bclr 0xfd1c.0x5
09fb18  jmpa cc_UC,0x09fc24
09fb1c  caseD_1: jnb 0xfd1c.0x4,0x09fb42
09fb20  bclr 0xfd1c.0x4
09fb22  bset 0xfdf4.0x1
09fb24  calls 0x09f742
09fb28  mov r12,#0xc241
09fb2c  mov r13,#0x5264
09fb30  mov r14,#0x1d
09fb34  calla cc_UC,0x09fe48
09fb38  mov r4,#0x2
09fb3a  mov 0xc2ae,r4
09fb3e  jmpa cc_UC,0x09fc24
09fb42  LAB_09fb42: jb 0xfd1c.0x5,0x09fb4a
09fb46  jmpa cc_UC,0x09fc24
09fb4a  LAB_09fb4a: bclr 0xfd1c.0x5
09fb4c  bclr 0xfdf2.0xf
09fb4e  mov r4,#0x3
09fb50  mov 0xc2ae,r4
09fb54  jmpr cc_UC,0x09fc24
09fb56  caseD_2: jnb 0xfd1c.0x4,0x09fb74
09fb5a  bset 0xfdf4.0x2
09fb5c  calls 0x09f742
09fb60  mov r12,#0xc25e
09fb64  mov r13,#0x5264
09fb68  mov r14,#0x1d
09fb6c  calla cc_UC,0x09fe48
09fb70  bclr 0xfd1c.0x4
09fb72  jmpr cc_UC,0x09fc24
09fb74  LAB_09fb74: jnb 0xfd1c.0x5,0x09fc24
09fb78  bclr 0xfd1c.0x5
09fb7a  bclr 0xfdf2.0xf
09fb7c  mov r4,#0x4
09fb7e  mov 0xc2ae,r4
09fb82  jmpr cc_UC,0x09fc24
09fb84  caseD_3: jnb 0xfd1c.0x4,0x09fbba
09fb88  bclr 0xfd1c.0x4
09fb8a  bset 0xfdf2.0xf
09fb8c  bset 0xfdf4.0x1
09fb8e  calls 0x09f742
09fb92  mov r12,#0xc207
09fb96  mov r13,#0x5264
09fb9a  mov r14,#0x1d
09fb9e  calla cc_UC,0x09fe48
09fba2  mov r12,#0xc241
09fba6  mov r13,#0x5264
09fbaa  mov r14,#0x1d
09fbae  calla cc_UC,0x09fe48
09fbb2  mov r4,#0x2
09fbb4  mov 0xc2ae,r4
09fbb8  jmpr cc_UC,0x09fc24
09fbba  LAB_09fbba: jnb 0xfd1c.0x6,0x09fc24
09fbbe  bclr 0xfd1c.0x6
09fbc0  bclr 0xfdf2.0xf
09fbc2  bclr 0xfdf4.0x0
09fbc4  bclr 0xfdf4.0x1
09fbc6  bclr 0xfdf4.0x2
09fbc8  mov 0xc2ae,0xff1c
09fbcc  jmpr cc_UC,0x09fc24
09fbce  caseD_4: jnb 0xfd1c.0x4,0x09fc04
09fbd2  bclr 0xfd1c.0x4
09fbd4  bset 0xfdf2.0xf
09fbd6  bset 0xfdf4.0x2
09fbd8  calls 0x09f742
09fbdc  mov r12,#0xc207
09fbe0  mov r13,#0x5264
09fbe4  mov r14,#0x1d
09fbe8  calla cc_UC,0x09fe48
09fbec  mov r12,#0xc25e
09fbf0  mov r13,#0x5264
09fbf4  mov r14,#0x1d
09fbf8  calla cc_UC,0x09fe48
09fbfc  mov r4,#0x2
09fbfe  mov 0xc2ae,r4
09fc02  jmpr cc_UC,0x09fc24
09fc04  LAB_09fc04: jnb 0xfd1c.0x6,0x09fc24
09fc08  bclr 0xfd1c.0x6
09fc0a  bclr 0xfdf2.0xf
09fc0c  bclr 0xfdf4.0x0
09fc0e  bclr 0xfdf4.0x1
09fc10  bclr 0xfdf4.0x2
09fc12  mov 0xc2ae,0xff1c
09fc16  jmpr cc_UC,0x09fc24
09fc18  LAB_09fc18: mov 0xc2ae,0xff1c
09fc1c  bclr 0xfdf2.0xf
09fc1e  bclr 0xfdf4.0x0
09fc20  bclr 0xfdf4.0x1
09fc22  bclr 0xfdf4.0x2
09fc24  LAB_09fc24: rets
*/
