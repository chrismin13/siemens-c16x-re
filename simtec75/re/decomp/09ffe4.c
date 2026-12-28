// sys_isr_t1_ovf @ 09ffe4  (6 bytes)

/* ISR T1 overflow: 0xF956 += 1 (high word of the 32-bit T1 timestamp, 5.333 us ticks) */

void sys_isr_t1_ovf(void)

{
  v_t1_ovf = v_t1_ovf + 1;
  return;
}


/* ---- disassembly ----
09ffe4  sub 0xf956,0xff1e
09ffe8  reti
*/
