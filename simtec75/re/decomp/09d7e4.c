// crk_ang_cycle_end_120 @ 09d7e4  (46 bytes)

/* angle action at tooth 120: T0 = T7 = 0, table pointer back to 0x93558 (720 degCA cycle) */

void crk_ang_cycle_end_120(void)

{
  T0 = 0;
  T7 = 0;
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
09d7e4  mov 0xfe50,0xff1c
09d7e8  mov 0xf050,0xff1c
09d7ec  mov r6,#0xb558
09d7f0  jnb 0xfd8e.0x2,0x09d7f6
09d7f4  jmpr cc_UC,0x09d80e
09d7f6  LAB_09d7f6: atomic #0x1
09d7f8  bfldh 0xff58,#0xf0,#0xa0
09d7fc  bclr 0xff48.0x6
09d7fe  bset 0xff50.0x6
09d800  caseD_17: bset 0xff20.0x6
09d802  jb 0xfd8e.0x8,0x09d80a
09d806  mov 0xff6a,#0x0
09d80a  LAB_09d80a: bclr 0xff68.0x7
09d80c  bclr 0xfd8e.0xb
09d80e  LAB_09d80e: jmpa cc_UC,0x09daf2
*/
