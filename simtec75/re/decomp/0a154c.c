// ign_isr_cc31_kick @ 0a154c  (26 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Switch with 1 destination removed at 0x0a1564 : 256 cases all go to same destination */
/* Gives the coil that fires next a push at one fixed tooth per 180 degrees, 20 teeth after its
   planning window opens: jumps through table 0x936B2 by 0xCD34 and, if that coil has already left
   its waiting state 0 (0xCD2A to 0xCD2D), runs its interrupt again at once, so a charge start that
   was still being counted in teeth is now set by exact time. In paired-spark mode (FD8A.8) the coil
   two places on is pushed too, 0 with 2 and 1 with 3. Runs as interrupt CC31, triggered by
   crk_ang_ign_trigger 09da32 */

void ign_isr_cc31_kick(void)

{
  __atomic(1);
  PSW = PSW & 0xfff | 0x9000;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ---- disassembly ----
0a154c  scxt 0xfe10,#0xf304
0a1550  atomic #0x1
0a1552  bfldh 0xff10,#0xf0,#0x90
0a1556  nop
0a1558  movbz r0,0xcd34
0a155c  movb RL5,#0x0
0a155e  shl r0,#0x1
0a1560  mov r0,[r0+#0xb6b2]
0a1564  jmpi cc_UC,[r0]
*/
