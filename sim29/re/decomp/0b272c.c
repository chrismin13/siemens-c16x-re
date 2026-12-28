// FUN_0b272c @ 0b272c  (40 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0b272c(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  DAT_00e146 = 0;
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0xfdff;
  uVar2 = PSW;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = DAT_00fd38;
  uVar3 = PSW;
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0xfbff | ((uVar3 & 0x40) >> 6) << 10;
  FUN_0ae4fc(0x1b,0,1);
  return;
}


/* ---- disassembly ----
0b272c  movb 0xe146,0xff1c
0b2730  bclr 0xfd38.0x9
0b2732  mov r4,0x642a
0b2736  mov r5,[r4]
0b2738  shr r5,#0x8
0b273a  and r5,#0x1
0b273c  cmp r5,#0x0
0b273e  bmovn 0xff10.0x6,0xff10.0x3
0b2742  bmov 0xfd38.0xa,0xff10.0x6
0b2746  mov r12,#0x1b
0b274a  mov r13,#0x0
0b274c  mov r14,#0x1
0b274e  calls 0x0ae4fc
0b2752  rets
*/
