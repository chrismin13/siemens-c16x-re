// ccp_crc16 @ 0a9a64  (44 bytes)

/* BUILD_CHKSUM: CRC-16 (init 0xFFFF, MSB first, table 0x90680 = CCITT) over far memory */

ushort ccp_crc16(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  ushort uVar2;
  
  uVar2 = 0xffff;
  for (; param_3 != 0; param_3 = param_3 + -1) {
    uVar2 = uVar2 << 8 ^
            *(ushort *)
             ((uint3)(byte)((byte)(uVar2 >> 8) ^
                           *(byte *)((uint3)param_1 + (uint3)param_2 * 0x10000)) * 2 + 0x90680);
    bVar1 = 0xfffe < param_1;
    param_1 = param_1 + 1;
    param_2 = param_2 + bVar1;
  }
  return uVar2;
}


/* ---- disassembly ----
0a9a64  mov r15,0xff1e
0a9a68  cmp r14,#0x0
0a9a6a  jmpr cc_EQ,0x0a9a8c
0a9a6c  LAB_0a9a6c: mov r2,r15
0a9a6e  shr r2,#0x8
0a9a70  movb RL1,RL2
0a9a72  exts r13, #0x1
0a9a74  movb RL2,[r12]
0a9a76  xorb RL1,RL2
0a9a78  shl r15,#0x8
0a9a7a  movbz r1,RL1
0a9a7c  shl r1,#0x1
0a9a7e  mov r2,[r1+#0x8680]
0a9a82  xor r15,r2
0a9a84  add r12,#0x1
0a9a86  addc r13,#0x0
0a9a88  sub r14,#0x1
0a9a8a  jmpr cc_NE,0x0a9a6c
0a9a8c  LAB_0a9a8c: mov r4,r15
0a9a8e  rets
*/
