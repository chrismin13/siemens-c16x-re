// FUN_0ab47e @ 0ab47e  (72 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0ab47e(void)

{
  ushort uVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar1 = DAT_00fd5a;
  if ((uVar1 & 0x100) == 0) {
    uVar2 = DAT_00e2c0;
    FUN_0973ea(0x506,0x3d,uVar2);
    uVar3 = FUN_0975b4(0x102a,0x3e);
    uVar1 = DAT_00d3ba;
    uVar4 = DAT_00d3ba;
    if (uVar3 == uVar4 || uVar3 < uVar1) {
      uVar1 = DAT_00fd2c;
      DAT_00fd2c = uVar1 & 0xdfff;
    }
    else {
      uVar4 = FUN_09909e(uVar3,_DAT_001a04);
      uVar1 = DAT_00d3ba;
      if (uVar1 <= uVar4) {
        uVar1 = DAT_00fd2c;
        DAT_00fd2c = uVar1 | 0x2000;
      }
    }
  }
  else {
    uVar1 = DAT_00fd2c;
    DAT_00fd2c = uVar1 & 0xdfff;
  }
  return;
}


/* ---- disassembly ----
0ab47e  mov [-r0],r9
0ab480  jnb 0xfd5a.0x8,0x0ab488
0ab484  bclr 0xfd2c.0xd
0ab486  jmpr cc_UC,0x0ab4c2
0ab488  LAB_0ab488: mov r12,#0x506
0ab48c  mov r13,#0x3d
0ab490  movbz r14,0xe2c0
0ab494  calls 0x0973ea
0ab498  mov r12,#0x102a
0ab49c  mov r13,#0x3e
0ab4a0  calls 0x0975b4
0ab4a4  mov r9,r4
0ab4a6  cmp r9,0xd3ba
0ab4aa  jmpr cc_UGT,0x0ab4b0
0ab4ac  bclr 0xfd2c.0xd
0ab4ae  jmpr cc_UC,0x0ab4c2
0ab4b0  LAB_0ab4b0: mov r12,r9
0ab4b2  mov r13,0x1a04
0ab4b6  calls 0x09909e
0ab4ba  cmp r4,0xd3ba
0ab4be  jmpr cc_C,0x0ab4c2
0ab4c0  bset 0xfd2c.0xd
0ab4c2  LAB_0ab4c2: mov r9,[r0+]
0ab4c4  rets
*/
