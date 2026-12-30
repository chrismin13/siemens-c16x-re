// mon_limp_rpm_cap_init @ 0cd7d4  (18 bytes)

/* NVM freeze clear hook (0ddee4): initializes complement-checked rev cap 0xE7E0/0xE7E2 = 0x1FE0
   (8160 rpm) via sys_pair16_write (09aa76) */

void mon_limp_rpm_cap_init(void)

{
  sys_pair16_write(0xe7e0,0xe7e2,0x1fe0);
  return;
}


/* ---- disassembly ----
0cd7d4  mov r12,#0xe7e0
0cd7d8  mov r13,#0xe7e2
0cd7dc  mov r14,#0x1fe0
0cd7e0  calls 0x09aa76
0cd7e4  rets
*/
