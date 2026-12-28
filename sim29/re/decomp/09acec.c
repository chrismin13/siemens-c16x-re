// FUN_09acec @ 09acec  (22 bytes)

void FUN_09acec(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  
  sVar3 = FUN_09add2();
  sVar1 = DAT_00e776;
  if (sVar3 + sVar1 != 0x539c) {
    uVar2 = PSW;
    PSW = uVar2 | 0x40;
    return;
  }
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf;
  return;
}


/* ---- disassembly ----
09acec  calls 0x09add2
09acf0  add r4,0xe776
09acf4  cmp r4,#0x539c
09acf8  jmpr cc_NE,0x09acfe
09acfa  bclr 0xff10.0x6
09acfc  rets
09acfe  LAB_09acfe: bset 0xff10.0x6
09ad00  rets
*/
