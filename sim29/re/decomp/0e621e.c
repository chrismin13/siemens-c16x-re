// ign_hw_off @ 0e621e  (64 bytes)

/* All ignition coils off: disables CC8IC, ESFR CC20IC, CC12IC, CC13IC, drives P2.12 & P2.13 low
   push-pull, clears coil state bits 0xFDA0.1..6 (S75 095c94) */

void ign_hw_off(void)

{
  ushort uVar1;
  
  uVar1 = CC8IC;
  CC8IC = uVar1 | 0xff;
  uVar1 = CCM2;
  CCM2 = uVar1 | 0xf;
  uVar1 = T6IC;
  T6IC = uVar1 | 0xff;
  __atomic(1);
  uVar1 = CC12IC;
  CC12IC = uVar1 | 0xff;
  uVar1 = CCM3;
  CCM3 = uVar1 | 0xf;
  uVar1 = DP2;
  DP2 = uVar1 & 0xefff;
  uVar1 = P2;
  P2 = uVar1 & 0xefff;
  uVar1 = DP2;
  DP2 = uVar1 | 0x1000;
  __atomic(1);
  uVar1 = CC13IC;
  CC13IC = uVar1 | 0xff;
  uVar1 = CCM3;
  CCM3 = uVar1 | 0xf0;
  uVar1 = DP2;
  DP2 = uVar1 & 0xdfff;
  uVar1 = P2;
  P2 = uVar1 & 0xdfff;
  uVar1 = DP2;
  DP2 = uVar1 | 0x2000;
  uVar1 = DAT_00fda0;
  DAT_00fda0 = uVar1 & 0xfffd;
  uVar1 = DAT_00fda0;
  DAT_00fda0 = uVar1 & 0xfff7;
  uVar1 = DAT_00fda0;
  DAT_00fda0 = uVar1 & 0xfffb;
  uVar1 = DAT_00fda0;
  DAT_00fda0 = uVar1 & 0xffef;
  uVar1 = DAT_00fda0;
  DAT_00fda0 = uVar1 & 0xffbf;
  uVar1 = DAT_00fda0;
  DAT_00fda0 = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
0e621e  bfldl 0xff88,#0x0,#0xff
0e6222  bfldl 0xff56,#0x0,#0xf
0e6226  extr #0x1
0e6228  bfldl 0xff68,#0x0,#0xff
0e622c  atomic #0x1
0e622e  bfldl 0xff90,#0x0,#0xff
0e6232  bfldl 0xff58,#0x0,#0xf
0e6236  extr #0x1
0e6238  bclr 0xffc2.0xc
0e623a  bclr 0xffc0.0xc
0e623c  bset 0xffc2.0xc
0e623e  atomic #0x1
0e6240  bfldl 0xff92,#0x0,#0xff
0e6244  bfldl 0xff58,#0x0,#0xf0
0e6248  extr #0x1
0e624a  bclr 0xffc2.0xd
0e624c  bclr 0xffc0.0xd
0e624e  bset 0xffc2.0xd
0e6250  bclr 0xfda0.0x1
0e6252  bclr 0xfda0.0x3
0e6254  bclr 0xfda0.0x2
0e6256  bclr 0xfda0.0x4
0e6258  bclr 0xfda0.0x6
0e625a  bclr 0xfda0.0x5
0e625c  rets
*/
