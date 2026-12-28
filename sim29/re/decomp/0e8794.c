// FUN_0e8794 @ 0e8794  (30 bytes)

void FUN_0e8794(void)

{
  short sVar1;
  ushort uVar2;
  
  SSCRIC = 0x5b;
  uVar2 = CCM6;
  CCM6 = uVar2 & 0xf0ff | 0xd00;
  sVar1 = T1;
  CC26 = sVar1 + 0x177;
  DAT_00f4f6 = 5;
  return;
}


/* ---- disassembly ----
0e8794  extr #0x1
0e8796  mov 0xff74,#0x5b
0e879a  bfldh 0xff26,#0xf,#0xd
0e879e  mov r4,0xfe52
0e87a2  add r4,#0x177
0e87a6  mov 0xfe74,r4
0e87aa  movb RL4,#0x5
0e87ac  movb 0xf4f6,RL4
0e87b0  rets
*/
