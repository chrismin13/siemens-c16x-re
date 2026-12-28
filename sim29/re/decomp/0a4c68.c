// FUN_0a4c68 @ 0a4c68  (48 bytes)

ushort FUN_0a4c68(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  ushort uVar2;
  
  uVar2 = 0xffff;
  for (; param_3 != 0; param_3 = param_3 + -1) {
    uVar2 = uVar2 << 8 ^
            *(ushort *)
             (uint3)((ushort)(byte)((byte)(uVar2 >> 8) ^
                                   *(byte *)((uint3)param_1 + (uint3)param_2 * 0x10000)) * 2 +
                    0x5a6a);
    bVar1 = 0xfffe < param_1;
    param_1 = param_1 + 1;
    param_2 = param_2 + bVar1;
  }
  return uVar2;
}


/* ---- disassembly ----
0a4c68  mov [-r0],r6
0a4c6a  mov r15,0xff1e
0a4c6e  jmpr cc_UC,0x0a4c8e
0a4c70  LAB_0a4c70: mov r4,r15
0a4c72  shr r4,#0x8
0a4c74  movb RL6,RL4
0a4c76  exts r13, #0x1
0a4c78  movb RL4,[r12]
0a4c7a  xorb RL6,RL4
0a4c7c  shl r15,#0x8
0a4c7e  movbz r4,RL6
0a4c80  shl r4,#0x1
0a4c82  mov r5,[r4+#0x5a6a]
0a4c86  xor r15,r5
0a4c88  add r12,#0x1
0a4c8a  addc r13,#0x0
0a4c8c  sub r14,#0x1
0a4c8e  LAB_0a4c8e: cmp r14,#0x0
0a4c90  jmpr cc_NE,0x0a4c70
0a4c92  mov r4,r15
0a4c94  mov r6,[r0+]
0a4c96  rets
*/
