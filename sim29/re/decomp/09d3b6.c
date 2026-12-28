// FUN_09d3b6 @ 09d3b6  (74 bytes)

void FUN_09d3b6(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  byte bVar4;
  
  uVar3 = DAT_00fd30;
  if (((((uVar3 & 0x100) == 0) && (uVar3 = DAT_00fdfe, (uVar3 & 2) == 0)) &&
      (bVar4 = DAT_00e382, DAT_002134 < bVar4)) &&
     ((bVar4 = DAT_00e311, bVar4 < DAT_002005 && (DAT_002009 < bVar4)))) {
    uVar2 = DAT_00e30e;
    bVar4 = FUN_099064(uVar2,bVar4);
    if ((bVar4 < DAT_001f72) &&
       ((cVar1 = DAT_00e018, cVar1 != '\0' && (cVar1 = DAT_00e019, cVar1 != '\0')))) {
      uVar3 = PSW;
      PSW = uVar3 | 0x40;
      return;
    }
  }
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf;
  return;
}


/* ---- disassembly ----
09d3b6  jb 0xfd30.0x8,0x09d3fc
09d3ba  jb 0xfdfe.0x1,0x09d3fc
09d3be  movb RL4,0xe382
09d3c2  cmpb RL4,0x2134
09d3c6  jmpr cc_ULE,0x09d3fc
09d3c8  movb RL5,0xe311
09d3cc  cmpb RL5,0x2005
09d3d0  jmpr cc_NC,0x09d3fc
09d3d2  cmpb RL5,0x2009
09d3d6  jmpr cc_ULE,0x09d3fc
09d3d8  movbz r12,0xe30e
09d3dc  movbz r13,RL5
09d3de  calls 0x099064
09d3e2  cmpb RL4,0x1f72
09d3e6  jmpr cc_NC,0x09d3fc
09d3e8  movb RL4,0xe018
09d3ec  cmpb RL4,#0x0
09d3ee  jmpr cc_EQ,0x09d3fc
09d3f0  movb RL5,0xe019
09d3f4  cmpb RL5,#0x0
09d3f6  jmpr cc_EQ,0x09d3fc
09d3f8  bset 0xff10.0x6
09d3fa  rets
09d3fc  LAB_09d3fc: bclr 0xff10.0x6
09d3fe  rets
*/
