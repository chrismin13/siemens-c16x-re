// thr_devctl_check @ 0cfef8  (162 bytes)

/* workshop throttle test (GMLAN $AE), called from 0ad1b2: sets D0BE to the tester value C8EA*64,
   limited to 707EA, if FDBE and program mask 9183B allow it, otherwise aborts with 7F AE E3; second
   test (FD48.15) opens to 707F8 only with the engine stopped (mask 91917) */

ushort thr_devctl_check(void)

{
  ushort uVar1;
  undefined4 uVar2;
  
  v_mon_faults_c = v_mon_faults_c & 0xff7f;
  uVar2 = lib_bitset_u32(0,0,0);
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  uVar1 = DAT_00d0f6 & DAT_00d352 | DAT_00d0f8 & DAT_00d354;
  if (uVar1 != 0) {
    if ((bRam09183b & v_eng_flags) == 0) {
      DAT_00d0cd = 0x16;
      DAT_00d0ce = 7;
      uVar1 = diag_devctl_abort_e3(0);
      uVar2 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
    }
    else {
      v_thr_setpoint = (ushort)DAT_00c8ea * 0x40;
      if (c_thr_angle_max < v_thr_setpoint) {
        v_thr_setpoint = c_thr_angle_max;
      }
      v_mon_faults_c = v_mon_faults_c | 0x80;
    }
  }
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  if ((DAT_00fd48 & 0x8000) == 0) {
    uVar1 = thr_devctl_clear_flags();
    return uVar1;
  }
  if ((bRam091917 & v_eng_flags) == 0) {
    DAT_00d0cd = 0x16;
    DAT_00d0ce = 7;
    diag_devctl_abort_e3(0);
    uVar1 = diag_devctl_stop_all();
    return uVar1;
  }
  if (v_crk_sync_state == '\x05') {
    v_mon_faults_c = v_mon_faults_c | 0x80;
    v_thr_setpoint = c_thr_sp_max;
    return uVar1;
  }
  v_sys_mode = v_sys_mode | 0x80;
  return uVar1;
}


/* ---- disassembly ----
0cfef8  bclr 0xfd28.0x7
0cfefa  mov r12,#0x0
0cfefc  mov r13,#0x0
0cfefe  mov r14,#0x0
0cff00  calls 0x0ae07a
0cff04  mov 0xd0f6,r4
0cff08  mov 0xd0f8,r5
0cff0c  and r4,0xd352
0cff10  and r5,0xd354
0cff14  or r4,r5
0cff16  jmpr cc_EQ,0x0cff50
0cff18  movbz r12,0x983b
0cff1c  and r12,0xfdbe
0cff20  jmpr cc_EQ,0x0cff3e
0cff22  movbz r12,0xc8ea
0cff26  shl r12,#0x6
0cff28  mov 0xd0be,r12
0cff2c  cmp r12,0x7ea
0cff30  jmpr cc_ULE,0x0cff3a
0cff32  mov r13,0x7ea
0cff36  mov 0xd0be,r13
0cff3a  LAB_0cff3a: bset 0xfd28.0x7
0cff3c  jmpr cc_UC,0x0cff50
0cff3e  LAB_0cff3e: movb RL1,#0x16
0cff42  movb 0xd0cd,RL1
0cff46  movb RL2,#0x7
0cff48  movb 0xd0ce,RL2
0cff4c  calls 0x0ae094
0cff50  LAB_0cff50: jnb 0xfd48.0xf,0x0cff94
0cff54  movbz r12,0x9917
0cff58  and r12,0xfdbe
0cff5c  jmpr cc_EQ,0x0cff7c
0cff5e  movb RL1,0xf3be
0cff62  cmpb RL1,#0x5
0cff64  jmpr cc_NE,0x0cff72
0cff66  bset 0xfd28.0x7
0cff68  mov r12,0x7f8
0cff6c  mov 0xd0be,r12
0cff70  rets
0cff72  LAB_0cff72: movb RL1,#0x80
0cff76  orb 0xce0c,RL1
0cff7a  rets
0cff7c  LAB_0cff7c: movb RL1,#0x16
0cff80  movb 0xd0cd,RL1
0cff84  movb RL2,#0x7
0cff86  movb 0xd0ce,RL2
0cff8a  calls 0x0ae094
0cff8e  calls 0x0b908a
0cff92  rets
0cff94  LAB_0cff94: calls 0x0cfeec
0cff98  rets
*/
