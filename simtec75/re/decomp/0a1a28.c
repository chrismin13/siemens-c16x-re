// io_ssc_err_isr @ 0a1a28  (12 bytes)

/* Interrupt for an SPI bus error: ends the running job, sets its error bit (0xFDEA.7 knock chip, .6
   watchdog, .5 chip A, .4 chip B) and clears the hardware error flags */

void io_ssc_err_isr(void)

{
  ushort in_r5;
  
                    /* WARNING: Could not recover jumptable at 0x0a1a32. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)((uint3)in_r5 + 0x936da) | 0xa0000))();
  return;
}


/* ---- disassembly ----
0a1a28  scxt 0xfe10,#0xf31a
0a1a2c  nop
0a1a2e  mov r0,[r5+#0xb6da]
0a1a32  jmpi cc_UC,[r0]
*/
