// inj_isr_cc3 @ 09e38c  (22 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Switch with 1 destination removed at 0x09e3a0 : 256 cases all go to same destination */
/* Makes the injections of injector index 2 (cylinder 4, pin P2.3, state RL4, table 0x935E2, cut bit
   CD26.2). Compared instruction by instruction with inj_isr_cc0 09df48: same 180 steps, only pin,
   flag, address and tooth numbers differ (start tooth base 47 instead of 107) */

void inj_isr_cc3(void)

{
  __atomic(1);
  PSW = PSW & 0xfff | 0x7000;
  CCM0 = CCM0 & 0xfff;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ---- disassembly ----
09e38c  scxt 0xfe10,#0xf2f2
09e390  atomic #0x1
09e392  bfldh 0xff10,#0xf0,#0x70
09e396  bfldh 0xff52,#0xf0,#0x0
09e39a  movbz r0,RL4
09e39c  mov r0,[r0+#0xb5e2]
09e3a0  jmpi cc_UC,[r0]
*/
