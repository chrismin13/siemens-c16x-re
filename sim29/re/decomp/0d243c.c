// FUN_0d243c @ 0d243c  (28 bytes)

void FUN_0d243c(void)

{
  undefined1 uVar1;
  ushort uVar2;
  char cVar3;
  
  uVar2 = DAT_00fd72;
  if ((uVar2 & 1) != 0) {
    uVar1 = DAT_00e301;
    cVar3 = FUN_099064(uVar1,1);
    DAT_00e301 = cVar3;
    if (cVar3 == '\0') {
      uVar2 = DAT_00fd70;
      DAT_00fd70 = uVar2 | 0x1000;
      uVar2 = DAT_00fd72;
      DAT_00fd72 = uVar2 & 0xfffe;
    }
  }
  return;
}


/* ---- disassembly ----
0d243c  jnb 0xfd72.0x0,0x0d2456
0d2440  movbz r12,0xe301
0d2444  mov r13,#0x1
0d2446  calls 0x099064
0d244a  movb 0xe301,RL4
0d244e  cmpb RL4,#0x0
0d2450  jmpr cc_NE,0x0d2456
0d2452  bset 0xfd70.0xc
0d2454  bclr 0xfd72.0x0
0d2456  LAB_0d2456: rets
*/
