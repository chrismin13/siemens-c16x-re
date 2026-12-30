// air_vol_corr_boot_init @ 0c8c3e  (36 bytes)

/* Boot init (0dd90c): initializes manifold volume/wall-correction filter state 0xE25A,
   0xD0C2..0xD0D0, 0xE259=1 */

void air_vol_corr_boot_init(void)

{
  DAT_00e25a = DAT_0f1e34;
  DAT_00d0cc = 0;
  DAT_00d0ce = 0;
  DAT_00d0d0 = 0;
  DAT_00d0c4 = 0;
  v_air_manif_vol_corr = 0;
  DAT_00e259 = 1;
  return;
}


/* ---- disassembly ----
0c8c3e  movb RL4,0x1e34
0c8c42  movb 0xe25a,RL4
0c8c46  mov 0xd0cc,0xff1c
0c8c4a  mov 0xd0ce,0xff1c
0c8c4e  mov 0xd0d0,0xff1c
0c8c52  mov 0xd0c4,0xff1c
0c8c56  mov 0xd0c2,0xff1c
0c8c5a  movb RL5,#0x1
0c8c5c  movb 0xe259,RL5
0c8c60  rets
*/
