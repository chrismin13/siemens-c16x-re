// nvm_sector_mark_erased @ 0e09d0  (96 bytes)

/* after an erase, for the R15 slots of the sector at R14 : R13 set status bit0 in R12[] for each 2
   KB slot that reads completely blank (nvm_is_erased 0e05bc, 0x0e0a0e). Called by nvm_blk_write
   (0e0022) */

void nvm_sector_mark_erased(short param_1,ushort param_2,short param_3,ushort param_4)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  uVar4 = 0;
  if (param_4 != 0) {
    do {
      uVar1 = param_1 + uVar4;
      *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0;
      uVar2 = param_2 + uVar4 * 0x800;
      sVar3 = nvm_is_erased(uVar2 & 0x3fff,
                            (param_3 + (ushort)CARRY2(param_2,uVar4 * 0x800)) * 4 | uVar2 >> 0xe,
                            0x800);
      if (sVar3 == 0) {
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 1;
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < param_4);
  }
  return;
}


/* ---- disassembly ----
0e09d0  mov [-r0],r9
0e09d2  mov [-r0],r8
0e09d4  mov r8,#0x0
0e09d6  cmp r15,#0x0
0e09d8  jmpr cc_ULE,0x0e0a2a
0e09da  LAB_0e09da: movb RL1,#0x0
0e09dc  mov r9,r12
0e09de  add r9,r8
0e09e0  movb [r9],RL1
0e09e2  mov [-r0],r13
0e09e4  mov [-r0],r14
0e09e6  mov [-r0],r15
0e09e8  mov [-r0],r12
0e09ea  mov r2,r8
0e09ec  shl r2,#0xb
0e09ee  mov r3,#0x0
0e09f0  mov r13,[r0+#0x4]
0e09f4  mov r12,[r0+#0x6]
0e09f8  add r12,r2
0e09fa  addc r13,r3
0e09fc  mov [-r0],r12
0e09fe  shr r12,#0xe
0e0a00  shl r13,#0x2
0e0a02  or r13,r12
0e0a04  mov r12,[r0+]
0e0a06  and r12,#0x3fff
0e0a0a  mov r14,#0x800
0e0a0e  calls 0x0e05bc
0e0a12  mov r12,[r0+]
0e0a14  mov r15,[r0+]
0e0a16  mov r14,[r0+]
0e0a18  mov r13,[r0+]
0e0a1a  cmp r4,#0x0
0e0a1c  jmpr cc_NE,0x0e0a24
0e0a1e  movb RL1,[r9]
0e0a20  bset r1.0x0
0e0a22  movb [r9],RL1
0e0a24  LAB_0e0a24: add r8,#0x1
0e0a26  cmp r8,r15
0e0a28  jmpr cc_C,0x0e09da
0e0a2a  LAB_0e0a2a: mov r8,[r0+]
0e0a2c  mov r9,[r0+]
0e0a2e  rets
*/
