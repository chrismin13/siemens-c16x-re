// crk_ang_reinit @ 09cb6e  (40 bytes)

/* WARNING: Removing unreachable block (ram,0x09db02) */
/* Never runs in this program: the only way in is the unused path in crk_ang_sync_start (09cb3a,
   needs 0xF752 not 0). It would arm the tooth counter again to stop at the next tooth and clear the
   cam edge counter 0xCD4B */

undefined2 crk_ang_reinit(void)

{
  __atomic(1);
  CC13IC = CC13IC & 0xffbf | 0xc0;
  v_cam_edge_cnt = 0;
  T0 = 0x1000;
  CC24 = SUB32(&PTR_DAT_071001,0);
  CCM6 = (CCM6 | 0xf) & 0xfffa | 0xf;
  S0EIC = S0EIC & 0xff7f;
  return 0xcb96;
}


/* ---- disassembly ----
09cb6e  bfldl 0xff26,#0x0,#0xf
09cb72  extr #0x1
09cb74  bclr 0xff70.0x7
09cb76  atomic #0x1
09cb78  bfldl 0xff92,#0x40,#0xc0
09cb7c  movb 0xcd4b,0xff1c
09cb80  extr #0x1
09cb82  mov 0xfe50,#0x1000
09cb86  mov 0xfe70,#0x1001
09cb8a  bfldl 0xff26,#0x5,#0xf
09cb8e  mov r4,#0xcb96
09cb92  jmpa cc_UC,0x09dafa
*/
