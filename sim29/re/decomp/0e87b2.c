// FUN_0e87b2 @ 0e87b2  (38 bytes)

void FUN_0e87b2(void)

{
  ushort uVar1;
  
  uVar1 = T01CON;
  T01CON = uVar1 & 0xb0ff;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xb0ff;
  T1 = 0;
  T1 = 0;
  T1IC = 0x74;
  CC2IC = 0x75;
  uVar1 = T01CON;
  T01CON = uVar1 & 0xb0ff | 0x4300;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xb0ff | 0x4300;
  return;
}


/* ---- disassembly ----
0e87b2  bfldh 0xff50,#0x4f,#0x0
0e87b6  bfldh 0xff20,#0x4f,#0x0
0e87ba  mov 0xfe52,#0x0
0e87be  extr #0x1
0e87c0  mov 0xfe52,#0x0
0e87c4  mov 0xff9e,#0x74
0e87c8  extr #0x1
0e87ca  mov 0xff7c,#0x75
0e87ce  bfldh 0xff50,#0x4f,#0x43
0e87d2  bfldh 0xff20,#0x4f,#0x43
0e87d6  rets
*/
