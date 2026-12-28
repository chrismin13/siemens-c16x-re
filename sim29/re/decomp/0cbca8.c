// FUN_0cbca8 @ 0cbca8  (52 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0cbca8(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  FUN_0cc58e();
  uVar1 = DAT_00fd58;
  DAT_00fd58 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd58;
  DAT_00fd58 = uVar1 & 0xfffd;
  uVar1 = DAT_00fd58;
  DAT_00fd58 = uVar1 & 0xfffb;
  uVar1 = DAT_00fd58;
  DAT_00fd58 = uVar1 & 0xfff7;
  DAT_00d17c = 0;
  DAT_00f7fa = 5;
  uVar1 = DAT_00fd56;
  DAT_00fd56 = uVar1 & 0x7fff;
  DAT_00d186 = 0;
  uVar1 = DAT_00fd58;
  DAT_00fd58 = uVar1 & 0xffbf;
  uVar2 = PSW;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = DAT_00fd58;
  uVar3 = PSW;
  uVar1 = DAT_00fd58;
  DAT_00fd58 = uVar1 & 0xfdff | ((uVar3 & 0x40) >> 6) << 9;
  return;
}


/* ---- disassembly ----
0cbca8  calla cc_UC,0x0cc58e
0cbcac  bclr 0xfd58.0x0
0cbcae  bclr 0xfd58.0x1
0cbcb0  bclr 0xfd58.0x2
0cbcb2  bclr 0xfd58.0x3
0cbcb4  mov 0xd17c,0xff1c
0cbcb8  mov r4,#0x5
0cbcba  mov 0xf7fa,r4
0cbcbe  bclr 0xfd56.0xf
0cbcc0  mov 0xd186,0xff1c
0cbcc4  bclr 0xfd58.0x6
0cbcc6  mov r5,0x64fc
0cbcca  mov r2,[r5]
0cbccc  shr r2,#0x6
0cbcce  and r2,#0x1
0cbcd0  cmp r2,#0x0
0cbcd2  bmovn 0xff10.0x6,0xff10.0x3
0cbcd6  bmov 0xfd58.0x9,0xff10.0x6
0cbcda  rets
*/
