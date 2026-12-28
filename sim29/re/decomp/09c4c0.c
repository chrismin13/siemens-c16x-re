// FUN_09c4c0 @ 09c4c0  (22 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_09c4c0(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd14;
  uVar3 = PSW;
  uVar2 = DAT_00fd14;
  DAT_00fd14 = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  return *(ushort *)(uint3)_DAT_006696 >> 8 & 1;
}


/* ---- disassembly ----
09c4c0  mov r4,0x6696
09c4c4  mov r5,[r4]
09c4c6  shr r5,#0x8
09c4c8  and r5,#0x1
09c4ca  cmp r5,#0x0
09c4cc  bmovn 0xff10.0x6,0xff10.0x3
09c4d0  bmov 0xfd14.0x3,0xff10.0x6
09c4d4  rets
*/
