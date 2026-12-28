// FUN_0a4d0e @ 0a4d0e  (22 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_0a4d0e(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd22;
  uVar3 = PSW;
  uVar2 = DAT_00fd22;
  DAT_00fd22 = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  return *(ushort *)(uint3)_DAT_006326 >> 8 & 1;
}


/* ---- disassembly ----
0a4d0e  mov r4,0x6326
0a4d12  mov r5,[r4]
0a4d14  shr r5,#0x8
0a4d16  and r5,#0x1
0a4d18  cmp r5,#0x0
0a4d1a  bmovn 0xff10.0x6,0xff10.0x3
0a4d1e  bmov 0xfd22.0x3,0xff10.0x6
0a4d22  rets
*/
