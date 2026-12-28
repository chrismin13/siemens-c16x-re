// FUN_09d890 @ 09d890  (6 bytes)

void FUN_09d890(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd18;
  uVar3 = DAT_00fd5c;
  uVar2 = DAT_00fd18;
  DAT_00fd18 = uVar2 & 0xdfff | ((uVar3 & 0x1000) >> 0xc) << 0xd;
  return;
}


/* ---- disassembly ----
09d890  bmov 0xfd18.0xd,0xfd5c.0xc
09d894  rets
*/
