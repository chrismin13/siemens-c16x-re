// sys_crc16_arc_step @ 09a286  (40 bytes)

/* Reflected CRC-16/ARC loop: processes R14 bytes from far ptr [R12] updating CRC [R13] using
   prog_crc16_arc_table 0x90C9E (page 0x24) and advances [R12] (S75 09b032) */

void sys_crc16_arc_step(ushort param_1,ushort param_2,short param_3)

{
  uint3 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = *(ushort *)((uint3)(param_2 & 0x3fff) + 0xf0000);
  uVar3 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  do {
    uVar1 = (uint3)uVar3;
    uVar3 = uVar3 + 1;
    uVar2 = uVar2 >> 8 ^
            *(ushort *)
             ((uint3)((ushort)(byte)(*(byte *)(uVar1 + (uint3)*(ushort *)
                                                               ((uint3)(param_1 + 2 & 0x3fff) +
                                                               0xf0000) * 0x10000) ^ (byte)uVar2) *
                      2 + 0xc9e) + 0x90000);
    param_3 = param_3 + -1;
  } while (param_3 != 0);
  *(ushort *)((uint3)(param_2 & 0x3fff) + 0xf0000) = uVar2;
  *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) = uVar3;
  return;
}


/* ---- disassembly ----
09a286  mov r4,[r13]
09a288  mov r1,[r12+#0x2]
09a28c  mov r15,[r12]
09a28e  LAB_09a28e: exts r1, #0x1
09a290  movb RL5,[r15+]
09a292  xorb RL5,RL4
09a294  movb RH5,#0x0
09a296  shl r5,#0x1
09a298  extp 0x24, #0x1
09a29c  mov r5,[r5+#0xc9e]
09a2a0  shr r4,#0x8
09a2a2  xor r4,r5
09a2a4  sub r14,#0x1
09a2a6  jmpr cc_NE,0x09a28e
09a2a8  mov [r13],r4
09a2aa  mov [r12],r15
09a2ac  ret
*/
