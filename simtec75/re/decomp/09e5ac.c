// inj_isr_cc1 @ 09e5ac  (22 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Switch with 1 destination removed at 0x09e5c0 : 256 cases all go to same destination */
/* Makes the injections of injector index 3 (cylinder 2, pin P2.1, state RH4, table 0x935F6, cut bit
   CD26.3). Compared instruction by instruction with inj_isr_cc0 09df48: same 180 steps, only pin,
   flag, address and tooth numbers differ (start tooth base 77 instead of 107) */

void inj_isr_cc1(void)

{
  __atomic(1);
  PSW = PSW & 0xfff | 0x7000;
  CCM0 = CCM0 | 0xf0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ---- disassembly ----
09e5ac  scxt 0xfe10,#0xf2f2
09e5b0  atomic #0x1
09e5b2  bfldh 0xff10,#0xf0,#0x70
09e5b6  bfldl 0xff52,#0x0,#0xf0
09e5ba  movbz r0,RH4
09e5bc  mov r0,[r0+#0xb5f6]
09e5c0  jmpi cc_UC,[r0]
*/
