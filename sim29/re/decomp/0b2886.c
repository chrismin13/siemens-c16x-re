// ign_afterstart_ramp_init @ 0b2886  (26 bytes)

/* Crank-exit init (0dde06): latch after-start ramp angle 0xE154 = 0xE166 and look up ramp step
   0xE153 = map(0x92D0C, ECT) */

void ign_afterstart_ramp_init(void)

{
  undefined1 uVar1;
  
  uVar1 = v_ign_adv_start;
  v_ign_afterstart_ang = uVar1;
  uVar1 = v_ect;
  uVar1 = lib_map1d_u8_x8(0x6d0c,uVar1);
  DAT_00e153 = uVar1;
  return;
}


/* ---- disassembly ----
0b2886  movb RL4,0xe166
0b288a  movb 0xe154,RL4
0b288e  mov r12,#0x6d0c
0b2892  movbz r13,0xe30e
0b2896  calls 0x0979ca
0b289a  movb 0xe153,RL4
0b289e  rets
*/
