// FUN_0d09b6 @ 0d09b6  (142 bytes)

void FUN_0d09b6(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd60;
  DAT_00fd60 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd60;
  DAT_00fd60 = uVar1 & 0xfdff;
  uVar1 = DAT_00fd62;
  DAT_00fd62 = uVar1 & 0xffbf;
  uVar1 = DAT_00fd62;
  DAT_00fd62 = uVar1 & 0xfdff;
  uVar1 = DAT_00fd62;
  DAT_00fd62 = uVar1 & 0xfbff;
  uVar1 = DAT_00fd62;
  DAT_00fd62 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd62;
  DAT_00fd62 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd62;
  DAT_00fd62 = uVar1 & 0x7fff;
  DAT_00d22a = 0;
  DAT_00d236 = 0;
  DAT_00d21e = 0;
  DAT_00d214 = 0;
  DAT_00d216 = 0;
  DAT_00d220 = 0;
  DAT_00d21a = 0;
  DAT_00d21c = 0;
  DAT_00d222 = 0;
  DAT_00d218 = 0;
  DAT_00d224 = 0;
  DAT_00d226 = 0;
  uVar1 = DAT_00fd62;
  DAT_00fd62 = uVar1 & 0xff7f;
  DAT_00e2e0 = DAT_00190b;
  DAT_00e2df = DAT_00190a;
  uVar1 = DAT_00fd64;
  DAT_00fd64 = uVar1 & 0xffdf;
  uVar1 = DAT_00fd64;
  DAT_00fd64 = uVar1 & 0xffbf;
  uVar1 = DAT_00fd64;
  DAT_00fd64 = uVar1 & 0xfffb;
  uVar1 = DAT_00fd64;
  DAT_00fd64 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd64;
  DAT_00fd64 = uVar1 & 0xffef;
  FUN_0ae63c(0x2d);
  FUN_0ae63c(0x2c);
  FUN_0ae63c(0x2b);
  FUN_0ae63c(0x2f);
  FUN_0ae63c(0x2e);
  FUN_0ae63c(0x2a);
  return;
}


/* ---- disassembly ----
0d09b6  bclr 0xfd60.0x8
0d09b8  bclr 0xfd60.0x9
0d09ba  bclr 0xfd62.0x6
0d09bc  bclr 0xfd62.0x9
0d09be  bclr 0xfd62.0xa
0d09c0  bclr 0xfd62.0x8
0d09c2  bclr 0xfd62.0xe
0d09c4  bclr 0xfd62.0xf
0d09c6  mov 0xd22a,0xff1c
0d09ca  mov 0xd236,0xff1c
0d09ce  mov 0xd21e,0xff1c
0d09d2  mov 0xd214,0xff1c
0d09d6  mov 0xd216,0xff1c
0d09da  mov 0xd220,0xff1c
0d09de  mov 0xd21a,0xff1c
0d09e2  mov 0xd21c,0xff1c
0d09e6  mov 0xd222,0xff1c
0d09ea  mov 0xd218,0xff1c
0d09ee  mov 0xd224,0xff1c
0d09f2  mov 0xd226,0xff1c
0d09f6  bclr 0xfd62.0x7
0d09f8  movb RL4,0x190b
0d09fc  movb 0xe2e0,RL4
0d0a00  movb RL5,0x190a
0d0a04  movb 0xe2df,RL5
0d0a08  bclr 0xfd64.0x5
0d0a0a  bclr 0xfd64.0x6
0d0a0c  bclr 0xfd64.0x2
0d0a0e  bclr 0xfd64.0x3
0d0a10  bclr 0xfd64.0x4
0d0a12  mov r12,#0x2d
0d0a16  calls 0x0ae63c
0d0a1a  mov r12,#0x2c
0d0a1e  calls 0x0ae63c
0d0a22  mov r12,#0x2b
0d0a26  calls 0x0ae63c
0d0a2a  mov r12,#0x2f
0d0a2e  calls 0x0ae63c
0d0a32  mov r12,#0x2e
0d0a36  calls 0x0ae63c
0d0a3a  mov r12,#0x2a
0d0a3e  calls 0x0ae63c
0d0a42  ret
*/
