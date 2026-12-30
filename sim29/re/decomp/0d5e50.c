// thr_adapt_diag_reset @ 0d5e50  (76 bytes)

/* Diagnostic KWP ETC adaptation reset (called by 09b054): sets 0xFDF8.5 and resets NVM stops
   0xE780..0xE78A to cal defaults 0xF211C/E & 0xF2130/2 */

void thr_adapt_diag_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdf8;
  DAT_00fdf8 = uVar1 | 0x20;
  sys_ram_csum_write_u16(0xe784,c_thr_stop1_lo_def);
  sys_ram_csum_write_u16(0xe786,c_thr_stop2_lo_def);
  sys_ram_csum_write_u16(0xe780,c_thr_stop1_lo_def);
  sys_ram_csum_write_u16(0xe782,c_thr_stop2_lo_def);
  sys_ram_csum_write_u16(0xe788,c_thr_lh1_def);
  sys_ram_csum_write_u16(0xe78a,c_thr_lh2_def);
  return;
}


/* ---- disassembly ----
0d5e50  bset 0xfdf8.0x5
0d5e52  mov r12,#0xe784
0d5e56  mov r13,0x211c
0d5e5a  calls 0x09aa3e
0d5e5e  mov r12,#0xe786
0d5e62  mov r13,0x211e
0d5e66  calls 0x09aa3e
0d5e6a  mov r12,#0xe780
0d5e6e  mov r13,0x211c
0d5e72  calls 0x09aa3e
0d5e76  mov r12,#0xe782
0d5e7a  mov r13,0x211e
0d5e7e  calls 0x09aa3e
0d5e82  mov r12,#0xe788
0d5e86  mov r13,0x2130
0d5e8a  calls 0x09aa3e
0d5e8e  mov r12,#0xe78a
0d5e92  mov r13,0x2132
0d5e96  calls 0x09aa3e
0d5e9a  rets
*/
