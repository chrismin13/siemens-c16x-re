// FUN_0c9c6c @ 0c9c6c  (100 bytes)

void FUN_0c9c6c(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  
  uVar2 = DAT_00fdf4;
  if ((uVar2 & 8) == 0) {
    uVar4 = DAT_00d198;
    uVar3 = DAT_00e30e;
    uVar4 = FUN_097c9a(0x7532,uVar4,uVar3);
    uVar3 = DAT_00e065;
    uVar1 = DAT_00e30e;
    uVar3 = FUN_0983a4(0x754a,uVar3,uVar1);
  }
  else {
    uVar4 = DAT_00d198;
    uVar3 = DAT_00e30e;
    uVar4 = FUN_097c9a(0x753e,uVar4,uVar3);
    uVar3 = DAT_00e065;
    uVar1 = DAT_00e30e;
    uVar3 = FUN_0983a4(0x7556,uVar3,uVar1);
  }
  uVar4 = FUN_098bee(uVar4,uVar3);
  DAT_00d106 = uVar4;
  return;
}


/* ---- disassembly ----
0c9c6c  mov [-r0],r9
0c9c6e  mov [-r0],r6
0c9c70  jnb 0xfdf4.0x3,0x0c9c9a
0c9c74  mov r12,#0x753e
0c9c78  mov r13,0xd198
0c9c7c  movbz r14,0xe30e
0c9c80  calls 0x097c9a
0c9c84  mov r9,r4
0c9c86  mov r12,#0x7556
0c9c8a  movbz r13,0xe065
0c9c8e  movbz r14,0xe30e
0c9c92  calls 0x0983a4
0c9c96  movb RL6,RL4
0c9c98  jmpr cc_UC,0x0c9cbe
0c9c9a  LAB_0c9c9a: mov r12,#0x7532
0c9c9e  mov r13,0xd198
0c9ca2  movbz r14,0xe30e
0c9ca6  calls 0x097c9a
0c9caa  mov r9,r4
0c9cac  mov r12,#0x754a
0c9cb0  movbz r13,0xe065
0c9cb4  movbz r14,0xe30e
0c9cb8  calls 0x0983a4
0c9cbc  movb RL6,RL4
0c9cbe  LAB_0c9cbe: mov r12,r9
0c9cc0  movbz r13,RL6
0c9cc2  calls 0x098bee
0c9cc6  mov 0xd106,r4
0c9cca  mov r6,[r0+]
0c9ccc  mov r9,[r0+]
0c9cce  rets
*/
