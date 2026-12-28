// FUN_09c2b4 @ 09c2b4  (22 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_09c2b4(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd12;
  uVar3 = PSW;
  uVar2 = DAT_00fd12;
  DAT_00fd12 = uVar2 & 0xefff | ((uVar3 & 0x40) >> 6) << 0xc;
  return *(ushort *)(uint3)_DAT_006402 >> 8 & 1;
}


/* ---- disassembly ----
09c2b4  mov r4,0x6402
09c2b8  mov r5,[r4]
09c2ba  shr r5,#0x8
09c2bc  and r5,#0x1
09c2be  cmp r5,#0x0
09c2c0  bmovn 0xff10.0x6,0xff10.0x3
09c2c4  bmov 0xfd12.0xc,0xff10.0x6
09c2c8  rets
*/
