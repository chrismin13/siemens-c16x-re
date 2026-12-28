// sys_isr_t8_ovf @ 09ffea  (6 bytes)

/* ISR T8 overflow: 0xF958 += 1 */

void sys_isr_t8_ovf(void)

{
  v_t8_ovf = v_t8_ovf + 1;
  return;
}


/* ---- disassembly ----
09ffea  sub 0xf958,0xff1e
09ffee  reti
*/
