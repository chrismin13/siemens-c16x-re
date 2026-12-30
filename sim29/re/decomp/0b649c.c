// imm_task_1s_timers @ 0b649c  (98 bytes)

/* 1 s Q3 task 0x43 (0d2af2): step reverify timeout 0b67e2, 10 s limp counter 0b678c, 60 s wait
   timer 0b56b6, lockout timers 0b5616 */

void imm_task_1s_timers(void)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = DAT_00d7f8;
  if ((bVar2 & 4) == 4) {
    imm_reverify_timeout();
  }
  bVar2 = DAT_00d7f8;
  if ((bVar2 & 8) == 8) {
    cVar1 = DAT_00d7ee;
    if (cVar1 == '\0') {
      imm_limp_run_count_inc();
      DAT_00d7ee = 10;
    }
    else {
      cVar1 = DAT_00d7ee;
      DAT_00d7ee = cVar1 + -1;
    }
  }
  bVar2 = DAT_00d7f8;
  if ((bVar2 & 0x20) == 0x20) {
    cVar1 = DAT_00d7e9;
    if (cVar1 == '\0') {
      imm_1min_wait_timer();
      DAT_00d7e9 = 0x3c;
    }
    else {
      cVar1 = DAT_00d7e9;
      DAT_00d7e9 = cVar1 + -1;
    }
  }
  imm_1s_lockout_timers();
  return;
}


/* ---- disassembly ----
0b649c  movbz r4,0xd7f8
0b64a0  and r4,#0x4
0b64a2  cmp r4,#0x4
0b64a4  jmpr cc_NE,0x0b64aa
0b64a6  calls 0x0b67e2
0b64aa  LAB_0b64aa: movbz r4,0xd7f8
0b64ae  and r4,#0x8
0b64b2  cmp r4,#0x8
0b64b6  jmpr cc_NE,0x0b64d0
0b64b8  movb RL4,0xd7ee
0b64bc  cmpb RL4,#0x0
0b64be  jmpr cc_UGT,0x0b64cc
0b64c0  calls 0x0b678c
0b64c4  movb RL4,#0xa
0b64c6  movb 0xd7ee,RL4
0b64ca  jmpr cc_UC,0x0b64d0
0b64cc  LAB_0b64cc: addb 0xd7ee,0xff1e
0b64d0  LAB_0b64d0: movbz r4,0xd7f8
0b64d4  and r4,#0x20
0b64d8  cmp r4,#0x20
0b64dc  jmpr cc_NE,0x0b64f8
0b64de  movb RL4,0xd7e9
0b64e2  cmpb RL4,#0x0
0b64e4  jmpr cc_UGT,0x0b64f4
0b64e6  calls 0x0b56b6
0b64ea  movb RL4,#0x3c
0b64ee  movb 0xd7e9,RL4
0b64f2  jmpr cc_UC,0x0b64f8
0b64f4  LAB_0b64f4: addb 0xd7e9,0xff1e
0b64f8  LAB_0b64f8: calls 0x0b5616
0b64fc  rets
*/
