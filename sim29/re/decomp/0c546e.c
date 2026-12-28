// FUN_0c546e @ 0c546e  (10 bytes)

void FUN_0c546e(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdae;
  if ((uVar1 & 1) == 0) {
    uVar1 = DAT_00fd4a;
    DAT_00fd4a = uVar1 & 0xff7f;
    uVar1 = DAT_00fdae;
    DAT_00fdae = uVar1 & 0xffdf;
  }
  return;
}


/* ---- disassembly ----
0c546e  jb 0xfdae.0x0,0x0c5476
0c5472  bclr 0xfd4a.0x7
0c5474  bclr 0xfdae.0x5
0c5476  LAB_0c5476: rets
*/
