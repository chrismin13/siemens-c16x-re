// sys_boot_check_aa_b @ 0affb8  (20 bytes)

/* CCP: checks the key for data-logging access. The key itself is ignored; returns 1 only if 0xF449
   = 0xAA (0a8ca8 at 0a93d0) */

bool sys_boot_check_aa_b(void)

{
  return DAT_00f449 == -0x56;
}


/* ---- disassembly ----
0affb8  movb RL1,0xf449
0affbc  cmpb RL1,#0xaa
0affc0  jmpr cc_NE,0x0affc6
0affc2  mov r12,#0x1
0affc4  jmpr cc_UC,0x0affc8
0affc6  LAB_0affc6: mov r12,#0x0
0affc8  LAB_0affc8: mov r4,r12
0affca  rets
*/
