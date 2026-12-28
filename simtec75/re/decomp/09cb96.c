// crk_ang_first_tooth @ 09cb96  (22 bytes)

/* First crank tooth after a start or a restart: notes that teeth are seen (0xFD90.0, 0xFD8E.12),
   starts the stall timer T5, keeps the tooth time and waits for the second tooth (09cbac) */

undefined2 crk_ang_first_tooth(void)

{
  v_crk_flags3 = v_crk_flags3 | 1;
  v_crk_flags2 = v_crk_flags2 | 0x1000;
  T5CON = T5CON | 0x40;
  CC24 = CC24 + 1;
  if (CC24 <= T0) {
    S0EIC = S0EIC | 0x80;
  }
  return 0xcbac;
}


/* ---- disassembly ----
09cb96  bset 0xfd90.0x0
09cb98  bset 0xfd8e.0xc
09cb9a  bset 0xff46.0x6
09cb9c  mov r9,0xfe9e
09cba0  mov r4,#0xcbac
09cba4  sub 0xfe70,0xff1e
09cba8  jmpa cc_UC,0x09dafa
*/
