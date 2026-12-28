// FUN_0c7dd4 @ 0c7dd4  (90 bytes)

void FUN_0c7dd4(void)

{
  uint uVar1;
  ushort uVar2;
  byte bVar3;
  undefined2 uVar4;
  
  FUN_0c7d3a();
  FUN_0c8302();
  uVar4 = DAT_00d0d8;
  DAT_00d05c = uVar4;
  DAT_00d05e = uVar4;
  DAT_00d072 = 0;
  DAT_00d062 = 0;
  DAT_00d064 = 0;
  uVar2 = DAT_00d0d8;
  uVar1 = (uint)DAT_00196d;
  bVar3 = DAT_00e311;
  uVar4 = FUN_098d34(bVar3 + 300,0x16);
  uVar4 = FUN_09888e((short)(uVar2 * uVar1),(short)(uVar2 * uVar1 >> 0x10),uVar4);
  DAT_00d04c = uVar4;
  return;
}


/* ---- disassembly ----
0c7dd4  mov [-r0],r9
0c7dd6  mov [-r0],r8
0c7dd8  calls 0x0c7d3a
0c7ddc  calls 0x0c8302
0c7de0  mov r4,0xd0d8
0c7de4  mov 0xd05c,r4
0c7de8  mov 0xd05e,r4
0c7dec  mov 0xd072,0xff1c
0c7df0  mov 0xd062,0xff1c
0c7df4  mov 0xd064,0xff1c
0c7df8  mov r8,0xd0d8
0c7dfc  movbz r5,0x196d
0c7e00  mulu r8,r5
0c7e02  mov r9,0xfe0c
0c7e06  mov r8,0xfe0e
0c7e0a  movbz r12,0xe311
0c7e0e  add r12,#0x12c
0c7e12  mov r13,#0x16
0c7e16  calls 0x098d34
0c7e1a  mov r14,r4
0c7e1c  mov r12,r8
0c7e1e  mov r13,r9
0c7e20  calls 0x09888e
0c7e24  mov 0xd04c,r4
0c7e28  mov r8,[r0+]
0c7e2a  mov r9,[r0+]
0c7e2c  ret
*/
