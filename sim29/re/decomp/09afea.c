// FUN_09afea @ 09afea  (10 bytes)

void FUN_09afea(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdfe;
  if ((uVar1 & 1) != 0) {
    FUN_09b054();
  }
  return;
}


/* ---- disassembly ----
09afea  jnb 0xfdfe.0x0,0x09aff2
09afee  calls 0x09b054
09aff2  LAB_09aff2: rets
*/
