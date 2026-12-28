// FUN_09ee8e @ 09ee8e  (32 bytes)

ushort FUN_09ee8e(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar1 = DAT_00fd1a;
  if (((uVar1 & 0x8000) == 0) && (uVar1 = DAT_00c946, (uVar1 & 1) != 0)) {
    uVar1 = DAT_00fd1c;
    DAT_00fd1c = uVar1 | 1;
  }
  uVar1 = DAT_00c946;
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar2 = DAT_00fd1a;
  uVar4 = PSW;
  uVar3 = DAT_00fd1a;
  DAT_00fd1a = uVar3 & 0x7fff | ((uVar4 & 0x40) >> 6) << 0xf;
  return uVar1 & 1;
}


/* ---- disassembly ----
09ee8e  jb 0xfd1a.0xf,0x09ee9c
09ee92  mov r4,0xc946
09ee96  jnb r4.0x0,0x09ee9c
09ee9a  bset 0xfd1c.0x0
09ee9c  LAB_09ee9c: mov r4,0xc946
09eea0  and r4,#0x1
09eea2  cmp r4,#0x0
09eea4  bmovn 0xff10.0x6,0xff10.0x3
09eea8  bmov 0xfd1a.0xf,0xff10.0x6
09eeac  rets
*/
