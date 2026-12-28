// inj_isr_cc0 @ 09df48  (22 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Switch with 1 destination removed at 0x09df5c : 256 cases all go to same destination */
/* Makes the injections of injector index 0 (cylinder 1, pin P2.0, low = open). State byte (RL3 of
   register bank 0xF2F2) picks the step from table 0x935BA. 09df5e: add the last pulse to the
   used-fuel sum, wait for the start tooth 0xCD22 + 107. 09dfb4: at that tooth skip the event if the
   skip pattern (0xF6E6, 0xF6E8) or the cut bit CD26.0 says so, else open the injector NOW and let
   the timer close it after amount (0xF6B2 plus wall-film term) x 0xF6B8 / 4096 + dead time 0xF6C0.
   09e0e6: closed; if the wanted amount has grown by more than 0xF6AE meanwhile, one short make-up
   pulse follows (09e132, FDEC.8 cleared so the driver check ignores it). 09e096: start-up pulse
   with amount 0xF6B6. So the calculated angle is the START of the injection */

void inj_isr_cc0(void)

{
  __atomic(1);
  PSW = PSW & 0xfff | 0x7000;
  CCM0 = CCM0 | 0xf;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ---- disassembly ----
09df48  scxt 0xfe10,#0xf2f2
09df4c  atomic #0x1
09df4e  bfldh 0xff10,#0xf0,#0x70
09df52  bfldl 0xff52,#0x0,#0xf
09df56  movbz r0,RL3
09df58  mov r0,[r0+#0xb5ba]
09df5c  jmpi cc_UC,[r0]
*/
