// nvm_crc16_far @ 0e0000  (34 bytes)

/* CRC-16/ARC over R14 flash bytes starting at page R13 : offset R12, table in program at 0x93722
   (indexed as [r5+#0x3722] through DPP2 page 0x24, 0x0e0010), seed 0x000F (0x0e0000). Used for the
   adaptive-slot CRC at +0x7E2 by nvm_blk_write (0e0022) and nvm_sector_scan (0e0600) */

void nvm_crc16_far(ushort param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = param_2 + param_1;
  for (; param_1 < uVar1; param_1 = param_1 + 1) {
  }
  return;
}


/* ---- disassembly ----
0e0000  mov r4,#0xf
0e0002  add r14,r12
0e0004  jmpr cc_UC,0x0e001c
0e0006  LAB_0e0006: extp r13, #0x1
0e0008  movb RL5,[r12+]
0e000a  xorb RL5,RL4
0e000c  movb RH5,#0x0
0e000e  shl r5,#0x1
0e0010  extp 0x24, #0x1
0e0014  mov r5,[r5+#0x3722]
0e0018  shr r4,#0x8
0e001a  xor r4,r5
0e001c  LAB_0e001c: cmp r12,r14
0e001e  jmpr cc_C,0x0e0006
0e0020  rets
*/
