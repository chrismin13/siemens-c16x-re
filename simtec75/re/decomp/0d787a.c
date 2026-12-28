// lam_ofs_filter @ 0d787a  (22 bytes)

/* When the engine stops: moves the stored rear-O2 correction 0xF4AA towards the current one 0xF4B4
   by 0x70536 (55706/65536 = 85 %). Runs once per stop, from 0dfbd8 (stall) and 0dfc12 (ignition off
   while running); it is not a running filter */

void lam_ofs_filter(void)

{
  DAT_00f4aa = lib_lerp_s16(DAT_00f4aa,v_lam_dly_trim_i,c_lam_ofs_filt_k);
  return;
}


/* ---- disassembly ----
0d787a  mov r12,0xf4aa
0d787e  mov r13,0xf4b4
0d7882  mov r14,0x536
0d7886  calls 0x0a4352
0d788a  mov 0xf4aa,r4
0d788e  rets
*/
