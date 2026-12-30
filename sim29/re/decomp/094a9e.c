// mon_freeze_init @ 094a9e  (82 bytes)

/* inits freeze bytes 0xE2A5-0xE2A8, DTC pass counters 0xE2A9-0xE2AB from 0xF3F21-0xF3F23; if NVRAM
   latch 0xE7B8==0xA5 reports DTC 0x25 (S75 0a656a) */

void mon_freeze_init(void)

{
  undefined2 uVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  
  v_mon_dtc_status = 0;
  v_mon_dtc23_ok_cnt = c_mon_dtc23_ok_cnt;
  v_mon_dtc24_ok_cnt = c_mon_dtc24_ok_cnt;
  v_mon_dtc25_ok_cnt = c_mon_dtc25_ok_cnt;
  v_mon_freeze_b3 = 0;
  v_mon_freeze_b2 = 0;
  v_mon_freeze_b1 = 0;
  v_mon_fault_subcode = 0;
  cVar2 = DAT_00e7b8;
  if (cVar2 == -0x5b) {
    v_mon_dtc_status = 0x68;
  }
  uVar1 = v_mon_dtc_status;
  obd_fault_report_imm(0x25,uVar1,1);
  uVar1 = v_mon_enable_flags;
  uVar4 = PSW;
  uVar3 = v_mon_enable_flags;
  v_mon_enable_flags = uVar3 & 0xefff | ((uVar4 & 0x40) >> 6) << 0xc;
  return;
}


/* ---- disassembly ----
094a9e  mov 0xe48a,0xff1c
094aa2  movb RL4,0x3f21
094aa6  movb 0xe2a9,RL4
094aaa  movb RL5,0x3f23
094aae  movb 0xe2aa,RL5
094ab2  movb RL3,0x3f22
094ab6  movb 0xe2ab,RL3
094aba  movb 0xe2a8,0xff1c
094abe  movb 0xe2a7,0xff1c
094ac2  movb 0xe2a6,0xff1c
094ac6  movb 0xe2a5,0xff1c
094aca  movb RL2,0xe7b8
094ace  cmpb RL2,#0xa5
094ad2  jmpr cc_NE,0x094adc
094ad4  mov r4,#0x68
094ad8  mov 0xe48a,r4
094adc  LAB_094adc: mov r12,#0x25
094ae0  mov r13,0xe48a
094ae4  mov r14,#0x1
094ae6  calls 0x0ae4fc
094aea  bmov 0xfd58.0xc,0xff10.0x6
094aee  rets
*/
