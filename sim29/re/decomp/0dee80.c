// lib_crc16_arc_far @ 0dee80  (34 bytes)

/* table-driven reflected CRC-16/ARC over far buffer (R12=init, R13=off, R14=page, R15=len) using
   prog_crc16_arc_table at 0x90C9E (DPP1/EXTP 0x24) */

void lib_crc16_arc_far(ushort param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = param_2 + param_1;
  for (; param_1 < uVar1; param_1 = param_1 + 1) {
  }
  return;
}


/* ---- disassembly ----
0dee80  mov r4,r12
0dee82  add r15,r13
0dee84  jmpr cc_UC,0x0dee9c
0dee86  LAB_0dee86: extp r14, #0x1
0dee88  movb RL5,[r13+]
0dee8a  xorb RL5,RL4
0dee8c  movb RH5,#0x0
0dee8e  shl r5,#0x1
0dee90  extp 0x24, #0x1
0dee94  mov r5,[r5+#0xc9e]
0dee98  shr r4,#0x8
0dee9a  xor r4,r5
0dee9c  LAB_0dee9c: cmp r13,r15
0dee9e  jmpr cc_C,0x0dee86
0deea0  rets
*/
