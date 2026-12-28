// io_kl15_wait_boot @ 09428a  (62 bytes)

/* WARNING: Removing unreachable block (ram,0x0942a6) */
/* Boot wait: loops until ADC channel 14 (0xF9AE) reads at least 0xF8 (about 5.9 V, ignition on) or
   0x6DDD ticks of T1 (150 ms) have passed, and services the watchdog in the loop */

void io_kl15_wait_boot(void)

{
  while ((v_adc_kl15 & 0x3ff) < 0xf8) {
    __service_watchdog();
  }
  return;
}


/* ---- disassembly ----
09428a  mov r12,0xfe52
09428e  mov r13,0xf9ae
094292  and r13,#0x3ff
094296  cmp r13,#0xf8
09429a  jmpr cc_NC,0x0942c6
09429c  mov r13,0xfe52
0942a0  sub r13,r12
0942a2  cmp r13,#0x6ddd
0942a6  jmpr cc_NC,0x0942c6
0942a8  LAB_0942a8: srvwdt
0942ac  mov r13,0xf9ae
0942b0  and r13,#0x3ff
0942b4  cmp r13,#0xf8
0942b8  jmpr cc_NC,0x0942c6
0942ba  mov r13,0xfe52
0942be  sub r13,r12
0942c0  cmp r13,#0x6ddd
0942c4  jmpr cc_C,0x0942a8
0942c6  LAB_0942c6: rets
*/
