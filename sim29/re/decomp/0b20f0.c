// obd_clr_dist_reset @ 0b20f0  (46 bytes)

/* Reset distance-since-DTC-clear (0xC800, base 0xC80A/C80C) and warmup countdown 0xC3E6 = 0xF190F
    */

void obd_clr_dist_reset(void)

{
  undefined2 uVar1;
  undefined4 uVar2;
  
  v_obd_dist_since_clr = 0;
  uVar1 = v_odo_total_lo;
  uVar1 = v_odo_total_hi;
  uVar2 = lib_rt_div_u32();
  uVar1 = (undefined2)((uint)uVar2 >> 0x10);
  DAT_00c826 = (short)uVar2;
  DAT_00c828 = uVar1;
  DAT_00c80a = (short)uVar2;
  DAT_00c80c = uVar1;
  DAT_00c3e6 = c_obd_aging_cycles;
  return;
}


/* ---- disassembly ----
0b20f0  mov 0xc800,0xff1c
0b20f4  mov r4,0xc2b8
0b20f8  mov r5,0xc2ba
0b20fc  mov r10,#0xa
0b20fe  mov r11,#0x0
0b2100  calls 0x0df670
0b2104  mov 0xc826,r4
0b2108  mov 0xc828,r5
0b210c  mov 0xc80a,r4
0b2110  mov 0xc80c,r5
0b2114  movb RL4,0x190f
0b2118  movb 0xc3e6,RL4
0b211c  rets
*/
