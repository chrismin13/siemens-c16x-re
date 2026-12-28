// ign_isr_cc27_spark @ 0a15c2  (30 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Switch with 1 destination removed at 0x0a15de : 256 cases all go to same destination */
/* GAP function: ISR CC27 (T1 compare): pops the sorted spark-time queue (index 0xCD32, times
   0xF6FC, ids 0xF704 -> table 0x936C2), ends that coil's dwell (P2.x low = spark), state 10,
   re-arms CC27 for the next spark (names swapped 2026-12-19, see notes/19_inj_ign_outputs.md) */

void ign_isr_cc27_spark(void)

{
  __atomic(1);
  PSW = PSW & 0xfff | 0x9000;
  CCM6 = CCM6 & 0xfff;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ---- disassembly ----
0a15c2  scxt 0xfe10,#0xf304
0a15c6  atomic #0x1
0a15c8  bfldh 0xff10,#0xf0,#0x90
0a15cc  nop
0a15ce  bfldh 0xff26,#0xf0,#0x0
0a15d2  movbz r0,0xcd32
0a15d6  mov r0,[r0+#0xf704]
0a15da  mov r0,[r0+#0xb6c2]
0a15de  jmpi cc_UC,[r0]
*/
