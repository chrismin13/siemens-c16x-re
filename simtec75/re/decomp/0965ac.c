// sys_time32_elapsed_us @ 0965ac  (136 bytes)

/* [unused] Time since a stored 32-bit clock value (pointer in R12) in microseconds, x 16/3 from the
   5.33 us clock, limited to 0xFFFFFFFF; result in R4/R5. No call and no pointer to it in the
   program */

undefined4 sys_time32_elapsed_us(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  short sVar5;
  short sVar6;
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  sVar5 = *(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  sys_time32_read();
  uVar2 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000);
  uVar3 = (uint)(uVar2 - uVar1) * 0x5555;
  uVar4 = (uint)((*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) - sVar5) -
                (ushort)(uVar2 < uVar1)) * 0x5555 + (uVar3 >> 0x10);
  uVar1 = (ushort)uVar4;
  if (uVar4 < 0x40000000) {
    uVar2 = (ushort)uVar3 >> 0xe;
    sVar5 = uVar1 * 4 + uVar2;
    sVar6 = ((short)(uVar4 >> 0x10) * 2 + (ushort)CARRY2(uVar1,uVar1)) * 2 +
            (ushort)CARRY2(uVar1 * 2,uVar1 * 2) + (ushort)CARRY2(uVar1 * 4,uVar2);
  }
  else {
    sVar5 = -1;
    sVar6 = -1;
  }
  return CONCAT22(sVar6,sVar5);
}


/* ---- disassembly ----
0965ac  mov [-r0],r9
0965ae  mov [-r0],r8
0965b0  mov [-r0],r7
0965b2  mov [-r0],r6
0965b4  mov r8,[r12]
0965b6  mov r9,[r12+#0x2]
0965ba  mov r6,r12
0965bc  calls 0x096634
0965c0  mov r12,r6
0965c2  mov r6,[r12+]
0965c4  mov r7,[r12]
0965c6  sub r6,r8
0965c8  subc r7,r9
0965ca  mov r12,r6
0965cc  mov r12,r7
0965ce  mov r13,0xff1c
0965d2  mov r8,r12
0965d4  mov r12,#0x5555
0965d8  mulu r8,r12
0965da  mov r9,0xfe0c
0965de  mov r8,0xfe0e
0965e2  mulu r6,r12
0965e4  mov r7,0xfe0c
0965e8  mov r6,0xfe0e
0965ec  mov r13,r6
0965ee  mov r13,r7
0965f0  mov r14,0xff1c
0965f4  add r8,r13
0965f6  addc r9,r14
0965f8  mov r14,r8
0965fa  mov r15,r9
0965fc  sub r14,#0x0
0965fe  subc r15,#0x4000
096602  jmpr cc_C,0x09660e
096604  mov r4,#0xffff
096608  mov r5,#0xffff
09660c  jmpr cc_UC,0x09662a
09660e  LAB_09660e: mov r4,r8
096610  mov r5,r9
096612  add r4,r4
096614  addc r5,r5
096616  add r4,r4
096618  addc r5,r5
09661a  and r7,#0x0
09661c  mov r8,r7
09661e  shr r6,#0xe
096620  shr r7,#0xe
096622  shl r8,#0x2
096624  or r6,r8
096626  add r4,r6
096628  addc r5,r7
09662a  LAB_09662a: mov r6,[r0+]
09662c  mov r7,[r0+]
09662e  mov r8,[r0+]
096630  mov r9,[r0+]
096632  rets
*/
