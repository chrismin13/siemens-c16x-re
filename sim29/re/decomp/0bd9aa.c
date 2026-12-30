// obd_mode03_read_dtcs @ 0bd9aa  (94 bytes)

/* OBD-II Mode $03: reads stored emission DTC count (0af596 mask 0x440) and DTC list (0af33c) into
   response buffer */

void obd_mode03_read_dtcs(ushort param_1,char param_2,ushort param_3)

{
  undefined1 uVar1;
  char cVar2;
  char local_8 [2];
  
  *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 0;
  uVar1 = obd_dtc_count_filtered(0x440,1);
  DAT_00e1b1 = uVar1;
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = v_obd_dtc_cnt_last;
  cVar2 = obd_dtc_read_filtered(0x440,1,param_2 + -2,local_8,param_1 + 1);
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
0bd9aa  mov [-r0],r13
0bd9ac  mov [-r0],r9
0bd9ae  mov [-r0],r8
0bd9b0  sub r0,#0x2
0bd9b2  mov r8,r12
0bd9b4  mov r9,r14
0bd9b6  movb RL4,#0x0
0bd9b8  movb [r9],RL4
0bd9ba  mov r12,#0x440
0bd9be  mov r13,#0x1
0bd9c0  calls 0x0af596
0bd9c4  movb 0xe1b1,RL4
0bd9c8  mov r4,r8
0bd9ca  add r8,#0x1
0bd9cc  movb [r4],0xf3ea
0bd9d0  mov [-r0],r8
0bd9d2  mov r12,#0x440
0bd9d6  mov r13,#0x1
0bd9d8  movb RL4,[r0+#0x8]
0bd9dc  subb RL4,#0x2
0bd9de  movbz r14,RL4
0bd9e0  mov r15,#0x2
0bd9e2  add r15,r0
0bd9e4  calls 0x0af33c
0bd9e8  add r0,#0x2
0bd9ea  movb 0xe1b1,RL4
0bd9ee  cmpb RL4,#0x2
0bd9f0  jmpr cc_EQ,0x0bd9fa
0bd9f2  movb RL5,[r0]
0bd9f4  addb RL5,#0x2
0bd9f6  movb [r9],RL5
0bd9f8  jmpr cc_UC,0x0bd9fe
0bd9fa  LAB_0bd9fa: movb RL4,#0x0
0bd9fc  movb [r9],RL4
0bd9fe  LAB_0bd9fe: add r0,#0x2
0bda00  mov r8,[r0+]
0bda02  mov r9,[r0+]
0bda04  add r0,#0x2
0bda06  rets
*/
