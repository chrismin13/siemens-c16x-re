// sys_crc_check_b @ 09b032  (40 bytes)

/* CRC-16/ARC step: R14 bytes from far pointer [R12] with CRC [R13] (table 0x93722); advances
   pointer */

void sys_crc_check_b(ushort param_1,ushort param_2,short param_3)

{
  uint3 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = *(ushort *)((uint3)(param_2 & 0x3fff) + 0x70000);
  uVar3 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  do {
    uVar1 = (uint3)uVar3;
    uVar3 = uVar3 + 1;
    uVar2 = uVar2 >> 8 ^
            *(ushort *)
             ((uint3)((ushort)(byte)(*(byte *)(uVar1 + (uint3)*(ushort *)
                                                               ((uint3)(param_1 + 2 & 0x3fff) +
                                                               0x70000) * 0x10000) ^ (byte)uVar2) *
                      2 + 0x3722 & 0x3fff) + 0x90000);
    param_3 = param_3 + -1;
  } while (param_3 != 0);
  *(ushort *)((uint3)(param_2 & 0x3fff) + 0x70000) = uVar2;
  *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) = uVar3;
  return;
}


/* ---- disassembly ----
09b032  mov r4,[r13]
09b034  mov r1,[r12+#0x2]
09b038  mov r15,[r12]
09b03a  LAB_09b03a: exts r1, #0x1
09b03c  movb RL5,[r15+]
09b03e  xorb RL5,RL4
09b040  movb RH5,#0x0
09b042  shl r5,#0x1
09b044  extp 0x24, #0x1
09b048  mov r5,[r5+#0x3722]
09b04c  shr r4,#0x8
09b04e  xor r4,r5
09b050  sub r14,#0x1
09b052  jmpr cc_NE,0x09b03a
09b054  mov [r13],r4
09b056  mov [r12],r15
09b058  rets
*/
