// FUN_09fc26 @ 09fc26  (14 bytes)

void FUN_09fc26(void)

{
  ushort uVar1;
  
  DAT_00c2ae = 0;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0x7fff;
  uVar1 = DAT_00fdf4;
  DAT_00fdf4 = uVar1 & 0xfffe;
  uVar1 = DAT_00fdf4;
  DAT_00fdf4 = uVar1 & 0xfffd;
  uVar1 = DAT_00fdf4;
  DAT_00fdf4 = uVar1 & 0xfffb;
  return;
}


/* ---- disassembly ----
09fc26  mov 0xc2ae,0xff1c
09fc2a  bclr 0xfdf2.0xf
09fc2c  bclr 0xfdf4.0x0
09fc2e  bclr 0xfdf4.0x1
09fc30  bclr 0xfdf4.0x2
09fc32  rets
*/
