// sys_wdm_fault_reset @ 0e7796  (78 bytes)

/* Records fault code R12 in complement-protected 0xE7D6/0xE7D8, increments SRST counter
   0xE7D7/0xE7DB; executes SRST while count < 8, else latches permanent cutoff 0xFD9A.3 &
   v_wdm_state=0x3B */

void sys_wdm_fault_reset(undefined1 param_1)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  
  cVar1 = v_wdm_state;
  if (cVar1 != ';') {
    sys_pair8_write(0xe7d6,0xe7d8,param_1);
    cVar1 = v_wdm_srst_cnt;
    v_wdm_srst_cnt = cVar1 + '\x01';
    uVar2 = v_wdm_srst_cnt;
    sys_pair8_write(0xe7d7,0xe7db,uVar2);
    bVar3 = v_wdm_srst_cnt;
    if (bVar3 < 8) {
      __software_reset();
    }
    else {
      uVar4 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar4 | 8;
      v_wdm_state = 0x3b;
    }
  }
  return;
}


/* ---- disassembly ----
0e7796  mov [-r0],r12
0e7798  movb RL4,0xe3e5
0e779c  cmpb RL4,#0x3b
0e77a0  jmpr cc_EQ,0x0e77e0
0e77a2  mov r12,#0xe7d6
0e77a6  mov r13,#0xe7d8
0e77aa  movb RL5,[r0]
0e77ac  movbz r14,RL5
0e77ae  calls 0x09aac4
0e77b2  mov r12,#0xe7d7
0e77b6  mov r13,#0xe7db
0e77ba  subb 0xe7d7,0xff1e
0e77be  movb RL4,0xe7d7
0e77c2  movbz r14,RL4
0e77c4  calls 0x09aac4
0e77c8  movb RL4,0xe7d7
0e77cc  cmpb RL4,#0x7
0e77ce  jmpr cc_UGT,0x0e77d6
0e77d0  srst
0e77d4  jmpr cc_UC,0x0e77e0
0e77d6  LAB_0e77d6: bset 0xfd9a.0x3
0e77d8  movb RL4,#0x3b
0e77dc  movb 0xe3e5,RL4
0e77e0  LAB_0e77e0: add r0,#0x2
0e77e2  rets
*/
