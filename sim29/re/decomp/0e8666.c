// io_odrvB_init @ 0e8666  (44 bytes)

/* Initializes secondary SPI output driver RAM: clears fault words 0xF870..0xF880, sets mask
   0xF87C=0xFFFF, sync byte 0xF527=0x96 */

void io_odrvB_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd98;
  DAT_00fd98 = uVar1 & 0xfbff;
  DAT_00f872 = 0;
  DAT_00f870 = 0;
  DAT_00f874 = 0;
  DAT_00f880 = 0;
  DAT_00f876 = 0;
  DAT_00f878 = 0;
  DAT_00f87e = 0;
  DAT_00f87c = 0xffff;
  DAT_00f527 = 0x96;
  return;
}


/* ---- disassembly ----
0e8666  bclr 0xfd98.0xa
0e8668  mov 0xf872,0xff1c
0e866c  mov 0xf870,0xff1c
0e8670  mov 0xf874,0xff1c
0e8674  mov 0xf880,0xff1c
0e8678  mov 0xf876,0xff1c
0e867c  mov 0xf878,0xff1c
0e8680  mov 0xf87e,0xff1c
0e8684  mov 0xf87c,0xff1e
0e8688  movb RL4,#0x96
0e868c  movb 0xf527,RL4
0e8690  rets
*/
