// FUN_0ac3ea @ 0ac3ea  (6 bytes)

void FUN_0ac3ea(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd2e;
  uVar3 = DAT_00fd5c;
  uVar2 = DAT_00fd2e;
  DAT_00fd2e = uVar2 & 0xff7f | ((uVar3 & 0x1000) >> 0xc) << 7;
  return;
}


/* ---- disassembly ----
0ac3ea  bmov 0xfd2e.0x7,0xfd5c.0xc
0ac3ee  rets
*/
