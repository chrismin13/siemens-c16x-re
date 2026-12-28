// FUN_0e61d6 @ 0e61d6  (72 bytes)

void FUN_0e61d6(void)

{
  ushort uVar1;
  
  DAT_00f540 = 0;
  DAT_00f541 = 0;
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 | 0x20;
  __atomic(1);
  uVar1 = CC12IC;
  CC12IC = uVar1 | 0xff;
  uVar1 = CCM3;
  CCM3 = uVar1 | 0xf;
  CC12 = 0xfff;
  uVar1 = CC12IC;
  CC12IC = uVar1 & 0xff99 | 0xff;
  __atomic(1);
  uVar1 = CC13IC;
  CC13IC = uVar1 | 0xff;
  uVar1 = CCM3;
  CCM3 = uVar1 | 0xf0;
  CC13 = 0xfff;
  uVar1 = CC13IC;
  CC13IC = uVar1 & 0xff98 | 0xff;
  uVar1 = CC8IC;
  CC8IC = uVar1 | 0xff;
  uVar1 = CCM2;
  CCM2 = uVar1 | 0xf;
  uVar1 = CC8IC;
  CC8IC = uVar1 & 0xffa9 | 0xff;
  uVar1 = T6IC;
  T6IC = uVar1 | 0xff;
  uVar1 = T6IC;
  T6IC = uVar1 & 0xffa8 | 0xff;
  return;
}


/* ---- disassembly ----
0e61d6  movb 0xf540,0xff1c
0e61da  movb 0xf541,0xff1c
0e61de  bset 0xfd9e.0x5
0e61e0  atomic #0x1
0e61e2  bfldl 0xff90,#0x0,#0xff
0e61e6  bfldl 0xff58,#0x0,#0xf
0e61ea  mov 0xfe98,#0xfff
0e61ee  bfldl 0xff90,#0x66,#0xff
0e61f2  atomic #0x1
0e61f4  bfldl 0xff92,#0x0,#0xff
0e61f8  bfldl 0xff58,#0x0,#0xf0
0e61fc  mov 0xfe9a,#0xfff
0e6200  bfldl 0xff92,#0x67,#0xff
0e6204  bfldl 0xff88,#0x0,#0xff
0e6208  bfldl 0xff56,#0x0,#0xf
0e620c  bfldl 0xff88,#0x56,#0xff
0e6210  extr #0x1
0e6212  bfldl 0xff68,#0x0,#0xff
0e6216  extr #0x1
0e6218  bfldl 0xff68,#0x57,#0xff
0e621c  rets
*/
