// io_fpump_sm_task @ 0ac876  (276 bytes)

/* Task 0x44 (Q1/Q3 + event 3 crank first tooth): 4-state fuel pump relay SM (0xE113: 0=init,
   1=prime 1.0 s 0xF1961, 2=standby/off, 3=crank/run) -> calls 0ac9f6 */

void io_fpump_sm_task(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = v_io_fpump_state;
  switch(uVar1) {
  case 0:
    v_io_fpump_state = 1;
    v_swtmr_10ms = (ushort)c_fpump_prime_time;
    v_swtmr_100ms = 2;
    break;
  case 1:
    uVar2 = v_crk_sync_flags;
    if ((((uVar2 & 0x400) == 0) || (uVar2 = v_thst_fpump_flags, (uVar2 & 0x2000) == 0)) ||
       (uVar2 = v_imm_sec_flags, (uVar2 & 8) == 0)) {
      uVar2 = v_thst_fpump_flags;
      if ((((uVar2 & 0x800) != 0) || (uVar2 = v_thst_fpump_flags, (uVar2 & 0x1000) != 0)) ||
         (uVar2 = v_imm_sec_flags, (uVar2 & 8) == 0)) {
        uVar2 = v_thst_fpump_flags;
        v_thst_fpump_flags = uVar2 & 0xbfff;
        v_swtmr_10ms = 0;
        v_io_fpump_state = 2;
      }
    }
    else {
      v_swtmr_10ms = 0;
      uVar2 = v_thst_fpump_flags;
      v_thst_fpump_flags = uVar2 & 0xf7ff;
      v_io_fpump_state = 3;
    }
    break;
  case 2:
    uVar2 = v_crk_sync_flags;
    if ((((uVar2 & 0x400) == 0) || (uVar2 = v_thst_fpump_flags, (uVar2 & 0x2000) == 0)) ||
       (uVar2 = v_imm_sec_flags, (uVar2 & 8) == 0)) {
      uVar2 = v_thst_fpump_flags;
      if ((((uVar2 & 0x2000) == 0) || (uVar2 = v_thst_fpump_flags, (uVar2 & 0x800) != 0)) ||
         (uVar2 = v_imm_sec_flags, (uVar2 & 8) == 0)) {
        uVar2 = v_thst_fpump_flags;
        if ((uVar2 & 0x1000) != 0) {
          uVar2 = v_thst_fpump_flags;
          v_thst_fpump_flags = uVar2 & 0xf7ff;
        }
      }
      else {
        v_swtmr_10ms = (ushort)c_fpump_prime_time;
        uVar2 = v_thst_fpump_flags;
        v_thst_fpump_flags = uVar2 | 0x4000;
        v_io_fpump_state = 1;
      }
    }
    else {
      uVar2 = v_thst_fpump_flags;
      v_thst_fpump_flags = uVar2 | 0x4000;
      uVar2 = v_thst_fpump_flags;
      v_thst_fpump_flags = uVar2 & 0xf7ff;
      v_io_fpump_state = 3;
    }
    break;
  case 3:
    uVar2 = v_eng_state_flags;
    if ((((uVar2 & 0x100) == 0) || (uVar2 = v_crk_sync_flags, (uVar2 & 0x400) != 0)) &&
       (uVar2 = v_imm_sec_flags, (uVar2 & 8) != 0)) {
      uVar2 = v_thst_fpump_flags;
      if ((uVar2 & 0x1000) != 0) {
        v_swtmr_10ms = (ushort)DAT_0f1962;
        v_io_fpump_state = 4;
      }
    }
    else {
      uVar2 = v_thst_fpump_flags;
      v_thst_fpump_flags = uVar2 & 0xbfff;
      uVar2 = v_thst_fpump_flags;
      v_thst_fpump_flags = uVar2 | 0x800;
      v_io_fpump_state = 2;
    }
    break;
  case 4:
    uVar2 = v_thst_fpump_flags;
    if (((uVar2 & 0x2000) == 0) || (uVar2 = v_imm_sec_flags, (uVar2 & 8) == 0)) {
      uVar2 = v_thst_fpump_flags;
      if ((((uVar2 & 0x800) != 0) || (uVar2 = v_eng_state_flags, (uVar2 & 0x100) != 0)) ||
         (uVar2 = v_imm_sec_flags, (uVar2 & 8) == 0)) {
        uVar2 = v_thst_fpump_flags;
        v_thst_fpump_flags = uVar2 & 0xbfff;
        v_swtmr_10ms = 0;
        uVar2 = v_thst_fpump_flags;
        v_thst_fpump_flags = uVar2 & 0xf7ff;
        v_io_fpump_state = 2;
      }
    }
    else {
      v_swtmr_10ms = 0;
      uVar2 = v_thst_fpump_flags;
      v_thst_fpump_flags = uVar2 & 0xf7ff;
      v_io_fpump_state = 3;
    }
    break;
  default:
    v_io_fpump_state = 2;
    uVar2 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar2 & 0xf7ff;
    uVar2 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar2 & 0xbfff;
  }
  io_fpump_out_drv();
  return;
}


/* ---- disassembly ----
0ac876  movb RL4,0xe113
0ac87a  cmpb RL4,#0x4
0ac87c  default: jmpa cc_UGT,0x0ac97a
0ac880  movbz r4,RL4
0ac882  shl r4,#0x1
0ac884  add r4,#0x5fc2
0ac888  mov r4,[r4]
0ac88a  switchD: jmpi cc_UC,[r4]
0ac88c  caseD_0: movb RL4,#0x1
0ac88e  movb 0xe113,RL4
0ac892  movbz r4,0x1961
0ac896  mov 0xf7d2,r4
0ac89a  mov r5,#0x2
0ac89c  mov 0xf806,r5
0ac8a0  jmpa cc_UC,0x0ac984
0ac8a4  caseD_1: jnb 0xfdd4.0xa,0x0ac8c0
0ac8a8  jnb 0xfd2e.0xd,0x0ac8c0
0ac8ac  jnb 0xfdfe.0x3,0x0ac8c0
0ac8b0  mov 0xf7d2,0xff1c
0ac8b4  bclr 0xfd2e.0xb
0ac8b6  movb RL4,#0x3
0ac8b8  movb 0xe113,RL4
0ac8bc  jmpa cc_UC,0x0ac984
0ac8c0  LAB_0ac8c0: jb 0xfd2e.0xb,0x0ac8d0
0ac8c4  jb 0xfd2e.0xc,0x0ac8d0
0ac8c8  jnb 0xfdfe.0x3,0x0ac8d0
0ac8cc  jmpa cc_UC,0x0ac984
0ac8d0  LAB_0ac8d0: bclr 0xfd2e.0xe
0ac8d2  mov 0xf7d2,0xff1c
0ac8d6  movb RL4,#0x2
0ac8d8  movb 0xe113,RL4
0ac8dc  jmpr cc_UC,0x0ac984
0ac8de  caseD_2: jnb 0xfdd4.0xa,0x0ac8f6
0ac8e2  jnb 0xfd2e.0xd,0x0ac8f6
0ac8e6  jnb 0xfdfe.0x3,0x0ac8f6
0ac8ea  bset 0xfd2e.0xe
0ac8ec  bclr 0xfd2e.0xb
0ac8ee  movb RL4,#0x3
0ac8f0  movb 0xe113,RL4
0ac8f4  jmpr cc_UC,0x0ac984
0ac8f6  LAB_0ac8f6: jnb 0xfd2e.0xd,0x0ac914
0ac8fa  jb 0xfd2e.0xb,0x0ac914
0ac8fe  jnb 0xfdfe.0x3,0x0ac914
0ac902  movbz r4,0x1961
0ac906  mov 0xf7d2,r4
0ac90a  bset 0xfd2e.0xe
0ac90c  movb RL4,#0x1
0ac90e  movb 0xe113,RL4
0ac912  jmpr cc_UC,0x0ac984
0ac914  LAB_0ac914: jnb 0xfd2e.0xc,0x0ac984
0ac918  bclr 0xfd2e.0xb
0ac91a  jmpr cc_UC,0x0ac984
0ac91c  caseD_3: jnb 0xfd30.0x8,0x0ac924
0ac920  jnb 0xfdd4.0xa,0x0ac928
0ac924  LAB_0ac924: jb 0xfdfe.0x3,0x0ac934
0ac928  LAB_0ac928: bclr 0xfd2e.0xe
0ac92a  bset 0xfd2e.0xb
0ac92c  movb RL4,#0x2
0ac92e  movb 0xe113,RL4
0ac932  jmpr cc_UC,0x0ac984
0ac934  LAB_0ac934: jnb 0xfd2e.0xc,0x0ac984
0ac938  movbz r4,0x1962
0ac93c  mov 0xf7d2,r4
0ac940  movb RL4,#0x4
0ac942  movb 0xe113,RL4
0ac946  jmpr cc_UC,0x0ac984
0ac948  caseD_4: jnb 0xfd2e.0xd,0x0ac95e
0ac94c  jnb 0xfdfe.0x3,0x0ac95e
0ac950  mov 0xf7d2,0xff1c
0ac954  bclr 0xfd2e.0xb
0ac956  movb RL4,#0x3
0ac958  movb 0xe113,RL4
0ac95c  jmpr cc_UC,0x0ac984
0ac95e  LAB_0ac95e: jb 0xfd2e.0xb,0x0ac96a
0ac962  jb 0xfd30.0x8,0x0ac96a
0ac966  jb 0xfdfe.0x3,0x0ac984
0ac96a  LAB_0ac96a: bclr 0xfd2e.0xe
0ac96c  mov 0xf7d2,0xff1c
0ac970  bclr 0xfd2e.0xb
0ac972  movb RL4,#0x2
0ac974  movb 0xe113,RL4
0ac978  jmpr cc_UC,0x0ac984
0ac97a  LAB_0ac97a: movb RL4,#0x2
0ac97c  movb 0xe113,RL4
0ac980  bclr 0xfd2e.0xb
0ac982  bclr 0xfd2e.0xe
0ac984  LAB_0ac984: calla cc_UC,0x0ac9f6
0ac988  rets
*/
