// FUN_0aca6c @ 0aca6c  (22 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_0aca6c(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd30;
  uVar3 = PSW;
  uVar2 = DAT_00fd30;
  DAT_00fd30 = uVar2 & 0xfffd | ((uVar3 & 0x40) >> 6) << 1;
  return *(ushort *)(uint3)_DAT_0066be >> 8 & 1;
}


/* ---- disassembly ----
0aca6c  mov r4,0x66be
0aca70  mov r5,[r4]
0aca72  shr r5,#0x8
0aca74  and r5,#0x1
0aca76  cmp r5,#0x0
0aca78  bmovn 0xff10.0x6,0xff10.0x3
0aca7c  bmov 0xfd30.0x1,0xff10.0x6
0aca80  rets
*/
