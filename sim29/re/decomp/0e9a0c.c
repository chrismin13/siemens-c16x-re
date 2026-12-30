// sys_hw_resume @ 0e9a0c  (1 bytes)

/* GAP function: resumes HW after flash op (calls sys_tick_init 0e8794, sets PSW.IEN, calls
   io_adc_init 0e302a; exact twin of S75 097ada) */

void sys_hw_resume(void)

{
  ushort uVar1;
  
  sys_tick_init();
  uVar1 = PSW;
  PSW = uVar1 | 0x800;
  io_adc_init();
  return;
}


/* ---- disassembly ----
*/
