// thr_adapt_warm_nvm_init @ 0d5164  (52 bytes)

/* Warm-reset NVM init (0dde54): writes default lower stops 0xF211C/E to 0xE780/2, seeds limp-home
   0xE4C8/A = 0xF2130/2, runs 0d5f4a */

void thr_adapt_warm_nvm_init(void)

{
  ushort uVar1;
  
  sys_ram_csum_write_u16(0xe780,c_thr_stop1_lo_def);
  sys_ram_csum_write_u16(0xe782,c_thr_stop2_lo_def);
  DAT_00e4c8 = c_thr_lh1_def;
  DAT_00e4ca = c_thr_lh2_def;
  thr_limphome_angle_calc();
  uVar1 = DAT_00fd7a;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = DAT_00fd78;
    DAT_00fd78 = uVar1 | 0x4000;
  }
  return;
}


/* ---- disassembly ----
0d5164  mov r12,#0xe780
0d5168  mov r13,0x211c
0d516c  calls 0x09aa3e
0d5170  mov r12,#0xe782
0d5174  mov r13,0x211e
0d5178  calls 0x09aa3e
0d517c  mov r4,0x2130
0d5180  mov 0xe4c8,r4
0d5184  mov r5,0x2132
0d5188  mov 0xe4ca,r5
0d518c  calls 0x0d5f4a
0d5190  jb 0xfd7a.0xc,0x0d5196
0d5194  bset 0xfd78.0xe
0d5196  LAB_0d5196: rets
*/
