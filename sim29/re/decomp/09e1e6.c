// FUN_09e1e6 @ 09e1e6  (50 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09e1e6(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd1a;
  uVar3 = PSW;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xfeff | ((uVar3 & 0x40) >> 6) << 8;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd1a;
  uVar3 = PSW;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xfdff | ((uVar3 & 0x40) >> 6) << 9;
  DAT_00e02a = DAT_001df4;
  return;
}


/* ---- disassembly ----
09e1e6  mov r4,0x633a
09e1ea  mov r5,[r4]
09e1ec  shr r5,#0x8
09e1ee  and r5,#0x1
09e1f0  cmp r5,#0x0
09e1f2  bmovn 0xff10.0x6,0xff10.0x3
09e1f6  bmov 0xfd1a.0x8,0xff10.0x6
09e1fa  mov r5,0x6330
09e1fe  mov r2,[r5]
09e200  shr r2,#0x8
09e202  and r2,#0x1
09e204  cmp r2,#0x0
09e206  bmovn 0xff10.0x6,0xff10.0x3
09e20a  bmov 0xfd1a.0x9,0xff10.0x6
09e20e  movb RL4,0x1df4
09e212  movb 0xe02a,RL4
09e216  rets
*/
