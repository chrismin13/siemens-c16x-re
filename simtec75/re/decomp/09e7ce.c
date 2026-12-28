// inj_isr_cc25 @ 09e7ce  (12 bytes)

/* Interrupt CC25 (crank tooth compare): plans the coming injections, decides per event whether the
   skip pattern applies, and keeps the wall-film state 0xF6D6 up to date (09e864-09e89a: extra
   0xF6CA after skipped events, recovery 0xF6C8 per skip) */

void inj_isr_cc25(void)

{
  ushort in_r2;
  
  __atomic(1);
  PSW = PSW & 0xfff | 0x7000;
                    /* WARNING: Could not recover jumptable at 0x09e7d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)in_r2 | 0x90000))();
  return;
}


/* ---- disassembly ----
09e7ce  scxt 0xfe10,#0xf2f2
09e7d2  atomic #0x1
09e7d4  bfldh 0xff10,#0xf0,#0x70
09e7d8  jmpi cc_UC,[r2]
*/
