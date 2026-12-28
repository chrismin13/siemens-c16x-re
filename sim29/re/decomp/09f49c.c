// FUN_09f49c @ 09f49c  (80 bytes)

void FUN_09f49c(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xffef;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xffdf;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xffbf;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xff7f;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xfeff;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xfdff;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xfbff;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xefff;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xdfff;
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xbfff;
  DAT_00c202 = 0;
  DAT_00c203 = 0;
  DAT_00c205 = 0;
  DAT_00c29a = 0;
  DAT_00c29c = 0;
  DAT_00c29e = 0;
  DAT_00c2a0 = 0;
  DAT_00c2a2 = 0;
  DAT_00c206 = 0;
  DAT_00c2a4 = 0;
  DAT_00c2a6 = 0;
  DAT_00c2a8 = 0;
  DAT_00c2aa = 0;
  DAT_00c2ac = 0;
  return;
}


/* ---- disassembly ----
09f49c  bclr 0xfdf2.0x4
09f49e  bclr 0xfdf2.0x5
09f4a0  bclr 0xfdf2.0x6
09f4a2  bclr 0xfdf2.0x7
09f4a4  bclr 0xfdf2.0x8
09f4a6  bclr 0xfdf2.0x9
09f4a8  bclr 0xfdf2.0xa
09f4aa  bclr 0xfdf2.0xb
09f4ac  bclr 0xfdf2.0xc
09f4ae  bclr 0xfdf2.0xd
09f4b0  bclr 0xfdf2.0xe
09f4b2  movb 0xc202,0xff1c
09f4b6  movb 0xc203,0xff1c
09f4ba  movb 0xc205,0xff1c
09f4be  mov 0xc29a,0xff1c
09f4c2  mov 0xc29c,0xff1c
09f4c6  mov 0xc29e,0xff1c
09f4ca  mov 0xc2a0,0xff1c
09f4ce  mov 0xc2a2,0xff1c
09f4d2  movb 0xc206,0xff1c
09f4d6  mov 0xc2a4,0xff1c
09f4da  mov 0xc2a6,0xff1c
09f4de  mov 0xc2a8,0xff1c
09f4e2  mov 0xc2aa,0xff1c
09f4e6  mov 0xc2ac,0xff1c
09f4ea  rets
*/
