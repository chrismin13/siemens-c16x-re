// can2_hw_bus_status @ 0e373a  (32 bytes)

/* CAN2 bus-off status query: reads C2CSR (0xEE00) bit 15, writes 3 (bus-off) or 0 (ok) into [R12+2]
    */

ushort can2_hw_bus_status(short param_1)

{
  ushort uVar1;
  
  uVar1 = DAT_0f2e00 & 0x8000;
  if (uVar1 == 0) {
    *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0xf0000) = 0;
  }
  else {
    *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0xf0000) = 3;
  }
  return uVar1;
}


/* ---- disassembly ----
0e373a  mov r13,#0xee00
0e373e  mov r4,[r13]
0e3740  and r4,#0x8000
0e3744  cmp r4,#0x0
0e3746  jmpr cc_EQ,0x0e3750
0e3748  movb RL4,#0x3
0e374a  movb [r12+#0x2],RL4
0e374e  jmpr cc_UC,0x0e3756
0e3750  LAB_0e3750: movb RL4,#0x0
0e3752  movb [r12+#0x2],RL4
0e3756  LAB_0e3756: movb RL4,#0x0
0e3758  rets
*/
