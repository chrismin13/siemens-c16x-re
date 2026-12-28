// crk_capture_stop @ 094396  (76 bytes)

/* Switches the crank and cam inputs and their timers off (T0, T5, T6, T7; T1 keeps running) and
   tells the rest that there is no crank signal: 0xFD8C.6 = 0, 0xFD8C.3 = 1, segment times 0xF730,
   0xF744 and 0xF788 = 0xFFFF (= standstill). The crank interrupts hold their own copy of the same
   steps for a loss of sync */

void crk_capture_stop(void)

{
  S0EIC = S0EIC | 0xff;
  T6IC = T6IC | 0xff;
  __atomic(1);
  CC13IC = CC13IC | 0xff;
  __atomic(1);
  CC15IC = CC15IC | 0xff;
  T5IC = T5IC | 0xff;
  CRIC = CRIC | 0xff;
  T6CON = T6CON & 0xffbf;
  T5CON = T5CON & 0xffbf;
  T01CON = T01CON & 0xffbf;
  T78CON = T78CON & 0xffbf;
  v_crk_flags = v_crk_flags & 0xffbf | 8;
  v_crk_flags3 = v_crk_flags3 & 0xfffe;
  v_seg_time_t1 = 0xffff;
  DAT_00f732 = 0xffff;
  v_crk_flags2 = v_crk_flags2 & 0xffef;
  v_seg_period_t5 = 0xffff;
  v_tooth_period_x120 = 0xffff;
  __atomic(1);
  CCM3 = CCM3 & 0xf0ff;
  __atomic(1);
  CC14IC = CC14IC | 0xff;
  return;
}


/* ---- disassembly ----
094396  extr #0x1
094398  bfldl 0xff70,#0x0,#0xff
09439c  bfldl 0xff68,#0x0,#0xff
0943a0  atomic #0x1
0943a2  bfldl 0xff92,#0x0,#0xff
0943a6  atomic #0x1
0943a8  bfldl 0xff96,#0x0,#0xff
0943ac  bfldl 0xff66,#0x0,#0xff
0943b0  bfldl 0xff6a,#0x0,#0xff
0943b4  bclr 0xff48.0x6
0943b6  bclr 0xff46.0x6
0943b8  bclr 0xff50.0x6
0943ba  bclr 0xff20.0x6
0943bc  bclr 0xfd8c.0x6
0943be  bset 0xfd8c.0x3
0943c0  bclr 0xfd90.0x0
0943c2  mov 0xf730,0xff1e
0943c6  mov 0xf732,0xff1e
0943ca  bclr 0xfd8e.0x4
0943cc  mov 0xf788,0xff1e
0943d0  mov 0xf744,0xff1e
0943d4  atomic #0x1
0943d6  bfldh 0xff58,#0xf,#0x0
0943da  atomic #0x1
0943dc  bfldl 0xff94,#0x0,#0xff
0943e0  rets
*/
