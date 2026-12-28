// FUN_0d3ce2 @ 0d3ce2  (108 bytes)

ushort FUN_0d3ce2(void)

{
  int iVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  uint uVar5;
  
  uVar3 = DAT_00cb08;
  uVar4 = DAT_00d05c;
  uVar3 = FUN_09909e(uVar3,uVar4 >> 5);
  DAT_00d29e = uVar3;
  uVar2 = DAT_00e382;
  FUN_0973ea(0xe2e,0x3d,uVar2);
  uVar3 = DAT_00d29e;
  FUN_097440(0x244,0x3d,uVar3);
  uVar5 = FUN_0974f2((short)&DAT_0019d2,0x3f);
  uVar4 = (ushort)uVar5;
  DAT_00f6da = uVar4;
  if (0xaaa9 < uVar4) {
    DAT_00f8e8 = 0xffff;
    return (ushort)(uVar5 >> 0x10);
  }
  iVar1 = (uVar5 & 0xffff) * 0xc000;
  DAT_00f8e8 = (ushort)iVar1 >> 0xf | (short)((uint)iVar1 >> 0x10) << 1;
  return uVar4 / 0xaaab;
}


/* ---- disassembly ----
0d3ce2  mov r12,0xcb08
0d3ce6  mov r13,0xd05c
0d3cea  shr r13,#0x5
0d3cec  calls 0x09909e
0d3cf0  mov 0xd29e,r4
0d3cf4  mov r12,#0xe2e
0d3cf8  mov r13,#0x3d
0d3cfc  movbz r14,0xe382
0d3d00  calls 0x0973ea
0d3d04  mov r12,#0x244
0d3d08  mov r13,#0x3d
0d3d0c  mov r14,0xd29e
0d3d10  calls 0x097440
0d3d14  mov r12,#0x19d2
0d3d18  mov r13,#0x3f
0d3d1c  calls 0x0974f2
0d3d20  mov 0xf6da,r4
0d3d24  cmp r4,#0xaaa9
0d3d28  jmpr cc_UGT,0x0d3d48
0d3d2a  mov r2,#0xc000
0d3d2e  mulu r4,r2
0d3d30  mov r5,0xfe0c
0d3d34  mov r4,0xfe0e
0d3d38  mov r2,r5
0d3d3a  shr r4,#0xf
0d3d3c  shr r5,#0xf
0d3d3e  shl r2,#0x1
0d3d40  or r4,r2
0d3d42  mov 0xf8e8,r4
0d3d46  rets
0d3d48  LAB_0d3d48: mov 0xf8e8,0xff1e
0d3d4c  rets
*/
