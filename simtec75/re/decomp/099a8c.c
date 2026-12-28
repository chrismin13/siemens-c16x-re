// sys_l2_mon_arm @ 099a8c  (90 bytes)

/* Starts the watch over the ECU at the end of start-up (called once, 09681a): sets the SPI
   block-copy pointers, FD94.0 and .2 (start test), the life bits 0xFDEE = 0xA5A5, all flow counters
   0xCF04-0xCF0B = 3 and 0xCF12 = inverse of 0xCF11, then sets up the ROM test 09a9c2 */

void sys_l2_mon_arm(void)

{
  DAT_00fce6 = 0xf0b0;
  DAT_00fce0 = 0xf0b2;
  v_mon_status = v_mon_status | 5;
  v_wdm_seed = 0xa5a5;
  v_mon_alive_bits = 0xa5a5;
  DAT_00cf04 = 3;
  v_mon_flow_cnt0 = 3;
  v_mon_flow_cnt1 = 3;
  v_mon_flow_cnt2 = 3;
  v_mon_flow_cnt3 = 3;
  DAT_00cf09 = 3;
  DAT_00cf0a = 3;
  DAT_00cf0b = 3;
  DAT_00cf12 = ~v_wdm_rx_byte;
  sys_l2_romtest_init();
  return;
}


/* ---- disassembly ----
099a8c  mov r12,#0xf0b0
099a90  mov 0xfce6,r12
099a94  mov r12,#0xf0b2
099a98  mov 0xfce0,r12
099a9c  bset 0xfd94.0x0
099a9e  bset 0xfd94.0x2
099aa0  movb RL1,#0xa5
099aa4  movb 0xe7c8,RL1
099aa8  movb 0xe7c9,RL1
099aac  mov r12,0xe7c8
099ab0  mov 0xfdee,r12
099ab4  movb RL2,#0x3
099ab6  movb 0xcf04,RL2
099aba  movb 0xcf05,RL2
099abe  movb 0xcf06,RL2
099ac2  movb 0xcf07,RL2
099ac6  movb 0xcf08,RL2
099aca  movb 0xcf09,RL2
099ace  movb 0xcf0a,RL2
099ad2  movb 0xcf0b,RL2
099ad6  movb RL3,0xcf11
099ada  cplb RL3
099adc  movb 0xcf12,RL3
099ae0  calls 0x09a9c2
099ae4  rets
*/
