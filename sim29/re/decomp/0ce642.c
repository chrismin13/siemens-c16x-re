// lam_postcat_diag_boot_init @ 0ce642  (32 bytes)

/* Boot init (0dd90c): clears post-cat trim diag state 0xE2D3, 0xD1E6..EC, resets DTC 0x74 via
   0ae63c, clears 0xFD5C.15 */

void lam_postcat_diag_boot_init(void)

{
  ushort uVar1;
  
  DAT_00e2d3 = 0;
  DAT_00d1ec = 0;
  DAT_00d1ea = 0;
  DAT_00d1e8 = 0;
  DAT_00d1e6 = 0;
  obd_fault_status_clr(0x74);
  uVar1 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar1 & 0x7fff;
  return;
}


/* ---- disassembly ----
0ce642  movb 0xe2d3,0xff1c
0ce646  mov 0xd1ec,0xff1c
0ce64a  mov 0xd1ea,0xff1c
0ce64e  mov 0xd1e8,0xff1c
0ce652  mov 0xd1e6,0xff1c
0ce656  mov r12,#0x74
0ce65a  calls 0x0ae63c
0ce65e  bclr 0xfd5c.0xf
0ce660  rets
*/
