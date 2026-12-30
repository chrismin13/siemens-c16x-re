// io_drv_fault_bits_pop @ 0ab4c6  (92 bytes)

/* Reads 4-word smart-FET driver fault descriptor [R12]={mask, s2g_ptr, s2b_ptr, ol_ptr}, extracts
   3-bit fault code (bit2=OL, bit1=S2B, bit0=S2G), and atomically clears mask bits */

ushort io_drv_fault_bits_pop(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  uVar3 = 0;
  if ((*(ushort *)((uint3)(*(ushort *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
      & uVar1) != 0) {
    uVar3 = 4;
  }
  if ((*(ushort *)((uint3)(*(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
      & uVar1) != 0) {
    uVar3 = uVar3 | 2;
  }
  if ((*(ushort *)((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
      & uVar1) != 0) {
    uVar3 = uVar3 | 1;
  }
  uVar1 = ~uVar1;
  uVar2 = *(ushort *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & uVar1;
  uVar2 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & uVar1;
  uVar2 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & uVar1;
  return uVar3;
}


/* ---- disassembly ----
0ab4c6  mov [-r0],r7
0ab4c8  mov [-r0],r6
0ab4ca  mov r13,[r12]
0ab4cc  mov r14,#0x0
0ab4ce  mov r15,r12
0ab4d0  add r15,#0x6
0ab4d2  mov r4,[r15]
0ab4d4  mov r5,[r4]
0ab4d6  and r5,r13
0ab4d8  cmp r5,#0x0
0ab4da  jmpr cc_EQ,0x0ab4de
0ab4dc  mov r14,#0x4
0ab4de  LAB_0ab4de: mov r6,r12
0ab4e0  add r6,#0x4
0ab4e2  mov r4,[r6]
0ab4e4  mov r5,[r4]
0ab4e6  and r5,r13
0ab4e8  cmp r5,#0x0
0ab4ea  jmpr cc_EQ,0x0ab4ee
0ab4ec  or r14,#0x2
0ab4ee  LAB_0ab4ee: mov r7,r12
0ab4f0  add r7,#0x2
0ab4f2  mov r4,[r7]
0ab4f4  mov r5,[r4]
0ab4f6  and r5,r13
0ab4f8  cmp r5,#0x0
0ab4fa  jmpr cc_EQ,0x0ab4fe
0ab4fc  or r14,#0x1
0ab4fe  LAB_0ab4fe: mov r1,r13
0ab500  cpl r1
0ab502  mov r4,[r15]
0ab504  mov r5,[r4]
0ab506  and r5,r1
0ab508  mov [r4],r5
0ab50a  mov r4,[r6]
0ab50c  mov r5,[r4]
0ab50e  and r5,r1
0ab510  mov [r4],r5
0ab512  mov r4,[r7]
0ab514  mov r5,[r4]
0ab516  and r5,r1
0ab518  mov [r4],r5
0ab51a  mov r4,r14
0ab51c  mov r6,[r0+]
0ab51e  mov r7,[r0+]
0ab520  rets
*/
