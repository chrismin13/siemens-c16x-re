// FUN_09d432 @ 09d432  (22 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_09d432(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd18;
  uVar3 = PSW;
  uVar2 = DAT_00fd18;
  DAT_00fd18 = uVar2 & 0xfffe | (uVar3 & 0x40) >> 6;
  return *(ushort *)(uint3)_DAT_006678 >> 8 & 1;
}


/* ---- disassembly ----
09d432  mov r4,0x6678
09d436  mov r5,[r4]
09d438  shr r5,#0x8
09d43a  and r5,#0x1
09d43c  cmp r5,#0x0
09d43e  bmovn 0xff10.0x6,0xff10.0x3
09d442  bmov 0xfd18.0x0,0xff10.0x6
09d446  rets
*/
