// FUN_09c17c @ 09c17c  (80 bytes)

void FUN_09c17c(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = DAT_00cf7a;
  if (((sVar1 != 1) && (sVar1 != 2)) && (sVar1 != 3)) {
    uVar2 = DAT_00fd12;
    DAT_00fd12 = uVar2 & 0xffef;
    uVar2 = DAT_00fd12;
    DAT_00fd12 = uVar2 & 0xfff7;
    uVar2 = DAT_00fd12;
    DAT_00fd12 = uVar2 & 0xfffb;
    return;
  }
  if (DAT_0018a2 == '\x03') {
    uVar2 = DAT_00fd12;
    DAT_00fd12 = uVar2 | 0x10;
    uVar2 = DAT_00fd12;
    DAT_00fd12 = uVar2 & 0xfffb;
    uVar2 = DAT_00fd12;
    DAT_00fd12 = uVar2 & 0xfff7;
    return;
  }
  if (DAT_0018a2 != '\x02') {
    if (DAT_0018a2 == '\x01') {
      uVar2 = DAT_00fd12;
      DAT_00fd12 = uVar2 | 4;
      uVar2 = DAT_00fd12;
      DAT_00fd12 = uVar2 & 0xfff7;
      uVar2 = DAT_00fd12;
      DAT_00fd12 = uVar2 & 0xffef;
      return;
    }
    uVar2 = DAT_00fd12;
    DAT_00fd12 = uVar2 & 0xffef;
    uVar2 = DAT_00fd12;
    DAT_00fd12 = uVar2 & 0xfff7;
    uVar2 = DAT_00fd12;
    DAT_00fd12 = uVar2 & 0xfffb;
    return;
  }
  uVar2 = DAT_00fd12;
  DAT_00fd12 = uVar2 | 8;
  uVar2 = DAT_00fd12;
  DAT_00fd12 = uVar2 & 0xfffb;
  uVar2 = DAT_00fd12;
  DAT_00fd12 = uVar2 & 0xffef;
  return;
}


/* ---- disassembly ----
09c17c  mov r4,0xcf7a
09c180  cmp r4,#0x1
09c182  jmpr cc_EQ,0x09c18c
09c184  cmp r4,#0x2
09c186  jmpr cc_EQ,0x09c18c
09c188  cmp r4,#0x3
09c18a  jmpr cc_NE,0x09c1c4
09c18c  LAB_09c18c: movb RL4,0x18a2
09c190  cmpb RL4,#0x3
09c192  jmpr cc_NE,0x09c19c
09c194  bset 0xfd12.0x4
09c196  bclr 0xfd12.0x2
09c198  bclr 0xfd12.0x3
09c19a  rets
09c19c  LAB_09c19c: movb RL4,0x18a2
09c1a0  cmpb RL4,#0x2
09c1a2  jmpr cc_NE,0x09c1ac
09c1a4  bset 0xfd12.0x3
09c1a6  bclr 0xfd12.0x2
09c1a8  bclr 0xfd12.0x4
09c1aa  rets
09c1ac  LAB_09c1ac: movb RL4,0x18a2
09c1b0  cmpb RL4,#0x1
09c1b2  jmpr cc_NE,0x09c1bc
09c1b4  bset 0xfd12.0x2
09c1b6  bclr 0xfd12.0x3
09c1b8  bclr 0xfd12.0x4
09c1ba  rets
09c1bc  LAB_09c1bc: bclr 0xfd12.0x4
09c1be  bclr 0xfd12.0x3
09c1c0  bclr 0xfd12.0x2
09c1c2  rets
09c1c4  LAB_09c1c4: bclr 0xfd12.0x4
09c1c6  bclr 0xfd12.0x3
09c1c8  bclr 0xfd12.0x2
09c1ca  rets
*/
