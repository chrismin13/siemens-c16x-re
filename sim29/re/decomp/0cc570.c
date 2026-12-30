// misf_roughroad_flag_100ms @ 0cc570  (24 bytes)

/* Task 0x27 (100 ms): sets rough-road misfire inhibit 0xFD58.4 when 0xC946.4 set and 0xF2283 != 0
    */

void misf_roughroad_flag_100ms(void)

{
  ushort uVar1;
  
  uVar1 = v_can_rx_flags_a;
  if (((uVar1 & 0x10) != 0) && (DAT_0f2283 != '\0')) {
    uVar1 = v_mon_enable_flags;
    v_mon_enable_flags = uVar1 | 0x10;
    return;
  }
  uVar1 = v_mon_enable_flags;
  v_mon_enable_flags = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
0cc570  mov r4,0xc946
0cc574  jnb r4.0x4,0x0cc584
0cc578  movb RL4,0x2283
0cc57c  cmpb RL4,#0x0
0cc57e  jmpr cc_EQ,0x0cc584
0cc580  bset 0xfd58.0x4
0cc582  rets
0cc584  LAB_0cc584: bclr 0xfd58.0x4
0cc586  rets
*/
