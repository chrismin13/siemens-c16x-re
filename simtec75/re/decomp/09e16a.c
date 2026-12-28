// inj_isr_cc2 @ 09e16a  (22 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Switch with 1 destination removed at 0x09e17e : 256 cases all go to same destination */
/* Makes the injections of injector index 1 (cylinder 3, pin P2.2, state RH3, table 0x935CE, cut bit
   CD26.1). Compared instruction by instruction with inj_isr_cc0 09df48: same 180 steps, only pin,
   flag, address and tooth numbers differ (start tooth base 17 instead of 107) */

void inj_isr_cc2(void)

{
  __atomic(1);
  PSW = PSW & 0xfff | 0x7000;
  CCM0 = CCM0 & 0xf0ff;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ---- disassembly ----
09e16a  scxt 0xfe10,#0xf2f2
09e16e  atomic #0x1
09e170  bfldh 0xff10,#0xf0,#0x70
09e174  bfldh 0xff52,#0xf,#0x0
09e178  movbz r0,RH3
09e17a  mov r0,[r0+#0xb5ce]
09e17e  jmpi cc_UC,[r0]
*/
