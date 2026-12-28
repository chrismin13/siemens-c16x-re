// sys_init_e7e0 @ 095ffe  (16 bytes)

/* Allows the prime injection for all four injectors: 0xE7E0 = inverse of byte 0x9370C (0xF0) & 0xF
   = 0xF, one bit per injector. Called on a cold start of the ECU (097a2c) and at ignition on
   (0dfcb2). The crank interrupt 09f0d0 plans the prime injection only for injectors whose bit is
   set and clears all bits afterwards */

void sys_init_e7e0(void)

{
  DAT_00e7e0 = ~(byte)prog_crk_cfg & 0xf;
  return;
}


/* ---- disassembly ----
095ffe  movb RL1,0xb70c
096002  cplb RL1
096004  andb RL1,#0xf
096008  movb 0xe7e0,RL1
09600c  rets
*/
