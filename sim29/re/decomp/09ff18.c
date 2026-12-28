// FUN_09ff18 @ 09ff18  (16 bytes)

void FUN_09ff18(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd5c;
  if (((uVar1 & 0x1000) == 0) && (uVar1 = DAT_00fd18, (uVar1 & 0x4000) == 0)) {
    uVar1 = DAT_00fd1e;
    DAT_00fd1e = uVar1 & 0x7fff;
    return;
  }
  uVar1 = DAT_00fd1e;
  DAT_00fd1e = uVar1 | 0x8000;
  return;
}


/* ---- disassembly ----
09ff18  jb 0xfd5c.0xc,0x09ff24
09ff1c  jb 0xfd18.0xe,0x09ff24
09ff20  bclr 0xfd1e.0xf
09ff22  rets
09ff24  LAB_09ff24: bset 0xfd1e.0xf
09ff26  rets
*/
