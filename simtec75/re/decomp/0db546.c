// diag_devctl_inj_stop @ 0db546  (64 bytes)

/* Ends the injector click test: FD80.12 off, timer F662 off, CC10 = 0, request bit 0 of D356 off,
   test mode CE0C.6 off unless the starter wait CB3E is still counting. Part of 'stop all' 0b908a */

void diag_devctl_inj_stop(void)

{
  undefined4 uVar1;
  
  v_eng_fc_flags = v_eng_fc_flags & 0xefff;
  if (v_starter_aux_cnt == '\0') {
    v_sys_mode = v_sys_mode & 0xbf;
  }
  DAT_00f662 = 0;
  v_inj_test_mask = 0;
  uVar1 = lib_bitset_u32(0,0,0);
  DAT_00d0f8 = (ushort)((uint)uVar1 >> 0x10);
  DAT_00d0f6 = (ushort)uVar1;
  DAT_00d356 = DAT_00d356 & ~((ushort)uVar1 & DAT_00d356);
  DAT_00d358 = DAT_00d358 & ~(DAT_00d0f8 & DAT_00d358);
  return;
}


/* ---- disassembly ----
0db546  bclr 0xfd80.0xc
0db548  movb RL1,0xcb3e
0db54c  jmpr cc_NE,0x0db556
0db54e  movb RL2,#0xbf
0db552  andb 0xce0c,RL2
0db556  LAB_0db556: mov 0xf662,0xff1c
0db55a  movb 0xcc10,0xff1c
0db55e  mov r12,#0x0
0db560  mov r13,#0x0
0db562  mov r14,#0x0
0db564  calls 0x0ae07a
0db568  mov 0xd0f6,r4
0db56c  mov 0xd0f8,r5
0db570  and r4,0xd356
0db574  and r5,0xd358
0db578  cpl r4
0db57a  cpl r5
0db57c  and 0xd356,r4
0db580  and 0xd358,r5
0db584  rets
*/
