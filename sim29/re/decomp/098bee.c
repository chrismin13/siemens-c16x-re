// FUN_098bee @ 098bee  (12 bytes)

undefined2 FUN_098bee(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar1 = MDH;
  uVar2 = DAT_00fe0f;
  return CONCAT11(uVar1,uVar2);
}


/* ---- disassembly ----
098bee  mulu r12,r13
098bf0  movb RH4,0xfe0c
098bf4  movb RL4,0xfe0f
098bf8  rets
*/
