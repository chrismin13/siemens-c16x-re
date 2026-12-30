// io_cc14_capture_init @ 0e31e0  (26 bytes)

/* Init CC14 (P2.14) falling-edge capture on T1 (CCM3[11:8]=0xA, CC14IC=0x10); enables CC14IC.IE if
   P7.7 high */

void io_cc14_capture_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd94;
  DAT_00fd94 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd94;
  DAT_00fd94 = uVar1 & 0xefff;
  uVar1 = DP2;
  DP2 = uVar1 & 0xbfff;
  uVar1 = DP2;
  DP2 = uVar1 & 0xbfff;
  uVar1 = CCM3;
  CCM3 = uVar1 & 0xf0ff | 0xa00;
  CC14IC = 0x10;
  uVar1 = P7;
  if ((uVar1 & 0x80) != 0) {
    uVar1 = CC14IC;
    CC14IC = uVar1 | 0x40;
  }
  return;
}


/* ---- disassembly ----
0e31e0  bclr 0xfd94.0xb
0e31e2  bclr 0xfd94.0xc
0e31e4  extr #0x1
0e31e6  bclr 0xffc2.0xe
0e31e8  bclr 0xffc2.0xe
0e31ea  bfldh 0xff58,#0xf,#0xa
0e31ee  mov 0xff94,#0x10
0e31f2  jnb 0xffd0.0x7,0x0e31f8
0e31f6  bset 0xff94.0x6
0e31f8  LAB_0e31f8: rets
*/
