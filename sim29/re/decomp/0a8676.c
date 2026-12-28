// FUN_0a8676 @ 0a8676  (42 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0a8676(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd28;
  uVar3 = PSW;
  uVar2 = DAT_00fd28;
  DAT_00fd28 = uVar2 & 0xfffe | (uVar3 & 0x40) >> 6;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd28;
  uVar3 = PSW;
  uVar2 = DAT_00fd28;
  DAT_00fd28 = uVar2 & 0xfffd | ((uVar3 & 0x40) >> 6) << 1;
  return;
}


/* ---- disassembly ----
0a8676  mov r4,0x66a0
0a867a  mov r5,[r4]
0a867c  shr r5,#0x8
0a867e  and r5,#0x1
0a8680  cmp r5,#0x0
0a8682  bmovn 0xff10.0x6,0xff10.0x3
0a8686  bmov 0xfd28.0x0,0xff10.0x6
0a868a  mov r5,0x66aa
0a868e  mov r2,[r5]
0a8690  shr r2,#0x8
0a8692  and r2,#0x1
0a8694  cmp r2,#0x0
0a8696  bmovn 0xff10.0x6,0xff10.0x3
0a869a  bmov 0xfd28.0x1,0xff10.0x6
0a869e  rets
*/
