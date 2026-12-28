// FUN_0e5ff0 @ 0e5ff0  (30 bytes)

void FUN_0e5ff0(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd96;
  DAT_00fd96 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd98;
  DAT_00fd98 = uVar1 & 0xfffe;
  DAT_00f506 = 0;
  FUN_0e6f74();
  FUN_0e8666();
  uVar1 = DAT_00fd98;
  DAT_00fd98 = uVar1 & 0xffef;
  uVar1 = DAT_00fd98;
  DAT_00fd98 = uVar1 & 0xffdf;
  DAT_00f507 = 0xd;
  func_0x000188();
  return;
}


/* ---- disassembly ----
0e5ff0  bclr 0xfd96.0xf
0e5ff2  bclr 0xfd98.0x0
0e5ff4  movb 0xf506,0xff1c
0e5ff8  calls 0x0e6f74
0e5ffc  calls 0x0e8666
0e6000  bclr 0xfd98.0x4
0e6002  bclr 0xfd98.0x5
0e6004  movb RL4,#0xd
0e6006  movb 0xf507,RL4
0e600a  trap #0x000188
0e600c  rets
*/
