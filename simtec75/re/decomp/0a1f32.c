// io_isr_cc8 @ 0a1f32  (16 bytes)

/* Makes the drive signal of both lambda sensor heaters: a 100 ms cycle in three steps (table
   0x936FA) that switches the front heater (on-time 0xF72A) and the rear heater (on-time 0xF72C)
   through latch bits 10 and 8, staggered so they overlap as little as possible */

void io_isr_cc8(void)

{
  ushort unaff_0000b6f8;
  
  CCM2 = CCM2 | 7;
                    /* WARNING: Could not recover jumptable at 0x0a1f40. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)unaff_0000b6f8 | 0xa0000))();
  return;
}


/* ---- disassembly ----
0a1f32  scxt 0xfe10,#0xf33e
0a1f36  nop
0a1f38  bfldl 0xff56,#0x0,#0x7
0a1f3c  mov r1,[r0+#0xb6fa]
0a1f40  caseD_f2: jmpi cc_UC,[r1]
*/
