// FUN_0c1e0e @ 0c1e0e  (26 bytes)

void FUN_0c1e0e(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  byte bVar4;
  
  uVar2 = DAT_00e2c0;
  bVar4 = FUN_09836c(0x71e0,uVar2);
  bVar1 = DAT_00e254;
  if (bVar1 <= bVar4) {
    uVar3 = DAT_00fd46;
    DAT_00fd46 = uVar3 & 0xdfff;
    return;
  }
  uVar3 = DAT_00fd46;
  DAT_00fd46 = uVar3 | 0x2000;
  return;
}


/* ---- disassembly ----
0c1e0e  mov r12,#0x71e0
0c1e12  movbz r13,0xe2c0
0c1e16  calls 0x09836c
0c1e1a  cmpb RL4,0xe254
0c1e1e  jmpr cc_NC,0x0c1e24
0c1e20  bset 0xfd46.0xd
0c1e22  ret
0c1e24  LAB_0c1e24: bclr 0xfd46.0xd
0c1e26  ret
*/
