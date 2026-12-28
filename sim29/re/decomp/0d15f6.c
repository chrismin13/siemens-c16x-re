// FUN_0d15f6 @ 0d15f6  (24 bytes)

void FUN_0d15f6(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd66;
  if ((uVar2 & 0x400) != 0) {
    uVar2 = DAT_00fd66;
    DAT_00fd66 = uVar2 & 0xfdff;
    DAT_00d24c = 0xffff;
    return;
  }
  uVar2 = DAT_00fd66;
  DAT_00fd66 = uVar2 | 0x200;
  uVar1 = DAT_00c962;
  DAT_00d24c = uVar1;
  return;
}


/* ---- disassembly ----
0d15f6  jb 0xfd66.0xa,0x0d1606
0d15fa  bset 0xfd66.0x9
0d15fc  mov r4,0xc962
0d1600  mov 0xd24c,r4
0d1604  rets
0d1606  LAB_0d1606: bclr 0xfd66.0x9
0d1608  mov 0xd24c,0xff1e
0d160c  rets
*/
