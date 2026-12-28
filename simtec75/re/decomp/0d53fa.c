// sys_kl15_on_check @ 0d53fa  (16 bytes)

/* Returns 1 when the ignition is on (FD8A.11) and pin P2.10 (FDE2.10) is low. P2.10 is the status
   line of the throttle motor driver: low = it reports switched off, the same pin the hello test
   099b88 needs low (error 4) and whose drop while driving gives P2118. The start-up wait 0xCC60
   then ends early */

undefined1 sys_kl15_on_check(void)

{
  if (((DAT_00fde2 & 0x400) == 0) && ((v_pwr_flags & 0x800) != 0)) {
    return 1;
  }
  return 0;
}


/* ---- disassembly ----
0d53fa  jb 0xfde2.0xa,0x0d5406
0d53fe  jnb 0xfd8a.0xb,0x0d5406
0d5402  movb RL4,#0x1
0d5404  rets
0d5406  LAB_0d5406: movb RL4,#0x0
0d5408  rets
*/
