// FUN_09cb1a @ 09cb1a  (24 bytes)

void FUN_09cb1a(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fdf4;
  if ((uVar2 & 8) == 0) {
    uVar1 = DAT_00e062;
    DAT_00e013 = uVar1;
    return;
  }
  uVar1 = DAT_00e063;
  DAT_00e013 = uVar1;
  return;
}


/* ---- disassembly ----
09cb1a  jnb 0xfdf4.0x3,0x09cb28
09cb1e  movb RL4,0xe063
09cb22  movb 0xe013,RL4
09cb26  rets
09cb28  LAB_09cb28: movb RL4,0xe062
09cb2c  movb 0xe013,RL4
09cb30  rets
*/
