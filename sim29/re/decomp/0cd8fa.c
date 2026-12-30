// mon_limp_rpm_cap_verify @ 0cd8fa  (14 bytes)

/* Called by nvm_warmram_verify_all (0cdb20): verifies complement pair 0xE7E0/0xE7E2 via
   sys_pair16_check (09aa9e) */

void mon_limp_rpm_cap_verify(void)

{
  sys_pair16_check(0xe7e0,0xe7e2);
  return;
}


/* ---- disassembly ----
0cd8fa  mov r12,#0xe7e0
0cd8fe  mov r13,#0xe7e2
0cd902  calls 0x09aa9e
0cd906  rets
*/
