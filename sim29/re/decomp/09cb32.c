// FUN_09cb32 @ 09cb32  (24 bytes)

void FUN_09cb32(void)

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
09cb32  jnb 0xfdf4.0x3,0x09cb40
09cb36  movb RL4,0xe063
09cb3a  movb 0xe013,RL4
09cb3e  rets
09cb40  LAB_09cb40: movb RL4,0xe062
09cb44  movb 0xe013,RL4
09cb48  rets
*/
