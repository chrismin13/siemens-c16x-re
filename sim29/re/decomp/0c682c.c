// FUN_0c682c @ 0c682c  (22 bytes)

void FUN_0c682c(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd4a;
  if (((uVar1 & 0x4000) != 0) && (uVar1 = DAT_00cede, (uVar1 & 1) == 0)) {
    DAT_00e24c = 0;
    uVar1 = DAT_00fd4a;
    DAT_00fd4a = uVar1 & 0xdfff;
  }
  return;
}


/* ---- disassembly ----
0c682c  jnb 0xfd4a.0xe,0x0c6840
0c6830  mov r4,0xcede
0c6834  and r4,#0x1
0c6836  cmp r4,#0x0
0c6838  jmpr cc_NE,0x0c6840
0c683a  movb 0xe24c,0xff1c
0c683e  bclr 0xfd4a.0xd
0c6840  LAB_0c6840: rets
*/
