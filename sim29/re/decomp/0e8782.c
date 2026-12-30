// io_p2_10_output_sync @ 0e8782  (18 bytes)

/* Mirrors 0xFDC6.10 to P2.10 output and 0xFDAA.13, sets DP2.10 as output; called from sys_main
   0e9882 */

void io_p2_10_output_sync(void)

{
  ushort uVar1;
  
  uVar1 = Ram00fdc6;
  if ((uVar1 & 0x400) == 0) {
    uVar1 = P2;
    P2 = uVar1 & 0xfbff;
    uVar1 = DAT_00fdaa;
    DAT_00fdaa = uVar1 & 0xdfff;
  }
  else {
    uVar1 = P2;
    P2 = uVar1 | 0x400;
    uVar1 = DAT_00fdaa;
    DAT_00fdaa = uVar1 | 0x2000;
  }
  uVar1 = DP2;
  DP2 = uVar1 | 0x400;
  return;
}


/* ---- disassembly ----
0e8782  jnb 0xfdc6.0xa,0x0e878c
0e8786  bset 0xffc0.0xa
0e8788  bset 0xfdaa.0xd
0e878a  jmpr cc_UC,0x0e8790
0e878c  LAB_0e878c: bclr 0xffc0.0xa
0e878e  bclr 0xfdaa.0xd
0e8790  LAB_0e8790: bset 0xffc2.0xa
0e8792  rets
*/
