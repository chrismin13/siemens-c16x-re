// FUN_0acc92 @ 0acc92  (68 bytes)

void FUN_0acc92(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar2 = DAT_00e382;
  if (bVar2 < DAT_002157) {
    cVar1 = DAT_00e117;
    if (cVar1 != -1) {
      DAT_00e117 = cVar1 + '\x01';
    }
  }
  else {
    DAT_00e117 = 0;
  }
  bVar2 = DAT_00e117;
  if (bVar2 < DAT_001f0d) {
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 | 0x40;
  }
  else {
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 & 0xffbf;
  }
  uVar3 = DAT_00fd30;
  if (((uVar3 & 0x80) != 0) && (uVar3 = DAT_00fd30, (uVar3 & 0x40) != 0)) {
    uVar3 = DAT_00fdac;
    DAT_00fdac = uVar3 & 0xfffd;
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 | 0x20;
    return;
  }
  uVar3 = DAT_00fdac;
  DAT_00fdac = uVar3 | 2;
  uVar3 = DAT_00fd30;
  DAT_00fd30 = uVar3 & 0xffdf;
  return;
}


/* ---- disassembly ----
0acc92  movb RL4,0xe382
0acc96  cmpb RL4,0x2157
0acc9a  jmpr cc_NC,0x0accae
0acc9c  movb RL5,0xe117
0acca0  cmpb RL5,#0xff
0acca4  jmpr cc_NC,0x0accb2
0acca6  addb RL5,#0x1
0acca8  movb 0xe117,RL5
0accac  jmpr cc_UC,0x0accb2
0accae  LAB_0accae: movb 0xe117,0xff1c
0accb2  LAB_0accb2: movb RL4,0xe117
0accb6  cmpb RL4,0x1f0d
0accba  jmpr cc_NC,0x0accc0
0accbc  bset 0xfd30.0x6
0accbe  jmpr cc_UC,0x0accc2
0accc0  LAB_0accc0: bclr 0xfd30.0x6
0accc2  LAB_0accc2: jnb 0xfd30.0x7,0x0accd0
0accc6  jnb 0xfd30.0x6,0x0accd0
0accca  bclr 0xfdac.0x1
0acccc  bset 0xfd30.0x5
0accce  rets
0accd0  LAB_0accd0: bset 0xfdac.0x1
0accd2  bclr 0xfd30.0x5
0accd4  rets
*/
