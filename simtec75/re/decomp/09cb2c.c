// crk_isr_angle @ 09cb2c  (8 bytes)

/* ISR CC24 (T7 tooth-counter compare, bank 0xF2C4): resumable state machine (R4 = state address,
   JMPI [R4]); sync search -> gap check -> cam-phase decision -> table-driven angle actions (table
   0x93558/0x93584: tooth,handler pairs over 120 tooth positions = 720 degCA) */

void crk_isr_angle(void)

{
  ushort in_r4;
  
                    /* WARNING: Could not recover jumptable at 0x09cb32. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)in_r4 | 0x90000))();
  return;
}


/* ---- disassembly ----
09cb2c  scxt 0xfe10,#0xf2c4
09cb30  nop
09cb32  jmpi cc_UC,[r4]
*/
