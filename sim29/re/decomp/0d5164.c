// FUN_0d5164 @ 0d5164  (52 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0d5164(void)

{
  ushort uVar1;
  
  FUN_09aa3e((short)&DAT_00e780,_DAT_00211c);
  FUN_09aa3e((short)&DAT_00e782,_DAT_00211e);
  DAT_00e4c8 = _DAT_002130;
  DAT_00e4ca = _DAT_002132;
  FUN_0d5f4a();
  uVar1 = DAT_00fd7a;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = DAT_00fd78;
    DAT_00fd78 = uVar1 | 0x4000;
  }
  return;
}


/* ---- disassembly ----
0d5164  mov r12,#0xe780
0d5168  mov r13,0x211c
0d516c  calls 0x09aa3e
0d5170  mov r12,#0xe782
0d5174  mov r13,0x211e
0d5178  calls 0x09aa3e
0d517c  mov r4,0x2130
0d5180  mov 0xe4c8,r4
0d5184  mov r5,0x2132
0d5188  mov 0xe4ca,r5
0d518c  calls 0x0d5f4a
0d5190  jb 0xfd7a.0xc,0x0d5196
0d5194  bset 0xfd78.0xe
0d5196  LAB_0d5196: rets
*/
