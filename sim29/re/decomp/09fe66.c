// eng_time_eng_stop @ 09fe66  (84 bytes)

/* Engine-stop hook (0ddcb2): latches ran-flag 0xFDF4.4, detects aborted-crank 0xFD1E.2
   (0xE065>=0xF192E), saves run-time 0xC92A->NVM 0xC2B0 and zeroes 0xC92A/0xC92C */

void eng_time_eng_stop(void)

{
  undefined2 uVar1;
  byte bVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fdaa;
  if ((uVar3 & 0x1000) != 0) {
    uVar3 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar3 | 0x10;
  }
  uVar3 = v_eng_state_flags;
  if ((((uVar3 & 0x200) == 0) && (uVar3 = v_eng_thst_flags, (uVar3 & 8) != 0)) &&
     (bVar2 = v_eng_crk_inj_segs, DAT_0f192e <= bVar2)) {
    uVar3 = v_eng_thst_flags;
    v_eng_thst_flags = uVar3 | 4;
  }
  v_eng_sync_seg_cnt = 0;
  uVar3 = v_eng_thst_flags;
  if ((uVar3 & 4) == 0) {
    v_eng_crk_inj_segs = 0;
  }
  else {
    bVar2 = v_eng_crk_inj_segs;
    if (DAT_0f192d < bVar2) {
      v_eng_crk_inj_segs = DAT_0f192d;
    }
  }
  uVar3 = v_eng_state_flags;
  if (((uVar3 & 0x800) == 0) && (uVar3 = v_eng_state_flags, (uVar3 & 0x1000) == 0)) {
    uVar1 = v_eng_state_flags;
  }
  uVar1 = v_eng_run_time_100ms;
  v_nvm_prev_run_time = uVar1;
  v_eng_run_time_100ms = 0;
  return;
}


/* ---- disassembly ----
09fe66  jnb 0xfdaa.0xc,0x09fe6c
09fe6a  bset 0xfdf4.0x4
09fe6c  LAB_09fe6c: jb 0xfd30.0x9,0x09fe80
09fe70  jnb 0xfd1e.0x3,0x09fe80
09fe74  movb RL4,0xe065
09fe78  cmpb RL4,0x192e
09fe7c  jmpr cc_C,0x09fe80
09fe7e  bset 0xfd1e.0x2
09fe80  LAB_09fe80: mov 0xc92c,0xff1c
09fe84  jnb 0xfd1e.0x2,0x09fe9c
09fe88  movb RL4,0xe065
09fe8c  cmpb RL4,0x192d
09fe90  jmpr cc_ULE,0x09fea0
09fe92  movb RL5,0x192d
09fe96  movb 0xe065,RL5
09fe9a  jmpr cc_UC,0x09fea0
09fe9c  LAB_09fe9c: movb 0xe065,0xff1c
09fea0  LAB_09fea0: jb 0xfd30.0xb,0x09feac
09fea4  jb 0xfd30.0xc,0x09feac
09fea8  jb 0xfd30.0xd,0x09feac
09feac  LAB_09feac: mov r4,0xc92a
09feb0  mov 0xc2b0,r4
09feb4  mov 0xc92a,0xff1c
09feb8  rets
*/
