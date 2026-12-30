// sys_isr_t8_ovf @ 0eecde  (6 bytes)

/* vec 0x3E T8IC: CAPCOM2 T8 (fcpu/64, 2.667 us, 174.76 ms/ovf) 16-bit overflow counter -> 0xF7C8++
    */

void sys_isr_t8_ovf(void)

{
  short sVar1;
  
  sVar1 = v_sys_t8_ovf;
  v_sys_t8_ovf = sVar1 + 1;
  return;
}


/* ---- disassembly ----
0eecde  sub 0xf7c8,0xff1e
0eece2  reti
*/
