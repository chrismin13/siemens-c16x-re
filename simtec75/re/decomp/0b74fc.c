// obd_dtc_to_fault_id @ 0b74fc  (76 bytes)

/* DTC number (R12) -> fault id 0..0x76 via table 0x90E90, 0xFF if none */

ushort obd_dtc_to_fault_id(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  while( true ) {
    uVar1 = uVar2 * 8 + 0x8e90;
    if ((*(char *)((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000) ==
         (char)(param_1 >> 8)) &&
       ((ushort)*(byte *)((uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 1U & 0x3fff) +
                         0x70000) +
        (ushort)*(byte *)((uint3)(uVar2 * 8 + 0x8e96 & 0x3fff) + 0x70000) == (param_1 & 0xff)))
    break;
    uVar2 = uVar2 + 1;
    if (0x76 < uVar2) {
      return 0xff;
    }
  }
  return uVar2;
}


/* ---- disassembly ----
0b74fc  mov r13,r12
0b74fe  and r13,#0xff00
0b7502  shr r13,#0x8
0b7504  mov r2,r13
0b7506  and r12,#0xff
0b750a  mov r1,r12
0b750c  mov r12,#0x0
0b750e  LAB_0b750e: mov r13,#0x8e90
0b7512  mov r14,r12
0b7514  shl r14,#0x3
0b7516  add r13,r14
0b7518  mov r14,[r13]
0b751a  movb RL3,[r14]
0b751c  cmpb RL3,RL2
0b751e  jmpr cc_NE,0x0b753a
0b7520  mov r14,[r13]
0b7522  movb RL3,[r14+#0x1]
0b7526  movbz r14,RL3
0b7528  movb RL3,[r13+#0x6]
0b752c  movbz r13,RL3
0b752e  add r14,r13
0b7530  movbz r13,RL1
0b7532  cmp r14,r13
0b7534  jmpr cc_NE,0x0b753a
0b7536  mov r4,r12
0b7538  rets
0b753a  LAB_0b753a: add r12,#0x1
0b753c  cmp r12,#0x77
0b7540  jmpr cc_C,0x0b750e
0b7542  movb RL4,#0xff
0b7546  rets
*/
