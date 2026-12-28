// tq_esp_init_a @ 0d2918  (18 bytes)

/* Takes back all stability-control (ESP/traction) torque requests at power-up (0ce89a): 0xCBA5 = 0,
   limits 0xE618/0xE61A = 0x7FFF = no limit. Same code as 0d292a */

void tq_esp_init_a(void)

{
  DAT_00cba5 = 0;
  v_esp_tq_lim_slow = 0x7fff;
  v_esp_tq_lim_fast = 0x7fff;
  return;
}


/* ---- disassembly ----
0d2918  movb 0xcba5,0xff1c
0d291c  mov r12,#0x7fff
0d2920  mov 0xe61a,r12
0d2924  mov 0xe618,r12
0d2928  rets
*/
