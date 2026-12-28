// sys_starter_kl15_on @ 0ce322  (22 bytes)

/* KL15-on starter init: clears 0xFD66.6/.7 (and .5 if v_starter_boot_tmr=0), sets
   v_starter_pn_delay = c_starter_pn_delay (0x702DD = 22) */

void sys_starter_kl15_on(void)

{
  ushort uVar1;
  
  uVar1 = v_ped_start_cat_flags & 0xffbf;
  if (v_starter_boot_tmr == '\0') {
    uVar1 = v_ped_start_cat_flags & 0xff9f;
  }
  v_ped_start_cat_flags = uVar1;
  v_starter_pn_delay = c_starter_pn_delay;
  v_ped_start_cat_flags = v_ped_start_cat_flags & 0xff7f;
  return;
}


/* ---- disassembly ----
0ce322  bclr 0xfd66.0x6
0ce324  movb RL1,0xcb42
0ce328  jmpr cc_NE,0x0ce32c
0ce32a  bclr 0xfd66.0x5
0ce32c  LAB_0ce32c: movb RL1,0x2dd
0ce330  movb 0xcb43,RL1
0ce334  bclr 0xfd66.0x7
0ce336  rets
*/
