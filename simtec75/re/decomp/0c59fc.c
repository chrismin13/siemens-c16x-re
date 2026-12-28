// air_ve_init @ 0c59fc  (42 bytes)

/* startup init (0dcd76): clears MAF 0xD6D0, flags 0xFD56.1/0xFD54.15, VE temps 0xE0AE/E0BC, seeds
   baro ratio 0xE09A = 0xE09C, density corr 0xE0A4 = 0x8000 */

void air_ve_init(void)

{
  v_air_maf_flow = 0;
  DAT_00ca84 = 0x80;
  v_air_sens_flags = v_air_sens_flags & 0xfffd;
  v_air_flags = v_air_flags & 0x7fff;
  DAT_00e0bc = 0;
  DAT_00e0ae = 0;
  DAT_00e09a = v_air_baro_ratio_nvm;
  v_air_density_iat_ect = 0x8000;
  return;
}


/* ---- disassembly ----
0c59fc  mov 0xd6d0,0xff1c
0c5a00  movb RL1,#0x80
0c5a04  movb 0xca84,RL1
0c5a08  bclr 0xfd56.0x1
0c5a0a  bclr 0xfd54.0xf
0c5a0c  mov 0xe0bc,0xff1c
0c5a10  mov 0xe0ae,0xff1c
0c5a14  mov r12,0xe09c
0c5a18  mov 0xe09a,r12
0c5a1c  mov r13,#0x8000
0c5a20  mov 0xe0a4,r13
0c5a24  rets
*/
