// air_baro_coldboot_once @ 0c66d4  (40 bytes)

/* checks cold-RAM sentinel pair 0xE0E0/E0E2 via sys_pair16_check; if uninitialized, writes 0xA0FA
   and returns USR0=1 (one-shot key-on baro seed) */

void air_baro_coldboot_once(void)

{
  sys_pair16_check(0xe0e0,0xe0e2);
  if ((PSW & 0x40) == 0) {
    PSW = PSW & 0xffbf;
    return;
  }
  sys_pair16_write(0xe0e0,0xe0e2,0xa0fa);
  PSW = PSW | 0x40;
  return;
}


/* ---- disassembly ----
0c66d4  mov r12,#0xe0e0
0c66d8  mov r13,#0xe0e2
0c66dc  calls 0x099a56
0c66e0  jnb 0xff10.0x6,0x0c66f8
0c66e4  mov r12,#0xe0e0
0c66e8  mov r13,#0xe0e2
0c66ec  mov r14,#0xa0fa
0c66f0  calls 0x099a4c
0c66f4  bset 0xff10.0x6
0c66f6  rets
0c66f8  LAB_0c66f8: bclr 0xff10.0x6
0c66fa  rets
*/
