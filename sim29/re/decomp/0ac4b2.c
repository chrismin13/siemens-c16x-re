// sys_selftest_1s_cb @ 0ac4b2  (118 bytes)

/* 1 s timer 1 callback (0xF82E): waits for ROM/RAM/cal checksum completion 0xC088 (bits 13,8,3),
   copies 0xC08E/8A/8C -> 0xC2BE..C2, queues Q2 task 0x35 (0ac528) */

void sys_selftest_1s_cb(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = v_crc_flags;
  if ((((uVar1 & 0x2000) != 0) && (uVar1 = v_crc_flags, (uVar1 & 0x100) != 0)) &&
     (uVar1 = v_crc_flags, (uVar1 & 8) != 0)) {
    *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x35;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == v_sched_q2_head) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x80;
      v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
    }
    uVar2 = DAT_00c08e;
    DAT_00c2be = uVar2;
    uVar2 = DAT_00c08a;
    DAT_00c2c0 = uVar2;
    uVar2 = DAT_00c08c;
    DAT_00c2c2 = uVar2;
    return;
  }
  DAT_00f82e = 1;
  return;
}


/* ---- disassembly ----
0ac4b2  mov r4,0xc088
0ac4b6  and r4,#0x2000
0ac4ba  cmp r4,#0x0
0ac4bc  jmpr cc_EQ,0x0ac520
0ac4be  mov r4,0xc088
0ac4c2  and r4,#0x100
0ac4c6  cmp r4,#0x0
0ac4c8  jmpr cc_EQ,0x0ac520
0ac4ca  mov r4,0xc088
0ac4ce  and r4,#0x8
0ac4d2  cmp r4,#0x0
0ac4d4  jmpr cc_EQ,0x0ac520
0ac4d6  movb RL4,#0x35
0ac4da  movbz r5,0xf433
0ac4de  movb [r5+#0xf456],RL4
0ac4e2  movb RL4,0xf433
0ac4e6  addb RL4,#0x1
0ac4e8  andb RL4,#0x7f
0ac4ec  movb 0xf433,RL4
0ac4f0  cmpb RL4,0xf432
0ac4f4  jmpr cc_NE,0x0ac506
0ac4f6  bset 0xfd96.0x7
0ac4f8  movb RL5,0xf432
0ac4fc  addb RL5,#0x1
0ac4fe  andb RL5,#0x7f
0ac502  movb 0xf432,RL5
0ac506  LAB_0ac506: mov r4,0xc08e
0ac50a  mov 0xc2be,r4
0ac50e  mov r5,0xc08a
0ac512  mov 0xc2c0,r5
0ac516  mov r2,0xc08c
0ac51a  mov 0xc2c2,r2
0ac51e  rets
0ac520  LAB_0ac520: mov r4,#0x1
0ac522  mov 0xf82e,r4
0ac526  rets
*/
