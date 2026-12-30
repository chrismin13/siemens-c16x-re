// sys_isr_t1_ovf @ 0eecd8  (6 bytes)

/* vec 0x21 T1IC: CAPCOM1 T1 (fcpu/64, 2.667 us, 174.76 ms/ovf) 16-bit overflow counter -> 0xF7C6++
    */

void sys_isr_t1_ovf(void)

{
  short sVar1;
  
  sVar1 = v_sys_t1_ovf;
  v_sys_t1_ovf = sVar1 + 1;
  return;
}


/* ---- disassembly ----
0eecd8  sub 0xf7c6,0xff1e
0eecdc  reti
*/
