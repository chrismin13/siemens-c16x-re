// FUN_09afaa @ 09afaa  (64 bytes)

void FUN_09afaa(void)

{
  undefined2 uVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  ushort uVar6;
  
  bVar2 = DAT_00e000;
  if ((bVar2 != 0) && (bVar5 = DAT_00e001, (ushort)bVar5 == 0xff - bVar2)) {
    cVar3 = DAT_00e000;
    DAT_00e000 = cVar3 + -1;
    cVar3 = DAT_00e001;
    DAT_00e001 = cVar3 + '\x01';
    uVar4 = DAT_00e000;
    DAT_00c880._1_1_ = uVar4;
    uVar4 = DAT_00e001;
    DAT_00c880._0_1_ = uVar4;
    uVar1 = DAT_00c880;
    DAT_00c292 = uVar1;
    uVar6 = DAT_00fd0e;
    DAT_00fd0e = uVar6 | 1;
    return;
  }
  uVar6 = DAT_00fd0e;
  DAT_00fd0e = uVar6 & 0xfffe;
  return;
}


/* ---- disassembly ----
09afaa  movb RL4,0xe000
09afae  cmpb RL4,#0x0
09afb0  jmpr cc_EQ,0x09afc2
09afb2  movbz r4,RL4
09afb4  mov r5,#0xff
09afb8  sub r5,r4
09afba  movbz r4,0xe001
09afbe  cmp r4,r5
09afc0  jmpr cc_EQ,0x09afc6
09afc2  LAB_09afc2: bclr 0xfd0e.0x0
09afc4  rets
09afc6  LAB_09afc6: addb 0xe000,0xff1e
09afca  subb 0xe001,0xff1e
09afce  movb RL4,0xe000
09afd2  movb 0xc881,RL4
09afd6  movb RL5,0xe001
09afda  movb 0xc880,RL5
09afde  mov r4,0xc880
09afe2  mov 0xc292,r4
09afe6  bset 0xfd0e.0x0
09afe8  rets
*/
