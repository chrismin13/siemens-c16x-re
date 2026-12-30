// diag_runtime_min_1s @ 09f44a  (82 bytes)

/* 1 s Q3 (task 0x42 0d2aac) ECU total runtime minute counter: counts 60 s in 0xE061 then increments
   dual-redundant 32-bit minute counter 0xE76E:0xE770 (mirror 0xE772:0xE774 via 09aa76) */

void diag_runtime_min_1s(void)

{
  undefined2 uVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  short sVar5;
  
  bVar2 = v_diag_rt_sec_cnt;
  if (bVar2 < 0x3c) {
    cVar3 = v_diag_rt_sec_cnt;
    v_diag_rt_sec_cnt = cVar3 + '\x01';
    return;
  }
  uVar4 = Ram00e76e;
  sVar5 = Ram00e770;
  DAT_00c926 = uVar4;
  DAT_00c928 = sVar5;
  DAT_00c926 = uVar4 + 1;
  DAT_00c928 = sVar5 + (ushort)(0xfffe < uVar4);
  uVar1 = DAT_00c928;
  sys_pair16_write(0xe770,0xe774,uVar1);
  uVar1 = DAT_00c926;
  sys_pair16_write(0xe76e,0xe772,uVar1);
  v_diag_rt_sec_cnt = 0;
  return;
}


/* ---- disassembly ----
09f44a  movb RL4,0xe061
09f44e  cmpb RL4,#0x3c
09f452  jmpr cc_C,0x09f496
09f454  mov r4,0xe76e
09f458  mov r5,0xe770
09f45c  mov 0xc926,r4
09f460  mov 0xc928,r5
09f464  add r4,#0x1
09f466  addc r5,#0x0
09f468  mov 0xc926,r4
09f46c  mov 0xc928,r5
09f470  mov r12,#0xe770
09f474  mov r13,#0xe774
09f478  mov r14,0xc928
09f47c  calls 0x09aa76
09f480  mov r12,#0xe76e
09f484  mov r13,#0xe772
09f488  mov r14,0xc926
09f48c  calls 0x09aa76
09f490  movb 0xe061,0xff1c
09f494  rets
09f496  LAB_09f496: subb 0xe061,0xff1e
09f49a  rets
*/
