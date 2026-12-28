// FUN_0a6ac8 @ 0a6ac8  (60 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0a6ac8(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = DAT_00d198;
  if (_DAT_001cf6 < uVar1) {
    cVar2 = DAT_00e0bd;
    if (cVar2 == '\0') {
      uVar1 = DAT_00fd24;
      DAT_00fd24 = uVar1 | 0x20;
    }
    else {
      DAT_00e0bd = cVar2 + -1;
    }
  }
  else {
    DAT_00e0bd = DAT_001e3a;
    uVar1 = DAT_00fd24;
    DAT_00fd24 = uVar1 & 0xffdf;
  }
  uVar1 = DAT_00fd24;
  if ((((uVar1 & 0x40) != 0) && (uVar1 = DAT_00fdf4, (uVar1 & 0x100) == 0)) &&
     (uVar1 = DAT_00fd24, (uVar1 & 0x20) != 0)) {
    uVar1 = DAT_00fd24;
    DAT_00fd24 = uVar1 | 8;
    return;
  }
  uVar1 = DAT_00fd24;
  DAT_00fd24 = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
0a6ac8  mov r4,0xd198
0a6acc  cmp r4,0x1cf6
0a6ad0  jmpr cc_ULE,0x0a6ae6
0a6ad2  movb RL4,0xe0bd
0a6ad6  cmpb RL4,#0x0
0a6ad8  jmpr cc_ULE,0x0a6ae2
0a6ada  subb RL4,#0x1
0a6adc  movb 0xe0bd,RL4
0a6ae0  jmpr cc_UC,0x0a6af0
0a6ae2  LAB_0a6ae2: bset 0xfd24.0x5
0a6ae4  jmpr cc_UC,0x0a6af0
0a6ae6  LAB_0a6ae6: movb RL4,0x1e3a
0a6aea  movb 0xe0bd,RL4
0a6aee  bclr 0xfd24.0x5
0a6af0  LAB_0a6af0: jnb 0xfd24.0x6,0x0a6b00
0a6af4  jb 0xfdf4.0x8,0x0a6b00
0a6af8  jnb 0xfd24.0x5,0x0a6b00
0a6afc  bset 0xfd24.0x3
0a6afe  rets
0a6b00  LAB_0a6b00: bclr 0xfd24.0x3
0a6b02  rets
*/
