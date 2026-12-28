// FUN_0d27d6 @ 0d27d6  (36 bytes)

void FUN_0d27d6(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  FUN_09a416();
  FUN_0e68ea();
  uVar1 = DAT_00fd98;
  uVar3 = DAT_00fd9a;
  uVar2 = DAT_00fd98;
  DAT_00fd98 = uVar2 & 0xfffb | uVar3 & 4;
  uVar2 = DAT_00fd9a;
  if ((uVar2 & 4) == 0) {
    FUN_0e6ffc();
    FUN_0e5f02();
    return;
  }
  FUN_0e5f02();
  FUN_0e6ffc();
  return;
}


/* ---- disassembly ----
0d27d6  calls 0x09a416
0d27da  calls 0x0e68ea
0d27de  bmov 0xfd98.0x2,0xfd9a.0x2
0d27e2  jnb 0xfd9a.0x2,0x0d27f0
0d27e6  calls 0x0e5f02
0d27ea  calls 0x0e6ffc
0d27ee  rets
0d27f0  LAB_0d27f0: calls 0x0e6ffc
0d27f4  calls 0x0e5f02
0d27f8  rets
*/
