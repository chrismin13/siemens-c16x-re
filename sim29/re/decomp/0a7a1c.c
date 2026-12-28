// FUN_0a7a1c @ 0a7a1c  (58 bytes)

void FUN_0a7a1c(void)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fdaa;
  DAT_00fdaa = uVar3 & 0xffef;
  uVar3 = DAT_00fd90;
  if ((uVar3 & 0x200) == 0) {
    cVar1 = DAT_00c2b2;
    DAT_00e092 = cVar1;
    cVar2 = DAT_00c2b3;
    DAT_00e093 = cVar2;
    if (cVar1 != '\0') {
      uVar3 = DAT_00fdaa;
      DAT_00fdaa = uVar3 | 0x10;
      if (cVar2 == '\x03') {
        DAT_00e092 = 0;
        DAT_00e093 = 0;
        return;
      }
      cVar1 = DAT_00e093;
      DAT_00e093 = cVar1 + '\x01';
      return;
    }
  }
  else {
    DAT_00e092 = 0;
    DAT_00e093 = 0;
  }
  return;
}


/* ---- disassembly ----
0a7a1c  bclr 0xfdaa.0x4
0a7a1e  jb 0xfd90.0x9,0x0a7a4c
0a7a22  movb RL4,0xc2b2
0a7a26  movb 0xe092,RL4
0a7a2a  movb RL5,0xc2b3
0a7a2e  movb 0xe093,RL5
0a7a32  cmpb RL4,#0x0
0a7a34  jmpr cc_EQ,0x0a7a54
0a7a36  bset 0xfdaa.0x4
0a7a38  cmpb RL5,#0x3
0a7a3a  jmpr cc_NE,0x0a7a46
0a7a3c  movb 0xe092,0xff1c
0a7a40  movb 0xe093,0xff1c
0a7a44  rets
0a7a46  LAB_0a7a46: subb 0xe093,0xff1e
0a7a4a  rets
0a7a4c  LAB_0a7a4c: movb 0xe092,0xff1c
0a7a50  movb 0xe093,0xff1c
0a7a54  LAB_0a7a54: rets
*/
