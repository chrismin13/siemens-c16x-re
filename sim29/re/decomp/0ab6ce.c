// FUN_0ab6ce @ 0ab6ce  (54 bytes)

undefined4 FUN_0ab6ce(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
  uVar2 = DAT_00c2b8;
  uVar3 = DAT_00c2ba;
  uVar4 = DAT_00ca4c;
  uVar5 = DAT_00ca4e;
  sVar1 = (uVar3 - uVar5) - (ushort)(uVar2 < uVar4);
  if (sVar1 == 0 && uVar2 - uVar4 == 0 || (uVar3 < uVar5 || uVar3 == uVar5 && uVar2 < uVar4)) {
    DAT_00ca3c = 0;
    DAT_00ca3e = 0;
    return CONCAT22(sVar1,uVar2 - uVar4);
  }
  uVar2 = DAT_00c2b8;
  sVar1 = DAT_00c2ba;
  uVar3 = DAT_00ca4c;
  sVar6 = DAT_00ca4e;
  sVar1 = (sVar1 - sVar6) - (ushort)(uVar2 < uVar3);
  DAT_00ca3c = uVar2 - uVar3;
  DAT_00ca3e = sVar1;
  return CONCAT22(sVar1,uVar2 - uVar3);
}


/* ---- disassembly ----
0ab6ce  mov r4,0xc2b8
0ab6d2  mov r5,0xc2ba
0ab6d6  sub r4,0xca4c
0ab6da  subc r5,0xca4e
0ab6de  jmpr cc_ULE,0x0ab6fa
0ab6e0  mov r4,0xc2b8
0ab6e4  mov r5,0xc2ba
0ab6e8  sub r4,0xca4c
0ab6ec  subc r5,0xca4e
0ab6f0  mov 0xca3c,r4
0ab6f4  mov 0xca3e,r5
0ab6f8  rets
0ab6fa  LAB_0ab6fa: mov 0xca3c,0xff1c
0ab6fe  mov 0xca3e,0xff1c
0ab702  rets
*/
