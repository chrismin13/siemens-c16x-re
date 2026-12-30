// lam_base_fac_boot_init @ 0c4ce0  (18 bytes)

/* Boot init (0dd90c): sets unity factors 0xD01C = 0xD01E = 0x8000 */

void lam_base_fac_boot_init(void)

{
  DAT_00d01c = 0x8000;
  DAT_00d01e = 0x8000;
  return;
}


/* ---- disassembly ----
0c4ce0  mov r4,#0x8000
0c4ce4  mov 0xd01c,r4
0c4ce8  mov r5,#0x8000
0c4cec  mov 0xd01e,r5
0c4cf0  rets
*/
