// FUN_0d949e @ 0d949e  (12 bytes)

undefined1 FUN_0d949e(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd82;
  uVar3 = PSW;
  uVar2 = DAT_00fd82;
  DAT_00fd82 = uVar2 & 0xfeff | ((uVar3 & 8) >> 3 ^ 1) << 8;
  return DAT_0022c6;
}


/* ---- disassembly ----
0d949e  movb RL4,0x22c6
0d94a2  cmpb RL4,#0x0
0d94a4  bmovn 0xfd82.0x8,0xff10.0x3
0d94a8  rets
*/
