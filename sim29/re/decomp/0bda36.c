// obd_mode07_read_dtcs @ 0bda36  (94 bytes)

/* OBD-II Mode $07: reads pending emission DTC count (0af596 mask 0x410) and DTC list (0af33c) into
   response buffer */

void obd_mode07_read_dtcs(ushort param_1,char param_2,ushort param_3)

{
  undefined1 uVar1;
  char cVar2;
  char local_8 [2];
  
  *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 0;
  uVar1 = obd_dtc_count_filtered(0x410,1);
  DAT_00e1b1 = uVar1;
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = v_obd_dtc_cnt_last;
  cVar2 = obd_dtc_read_filtered(0x410,1,param_2 + -2,local_8,param_1 + 1);
  DAT_00e1b1 = cVar2;
  if (cVar2 == '\x02') {
    *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 0;
  }
  else {
    *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) = local_8[0] + '\x02';
  }
  return;
}


/* ---- disassembly ----
0bda36  mov [-r0],r13
0bda38  mov [-r0],r9
0bda3a  mov [-r0],r8
0bda3c  sub r0,#0x2
0bda3e  mov r8,r12
0bda40  mov r9,r14
0bda42  movb RL4,#0x0
0bda44  movb [r9],RL4
0bda46  mov r12,#0x410
0bda4a  mov r13,#0x1
0bda4c  calls 0x0af596
0bda50  movb 0xe1b1,RL4
0bda54  mov r4,r8
0bda56  add r8,#0x1
0bda58  movb [r4],0xf3ea
0bda5c  mov [-r0],r8
0bda5e  mov r12,#0x410
0bda62  mov r13,#0x1
0bda64  movb RL4,[r0+#0x8]
0bda68  subb RL4,#0x2
0bda6a  movbz r14,RL4
0bda6c  mov r15,#0x2
0bda6e  add r15,r0
0bda70  calls 0x0af33c
0bda74  add r0,#0x2
0bda76  movb 0xe1b1,RL4
0bda7a  cmpb RL4,#0x2
0bda7c  jmpr cc_EQ,0x0bda86
0bda7e  movb RL5,[r0]
0bda80  addb RL5,#0x2
0bda82  movb [r9],RL5
0bda84  jmpr cc_UC,0x0bda8a
0bda86  LAB_0bda86: movb RL4,#0x0
0bda88  movb [r9],RL4
0bda8a  LAB_0bda8a: add r0,#0x2
0bda8c  mov r8,[r0+]
0bda8e  mov r9,[r0+]
0bda90  add r0,#0x2
0bda92  rets
*/
