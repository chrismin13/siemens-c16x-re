// obd_ff_pid_read_scale @ 0bd8de  (204 bytes)

/* Reads & scales freeze-frame PID R12 from 0xCDB4 buffer via offset/type table 0x9304E -> [R13]
   [unused] */

void obd_ff_pid_read_scale(ushort param_1,ushort param_2)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  v_obd_scale_out = 0;
  DAT_00cdd2 = 0;
  cVar2 = DAT_00e1b1;
  if (cVar2 == '\x01') {
    uVar3 = (param_1 & 0xff) << 1;
    bVar1 = *(byte *)((uint3)uVar3 + 0x9304f);
    uVar4 = (ushort)*(byte *)((uint3)uVar3 + 0x9304e);
    uVar3 = uVar4 + 2;
    cVar2 = *(char *)((uint3)((ushort)bVar1 * 10) + 0x92aaa);
    if (cVar2 == '\0') {
      DAT_00cdd2._0_1_ = (&v_obd_ff_buf)[uVar3];
    }
    else if (cVar2 == '\x01') {
      DAT_00cdd2._0_1_ = *(undefined1 *)((uint3)(uVar4 + 0xcdb6 & 0x3fff) + 0xf0000);
    }
    else if (cVar2 == '\x02') {
      DAT_00cdd2 = (ushort)(byte)(&DAT_00cdb5)[uVar3] * 0x100 + (ushort)(byte)(&v_obd_ff_buf)[uVar3]
      ;
    }
    else if (cVar2 == '\x03') {
      DAT_00cdd2 = (ushort)(byte)(&DAT_00cdb5)[uVar3] * 0x100 + (ushort)(byte)(&v_obd_ff_buf)[uVar3]
      ;
    }
    else {
      DAT_00cdd2._0_1_ = (&v_obd_ff_buf)[uVar3];
    }
    uVar5 = DAT_00cdd2;
    diag_pid_scale(uVar5,0xcdd0,bVar1);
    uVar5 = v_obd_scale_out;
    *(undefined2 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = uVar5;
  }
  else {
    *(undefined2 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0;
  }
  return;
}


/* ---- disassembly ----
0bd8de  mov [-r0],r13
0bd8e0  mov [-r0],r9
0bd8e2  mov [-r0],r8
0bd8e4  mov [-r0],r7
0bd8e6  mov [-r0],r6
0bd8e8  mov r8,r12
0bd8ea  mov 0xcdd0,0xff1c
0bd8ee  mov 0xcdd2,0xff1c
0bd8f2  movb RL4,0xe1b1
0bd8f6  cmpb RL4,#0x1
0bd8f8  jmpr cc_NE,0x0bd996
0bd8fa  mov r5,r8
0bd8fc  movbz r1,RL5
0bd8fe  shl r1,#0x1
0bd900  movb RL6,[r1+#0x704f]
0bd904  movb RL5,[r1+#0x704e]
0bd908  movbz r9,RL5
0bd90a  add r9,#0x2
0bd90c  movbz r4,RL6
0bd90e  mov r5,r4
0bd910  shl r5,#0x2
0bd912  add r5,r4
0bd914  shl r5,#0x1
0bd916  movb RL7,[r5+#0x6aaa]
0bd91a  cmpb RL7,#0x0
0bd91c  jmpr cc_EQ,0x0bd92c
0bd91e  cmpb RL7,#0x1
0bd920  jmpr cc_EQ,0x0bd936
0bd922  cmpb RL7,#0x2
0bd924  jmpr cc_EQ,0x0bd942
0bd926  cmpb RL7,#0x3
0bd928  jmpr cc_EQ,0x0bd958
0bd92a  jmpr cc_UC,0x0bd96e
0bd92c  LAB_0bd92c: movb RL4,[r9+#0xcdb4]
0bd930  movb 0xcdd2,RL4
0bd934  jmpr cc_UC,0x0bd976
0bd936  LAB_0bd936: mov r4,#0xcdb4
0bd93a  add r4,r9
0bd93c  movb 0xcdd2,[r4]
0bd940  jmpr cc_UC,0x0bd976
0bd942  LAB_0bd942: movb RL4,[r9+#0xcdb5]
0bd946  movbz r4,RL4
0bd948  shl r4,#0x8
0bd94a  movb RL5,[r9+#0xcdb4]
0bd94e  movbz r5,RL5
0bd950  add r4,r5
0bd952  mov 0xcdd2,r4
0bd956  jmpr cc_UC,0x0bd976
0bd958  LAB_0bd958: movb RL4,[r9+#0xcdb5]
0bd95c  movbz r4,RL4
0bd95e  shl r4,#0x8
0bd960  movb RL5,[r9+#0xcdb4]
0bd964  movbz r5,RL5
0bd966  add r4,r5
0bd968  mov 0xcdd2,r4
0bd96c  jmpr cc_UC,0x0bd976
0bd96e  LAB_0bd96e: movb RL4,[r9+#0xcdb4]
0bd972  movb 0xcdd2,RL4
0bd976  LAB_0bd976: movbz r4,RL6
0bd978  mov [-r0],r4
0bd97a  mov r4,#0xcdd0
0bd97e  mov [-r0],r4
0bd980  mov r5,0xcdd2
0bd984  mov [-r0],r5
0bd986  calls 0x0b23d8
0bd98a  add r0,#0x6
0bd98c  mov r4,[r0+#0x8]
0bd990  mov [r4],0xcdd0
0bd994  jmpr cc_UC,0x0bd99e
0bd996  LAB_0bd996: mov r4,#0x0
0bd998  mov r5,[r0+#0x8]
0bd99c  mov [r5],r4
0bd99e  LAB_0bd99e: mov r6,[r0+]
0bd9a0  mov r7,[r0+]
0bd9a2  mov r8,[r0+]
0bd9a4  mov r9,[r0+]
0bd9a6  add r0,#0x2
0bd9a8  rets
*/
