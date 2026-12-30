// obd_val_read_scale @ 0bd840  (158 bytes)

/* Reads 8/16-bit value at near RAM addr R12 with format type R13 (table 0x92AAA) and scales via
   0b23d8 -> 0xCDD6 */

undefined2 obd_val_read_scale(ushort param_1,byte param_2)

{
  char cVar1;
  undefined2 uVar2;
  
  v_obd_scale_out = 0;
  cVar1 = *(char *)((uint3)((ushort)param_2 * 10) + 0x92aaa);
  if (cVar1 == '\0') {
    DAT_00cdd2._0_1_ = *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  }
  else if (cVar1 == '\x01') {
    DAT_00cdd2._0_1_ = *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  }
  else if (cVar1 == '\x02') {
    DAT_00cdd2 = (ushort)*(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0xf0000) * 0x100 +
                 (ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  }
  else if (cVar1 == '\x03') {
    DAT_00cdd2 = (ushort)*(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0xf0000) * 0x100 +
                 (ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  }
  else {
    DAT_00cdd2._0_1_ = *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  }
  uVar2 = DAT_00cdd2;
  diag_pid_scale(uVar2,0xcdd0,param_2);
  uVar2 = v_obd_scale_out;
  DAT_00cdd6 = uVar2;
  return 0xcdd6;
}


/* ---- disassembly ----
0bd840  mov [-r0],r9
0bd842  mov [-r0],r7
0bd844  mov [-r0],r6
0bd846  mov r7,r13
0bd848  mov r9,r12
0bd84a  mov 0xcdd0,0xff1c
0bd84e  movbz r4,RL7
0bd850  mov r5,r4
0bd852  shl r5,#0x2
0bd854  add r5,r4
0bd856  shl r5,#0x1
0bd858  movb RL6,[r5+#0x6aaa]
0bd85c  cmpb RL6,#0x0
0bd85e  jmpr cc_EQ,0x0bd86e
0bd860  cmpb RL6,#0x1
0bd862  jmpr cc_EQ,0x0bd874
0bd864  cmpb RL6,#0x2
0bd866  jmpr cc_EQ,0x0bd87c
0bd868  cmpb RL6,#0x3
0bd86a  jmpr cc_EQ,0x0bd890
0bd86c  jmpr cc_UC,0x0bd8a4
0bd86e  LAB_0bd86e: movb 0xcdd2,[r9]
0bd872  jmpr cc_UC,0x0bd8b4
0bd874  LAB_0bd874: movb RL4,[r9]
0bd876  movb 0xcdd2,RL4
0bd87a  jmpr cc_UC,0x0bd8b4
0bd87c  LAB_0bd87c: movb RL4,[r9+#0x1]
0bd880  movbz r4,RL4
0bd882  shl r4,#0x8
0bd884  movb RL5,[r9]
0bd886  movbz r5,RL5
0bd888  add r4,r5
0bd88a  mov 0xcdd2,r4
0bd88e  jmpr cc_UC,0x0bd8b4
0bd890  LAB_0bd890: movb RL4,[r9+#0x1]
0bd894  movbz r4,RL4
0bd896  shl r4,#0x8
0bd898  movb RL5,[r9]
0bd89a  movbz r5,RL5
0bd89c  add r4,r5
0bd89e  mov 0xcdd2,r4
0bd8a2  jmpr cc_UC,0x0bd8b4
0bd8a4  LAB_0bd8a4: movb RL4,[r9+#0x1]
0bd8a8  movbz r4,RL4
0bd8aa  shl r4,#0x8
0bd8ac  movb RL5,[r9]
0bd8ae  addb RL4,RL5
0bd8b0  movb 0xcdd2,RL4
0bd8b4  LAB_0bd8b4: movbz r4,RL7
0bd8b6  mov [-r0],r4
0bd8b8  mov r4,#0xcdd0
0bd8bc  mov [-r0],r4
0bd8be  mov r5,0xcdd2
0bd8c2  mov [-r0],r5
0bd8c4  calls 0x0b23d8
0bd8c8  add r0,#0x6
0bd8ca  mov r4,0xcdd0
0bd8ce  mov 0xcdd6,r4
0bd8d2  mov r4,#0xcdd6
0bd8d6  mov r6,[r0+]
0bd8d8  mov r7,[r0+]
0bd8da  mov r9,[r0+]
0bd8dc  rets
*/
