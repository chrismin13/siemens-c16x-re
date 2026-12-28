// FUN_099b12 @ 099b12  (10 bytes)

void FUN_099b12(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x10) != 0) {
    FUN_099c20();
  }
  return;
}


/* ---- disassembly ----
099b12  jnb 0xfdaa.0x4,0x099b1a
099b16  calls 0x099c20
099b1a  LAB_099b1a: rets
*/
