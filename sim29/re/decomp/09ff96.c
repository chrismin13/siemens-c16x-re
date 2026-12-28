// FUN_09ff96 @ 09ff96  (12 bytes)

void FUN_09ff96(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd5c;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = DAT_00fd22;
    DAT_00fd22 = uVar1 & 0xffbf;
    return;
  }
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
09ff96  jnb 0xfd5c.0xc,0x09ff9e
09ff9a  bset 0xfd22.0x6
09ff9c  rets
09ff9e  LAB_09ff9e: bclr 0xfd22.0x6
09ffa0  rets
*/
