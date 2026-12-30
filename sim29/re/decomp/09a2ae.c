// sys_rst_reason_eval @ 09a2ae  (286 bytes)

/* Boot reset-reason logger (called by sys_main 0e9882): checks offset-paired v_sys_rst_reason
   0xE7F4/0xE7F6 (or fallback 0xE7F8/0xE7FA) in [0xC1F8..0xC1FF], snapshots task/context into
   0xC288..0xC28A & 0xC374..0xC37C, increments counter, resets markers */

void sys_rst_reason_eval(void)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  sys_pair16_check(0xe7f4,0xe7f6);
  uVar1 = PSW;
  if ((((uVar1 & 0x40) == 0) && (uVar1 = v_sys_rst_reason, 0xc1f7 < uVar1)) && (uVar1 < 0xc200)) {
    uVar3 = v_sched_cur_task;
    DAT_00c28a = uVar3;
    uVar4 = DAT_00f72c;
    DAT_00c37a = uVar4;
    uVar4 = DAT_00e7e4;
    DAT_00c37c = uVar4;
    uVar3 = DAT_00e7d4;
    DAT_00c289 = uVar3;
    uVar3 = DAT_00e7d3;
    DAT_00c288 = uVar3;
    uVar5 = DAT_00e7f2;
    uVar1 = DAT_00e7f0;
    if ((uVar5 ^ 0xffff) == uVar1) {
      uVar4 = DAT_00e7f0;
      DAT_00c374 = uVar4;
      uVar4 = DAT_00e7fe;
      DAT_00c378 = uVar4;
      uVar4 = DAT_00e7fc;
      DAT_00c376 = uVar4;
    }
    uVar1 = v_sys_rst_reason;
    if (*(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) != -1) {
      *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + '\x01';
    }
  }
  else {
    uVar1 = DAT_00c0b6;
    if ((uVar1 & 1) == 0) {
      sys_pair16_check(0xe7f8,0xe7fa);
      uVar1 = PSW;
      if ((((uVar1 & 0x40) != 0) || (uVar1 = v_sys_rst_fallback, uVar1 < 0xc1f8)) ||
         (0xc1ff < uVar1)) goto LAB_09a396;
    }
    uVar3 = v_sched_cur_task;
    DAT_00c28a = uVar3;
    uVar4 = DAT_00f72c;
    DAT_00c37a = uVar4;
    uVar4 = DAT_00e7e4;
    DAT_00c37c = uVar4;
    uVar3 = DAT_00e7d4;
    DAT_00c289 = uVar3;
    uVar3 = DAT_00e7d3;
    DAT_00c288 = uVar3;
    uVar1 = v_sys_rst_fallback;
    if (*(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) != -1) {
      cVar2 = DAT_00c1fe;
      DAT_00c1fe = cVar2 + '\x01';
    }
  }
LAB_09a396:
  v_sys_rst_reason = 0;
  DAT_00e7f6 = 0;
  sys_pair16_write(0xe7f8,0xe7fa,0xc1fe);
  DAT_00e7f0 = 0;
  DAT_00e7f2 = 0;
  v_sched_cur_task = 0xff;
  DAT_00e7e4 = 0;
  DAT_00e7d4 = 0xff;
  DAT_00e7d3 = 0;
  return;
}


/* ---- disassembly ----
09a2ae  mov r12,#0xe7f4
09a2b2  mov r13,#0xe7f6
09a2b6  calls 0x09aa9e
09a2ba  jb 0xff10.0x6,0x09a332
09a2be  mov r2,#0xc1f8
09a2c2  mov r4,0xe7f4
09a2c6  cmp r4,r2
09a2c8  jmpr cc_C,0x09a332
09a2ca  cmp r4,#0xc1ff
09a2ce  jmpr cc_UGT,0x09a332
09a2d0  movb RL4,0xe7d5
09a2d4  movb 0xc28a,RL4
09a2d8  mov r4,0xf72c
09a2dc  mov 0xc37a,r4
09a2e0  mov r5,0xe7e4
09a2e4  mov 0xc37c,r5
09a2e8  movb RL4,0xe7d4
09a2ec  movb 0xc289,RL4
09a2f0  movb RL5,0xe7d3
09a2f4  movb 0xc288,RL5
09a2f8  mov r4,0xe7f2
09a2fc  xor r4,#0xffff
09a300  cmp r4,0xe7f0
09a304  jmpr cc_NE,0x09a31e
09a306  mov r4,0xe7f0
09a30a  mov 0xc374,r4
09a30e  mov r5,0xe7fe
09a312  mov 0xc378,r5
09a316  mov r3,0xe7fc
09a31a  mov 0xc376,r3
09a31e  LAB_09a31e: mov r4,0xe7f4
09a322  movb RL5,[r4]
09a324  cmpb RL5,#0xff
09a328  jmpr cc_NC,0x09a396
09a32a  movb RL5,[r4]
09a32c  addb RL5,#0x1
09a32e  movb [r4],RL5
09a330  jmpr cc_UC,0x09a396
09a332  LAB_09a332: mov r4,0xc0b6
09a336  and r4,#0x1
09a338  cmp r4,#0x0
09a33a  jmpr cc_NE,0x09a35e
09a33c  mov r12,#0xe7f8
09a340  mov r13,#0xe7fa
09a344  calls 0x09aa9e
09a348  jb 0xff10.0x6,0x09a396
09a34c  mov r2,#0xc1f8
09a350  mov r4,0xe7f8
09a354  cmp r4,r2
09a356  jmpr cc_C,0x09a396
09a358  cmp r4,#0xc1ff
09a35c  jmpr cc_UGT,0x09a396
09a35e  LAB_09a35e: movb RL4,0xe7d5
09a362  movb 0xc28a,RL4
09a366  mov r4,0xf72c
09a36a  mov 0xc37a,r4
09a36e  mov r5,0xe7e4
09a372  mov 0xc37c,r5
09a376  movb RL4,0xe7d4
09a37a  movb 0xc289,RL4
09a37e  movb RL5,0xe7d3
09a382  movb 0xc288,RL5
09a386  mov r4,0xe7f8
09a38a  movb RL3,[r4]
09a38c  cmpb RL3,#0xff
09a390  jmpr cc_NC,0x09a396
09a392  subb 0xc1fe,0xff1e
09a396  LAB_09a396: mov r4,#0x0
09a398  mov 0xe7f4,r4
09a39c  mov r5,#0x0
09a39e  mov 0xe7f6,r5
09a3a2  mov r12,#0xe7f8
09a3a6  mov r13,#0xe7fa
09a3aa  mov r14,#0xc1fe
09a3ae  calls 0x09aa76
09a3b2  mov 0xe7f0,0xff1c
09a3b6  mov 0xe7f2,0xff1c
09a3ba  movb 0xe7d5,0xff1e
09a3be  mov 0xe7e4,0xff1c
09a3c2  movb 0xe7d4,0xff1e
09a3c6  movb 0xe7d3,0xff1c
09a3ca  rets
*/
