// crk_ang_postgap_60 @ 09d7c2  (34 bytes)

/* Runs at tooth 60, the end of the gap: crank input on again, T6 off, tooth counters running from
   real teeth, 0xFD8E.11 cleared (09d7de). Tooth 120 has its own copy at 09d7e4, which also sets the
   counters back to 0 */

void crk_ang_postgap_60(void)

{
  if ((v_crk_flags2 & 4) == 0) {
    __atomic(1);
    CCM3 = CCM3 & 0xfff | 0xa000;
    T6CON = T6CON & 0xffbf;
    T01CON = T01CON | 0x40;
    T78CON = T78CON | 0x40;
    if ((v_crk_flags2 & 0x100) == 0) {
      CRIC = 0;
    }
    T6IC = T6IC & 0xff7f;
    v_crk_flags2 = v_crk_flags2 & 0xf7ff;
  }
  FUN_09daf2();
  return;
}


/* ---- disassembly ----
09d7c2  jnb 0xfd8e.0x2,0x09d7c8
09d7c6  jmpr cc_UC,0x09d7e0
09d7c8  LAB_09d7c8: atomic #0x1
09d7ca  bfldh 0xff58,#0xf0,#0xa0
09d7ce  bclr 0xff48.0x6
09d7d0  bset 0xff50.0x6
09d7d2  bset 0xff20.0x6
09d7d4  jb 0xfd8e.0x8,0x09d7dc
09d7d8  mov 0xff6a,#0x0
09d7dc  LAB_09d7dc: bclr 0xff68.0x7
09d7de  bclr 0xfd8e.0xb
09d7e0  LAB_09d7e0: jmpa cc_UC,0x09daf2
*/
