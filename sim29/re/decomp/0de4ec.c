// sys_vec00_reset_stub @ 0de4ec  (2 bytes)

/* 2-byte RETI target of vector-mirror slot 0x00 (0x99174); bootloader owns hardware reset and
   enters application via 0x90200 -> sys_main (0e9882) */

void sys_vec00_reset_stub(void)

{
  return;
}


/* ---- disassembly ----
0de4ec  reti
*/
