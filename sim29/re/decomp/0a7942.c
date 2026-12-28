// FUN_0a7942 @ 0a7942  (38 bytes)

void FUN_0a7942(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd24;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = DAT_00c92a;
    uVar2 = DAT_00c972;
    uVar3 = DAT_00c972;
    if (uVar1 == uVar3 || uVar1 < uVar2) {
      uVar1 = DAT_00fd24;
      DAT_00fd24 = uVar1 & 0xbfff;
    }
    else {
      uVar1 = DAT_00fd24;
      DAT_00fd24 = uVar1 | 0x4000;
    }
    uVar1 = DAT_00c92a;
    uVar2 = DAT_00c974;
    uVar3 = DAT_00c974;
    if (uVar1 != uVar3 && uVar2 <= uVar1) {
      uVar1 = DAT_00fd24;
      DAT_00fd24 = uVar1 | 0x8000;
      return;
    }
    uVar1 = DAT_00fd24;
    DAT_00fd24 = uVar1 & 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0a7942  jb 0xfd24.0xd,0x0a7966
0a7946  mov r4,0xc92a
0a794a  cmp r4,0xc972
0a794e  jmpr cc_ULE,0x0a7954
0a7950  bset 0xfd24.0xe
0a7952  jmpr cc_UC,0x0a7956
0a7954  LAB_0a7954: bclr 0xfd24.0xe
0a7956  LAB_0a7956: mov r4,0xc92a
0a795a  cmp r4,0xc974
0a795e  jmpr cc_ULE,0x0a7964
0a7960  bset 0xfd24.0xf
0a7962  rets
0a7964  LAB_0a7964: bclr 0xfd24.0xf
0a7966  LAB_0a7966: rets
*/
