// can2_hw_tx_direct @ 0e3678  (48 bytes)

/* CAN2 direct transmit on msg obj [R12+2]: writes MCR=0xFAFF (CPUUPD), copies 8 bytes from [R12+5],
   sets MCR=0xE7FF (TXRQ) */

undefined2 can2_hw_tx_direct(short param_1)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)
           ((uint3)(*(short *)((uint3)(param_1 + 2U & 0x3fff) + 0xf0000) + 4U & 0x3fff) + 0xf0000);
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0xfaff;
  can2_memcpy_thunk(uVar1 + 7,param_1 + 5,8);
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0xe7ff;
  return 0xe700;
}


/* ---- disassembly ----
0e3678  mov [-r0],r9
0e367a  mov [-r0],r8
0e367c  mov r8,r12
0e367e  mov r4,[r8+#0x2]
0e3682  mov r9,[r4+#0x4]
0e3686  mov r4,#0xfaff
0e368a  mov [r9],r4
0e368c  mov r12,r9
0e368e  add r12,#0x7
0e3690  mov r13,r8
0e3692  add r13,#0x5
0e3694  mov r14,#0x8
0e3696  calls 0x0e3afc
0e369a  mov r4,#0xe7ff
0e369e  mov [r9],r4
0e36a0  movb RL4,#0x0
0e36a2  mov r8,[r0+]
0e36a4  mov r9,[r0+]
0e36a6  rets
*/
