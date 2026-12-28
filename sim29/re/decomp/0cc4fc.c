// FUN_0cc4fc @ 0cc4fc  (66 bytes)

undefined2 FUN_0cc4fc(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 in_r5;
  
  bVar1 = DAT_00e30e;
  if (bVar1 <= DAT_001f53) {
    uVar3 = DAT_00fd56;
    DAT_00fd56 = uVar3 & 0xfbff;
    return in_r5;
  }
  uVar3 = DAT_00fdf4;
  if ((uVar3 & 8) != 0) {
    bVar1 = DAT_00e063;
    uVar2 = PSW;
    uVar3 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar2 = DAT_00fd56;
    uVar4 = PSW;
    uVar3 = DAT_00fd56;
    DAT_00fd56 = uVar3 & 0xfbff | ((uVar4 & 0x40) >> 6) << 10;
    return CONCAT11((char)((ushort)(1 << (ushort)bVar1) >> 8),
                    (byte)(1 << (ushort)bVar1) & DAT_0019bb);
  }
  bVar1 = DAT_00e062;
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar2 = DAT_00fd56;
  uVar4 = PSW;
  uVar3 = DAT_00fd56;
  DAT_00fd56 = uVar3 & 0xfbff | ((uVar4 & 0x40) >> 6) << 10;
  return CONCAT11((char)((ushort)(1 << (ushort)bVar1) >> 8),(byte)(1 << (ushort)bVar1) & DAT_0019bb)
  ;
}


/* ---- disassembly ----
0cc4fc  movb RL4,0xe30e
0cc500  cmpb RL4,0x1f53
0cc504  jmpr cc_ULE,0x0cc53a
0cc506  jb 0xfdf4.0x3,0x0cc522
0cc50a  movbz r4,0xe062
0cc50e  mov r5,#0x1
0cc510  shl r5,r4
0cc512  andb RL5,0x19bb
0cc516  cmpb RL5,#0x0
0cc518  bmovn 0xff10.0x6,0xff10.0x3
0cc51c  bmov 0xfd56.0xa,0xff10.0x6
0cc520  rets
0cc522  LAB_0cc522: movbz r4,0xe063
0cc526  mov r5,#0x1
0cc528  shl r5,r4
0cc52a  andb RL5,0x19bb
0cc52e  cmpb RL5,#0x0
0cc530  bmovn 0xff10.0x6,0xff10.0x3
0cc534  bmov 0xfd56.0xa,0xff10.0x6
0cc538  rets
0cc53a  LAB_0cc53a: bclr 0xfd56.0xa
0cc53c  rets
*/
