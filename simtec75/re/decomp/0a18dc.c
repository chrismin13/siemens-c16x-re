// io_ssc_rx_isr @ 0a18dc  (12 bytes)

/* Interrupt for a byte received on the SPI bus: next byte for the running job through table
   0x936D2. Jobs: knock chip (5 bytes, echo sum checked), watchdog module (9-byte frame), output
   driver chip A, output driver chip B. The last byte ends the job */

void io_ssc_rx_isr(void)

{
  ushort in_r5;
  
                    /* WARNING: Could not recover jumptable at 0x0a18e6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)((uint3)in_r5 + 0x936d2) | 0xa0000))();
  return;
}


/* ---- disassembly ----
0a18dc  scxt 0xfe10,#0xf31a
0a18e0  nop
0a18e2  mov r0,[r5+#0xb6d2]
0a18e6  jmpi cc_UC,[r0]
*/
