// cool_thst_fault_flag @ 0b5d92  (32 bytes)

/* Says whether the thermostat heater can be trusted: 0xFD42.7 = 1 with fault 7 (coolant sensor),
   fault 0x67, an electrical fault of the heater (0xFD42.8) or the engine stopped, else 0 (0b5daa,
   0b5dae). Only updated with ignition on (0xFD8A.11, .14), every 100 ms from 0cf418. Read by the
   coolant check 0a9e4c, 0a9e6c, 0a9e76 */

void cool_thst_fault_flag(void)

{
  if (((v_pwr_flags & 0x800) != 0) && ((v_pwr_flags & 0x4000) != 0)) {
    if (((v_flt_present_bits & 0x80) != 0) ||
       ((((DAT_00fdaa & 0x80) != 0 || ((v_drv_flags2 & 0x100) != 0)) || ((v_eng_flags & 1) != 0))))
    {
      v_drv_flags2 = v_drv_flags2 | 0x80;
      return;
    }
    v_drv_flags2 = v_drv_flags2 & 0xff7f;
  }
  return;
}


/* ---- disassembly ----
0b5d92  jnb 0xfd8a.0xb,0x0b5db0
0b5d96  jnb 0xfd8a.0xe,0x0b5db0
0b5d9a  jb 0xfd9e.0x7,0x0b5daa
0b5d9e  jb 0xfdaa.0x7,0x0b5daa
0b5da2  jb 0xfd42.0x8,0x0b5daa
0b5da6  jnb 0xfdbe.0x0,0x0b5dae
0b5daa  LAB_0b5daa: bset 0xfd42.0x7
0b5dac  rets
0b5dae  LAB_0b5dae: bclr 0xfd42.0x7
0b5db0  LAB_0b5db0: rets
*/
