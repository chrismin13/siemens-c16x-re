// sys_task_2d_10ms_adc_avg @ 0d2912  (22 bytes)

/* Task 0x2D (10 ms Q2 standstill ADC avg): calls io_adc_seg_avg_calc (0e6a5a) and toggles 0xFD92.11
   when crank unsynced/stopped and 0xFD30.8 */

void sys_task_2d_10ms_adc_avg(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = v_crk_sync_flags;
  if ((((uVar1 & 0x400) == 0) || (uVar1 = v_crk_sync_flags, (uVar1 & 0x80) != 0)) &&
     (uVar1 = v_eng_state_flags, (uVar1 & 0x100) != 0)) {
    uVar1 = DAT_00fd92;
    uVar2 = DAT_00fd92;
    DAT_00fd92 = uVar2 & 0xf7ff | ((uVar1 & 0x800) >> 0xb ^ 1) << 0xb;
    io_adc_seg_avg_calc();
  }
  return;
}


/* ---- disassembly ----
0d2912  jnb 0xfdd4.0xa,0x0d291a
0d2916  jnb 0xfdd4.0x7,0x0d2926
0d291a  LAB_0d291a: jnb 0xfd30.0x8,0x0d2926
0d291e  bxor 0xfd92.0xb,0xfd1e.0x0
0d2922  calls 0x0e6a5a
0d2926  LAB_0d2926: rets
*/
