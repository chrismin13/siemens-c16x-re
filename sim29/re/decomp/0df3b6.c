// nvm_flash_bank_blank_scan @ 0df3b6  (96 bytes)

/* scans R15 x 2 KB flash slots starting at (R14:R13) for all-0xFFFF blank status -> bit 0 of byte
   array [R12] */

void nvm_flash_bank_blank_scan(short param_1,ushort param_2,short param_3,ushort param_4)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  for (uVar4 = 0; uVar4 < param_4; uVar4 = uVar4 + 1) {
    uVar1 = param_1 + uVar4;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
    uVar2 = param_2 + uVar4 * 0x800;
    sVar3 = nvm_flash_blank_check_thunk
                      (uVar2 & 0x3fff,
                       (param_3 + (ushort)CARRY2(param_2,uVar4 * 0x800)) * 4 | uVar2 >> 0xe,0x800);
    if (sVar3 == 0) {
      *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) | 1;
    }
  }
  return;
}


/* ---- disassembly ----
0df3b6  mov [-r0],r15
0df3b8  mov [-r0],r14
0df3ba  mov [-r0],r13
0df3bc  mov [-r0],r9
0df3be  mov [-r0],r8
0df3c0  mov [-r0],r6
0df3c2  mov r8,r12
0df3c4  mov r9,#0x0
0df3c6  jmpr cc_UC,0x0df404
0df3c8  LAB_0df3c8: movb RL4,#0x0
0df3ca  mov r6,r8
0df3cc  add r6,r9
0df3ce  movb [r6],RL4
0df3d0  mov r4,r9
0df3d2  shl r4,#0xb
0df3d4  mov r5,#0x0
0df3d6  mov r12,[r0+#0x6]
0df3da  mov r13,[r0+#0x8]
0df3de  add r12,r4
0df3e0  addc r13,r5
0df3e2  mov [-r0],r12
0df3e4  shr r12,#0xe
0df3e6  shl r13,#0x2
0df3e8  or r13,r12
0df3ea  mov r12,[r0+]
0df3ec  and r12,#0x3fff
0df3f0  mov r14,#0x800
0df3f4  calls 0x0deebe
0df3f8  cmp r4,#0x0
0df3fa  jmpr cc_NE,0x0df402
0df3fc  movb RL4,[r6]
0df3fe  orb RL4,#0x1
0df400  movb [r6],RL4
0df402  LAB_0df402: add r9,#0x1
0df404  LAB_0df404: mov r4,[r0+#0xa]
0df408  cmp r9,r4
0df40a  jmpr cc_C,0x0df3c8
0df40c  mov r6,[r0+]
0df40e  mov r8,[r0+]
0df410  mov r9,[r0+]
0df412  add r0,#0x6
0df414  rets
*/
