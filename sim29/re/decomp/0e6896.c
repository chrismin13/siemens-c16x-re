// knk_window_hw_init @ 0e6896  (22 bytes)

/* Init knock measurement window pin P2.0 (CC0): drives low push-pull, CC0IC=0x19 (IE=0),
   CCM0[3:0]=0 */

void knk_window_hw_init(void)

{
  ushort uVar1;
  
  uVar1 = P2;
  P2 = uVar1 & 0xfffe;
  uVar1 = DP2;
  DP2 = uVar1 & 0xfffe;
  uVar1 = DP2;
  DP2 = uVar1 | 1;
  CC0IC = 0x19;
  uVar1 = CC0IC;
  CC0IC = uVar1 & 0xffbf;
  uVar1 = CCM0;
  CCM0 = uVar1 | 0xf;
  uVar1 = P2;
  P2 = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
0e6896  bclr 0xffc0.0x0
0e6898  extr #0x1
0e689a  bclr 0xffc2.0x0
0e689c  bset 0xffc2.0x0
0e689e  mov 0xff78,#0x19
0e68a2  bclr 0xff78.0x6
0e68a4  bfldl 0xff52,#0x0,#0xf
0e68a8  bclr 0xffc0.0x0
0e68aa  rets
*/
