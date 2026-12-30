// ac_press_in_range_check @ 09d400  (24 bytes)

/* Called by 09cc72: returns PSW.C=1 if A/C pressure sensor disabled (c_ac_tq_mode==0) or neither
   low-press 0xFD16.1 nor high-press 0xFD16.2 active */

void ac_press_in_range_check(void)

{
  ushort uVar1;
  
  if ((c_ac_tq_mode != '\0') &&
     ((uVar1 = v_ac_ctrl_flags, (uVar1 & 2) != 0 || (uVar1 = v_ac_ctrl_flags, (uVar1 & 4) != 0)))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
09d400  movb RL4,0x2225
09d404  cmpb RL4,#0x0
09d406  jmpr cc_EQ,0x09d414
09d408  jb 0xfd16.0x1,0x09d410
09d40c  jnb 0xfd16.0x2,0x09d414
09d410  LAB_09d410: bclr 0xff10.0x6
09d412  rets
09d414  LAB_09d414: bset 0xff10.0x6
09d416  rets
*/
