// cru_sm_boot_init @ 0d1bf2  (4 bytes)

/* Boot init (0dd90c): sets cruise OFF state flag 0xFD6E.1 */

void cru_sm_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd6e;
  DAT_00fd6e = uVar1 | 2;
  return;
}


/* ---- disassembly ----
0d1bf2  bset 0xfd6e.0x1
0d1bf4  rets
*/
