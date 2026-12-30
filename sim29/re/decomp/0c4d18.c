// lam_target_boot_init @ 0c4d18  (20 bytes)

/* Boot init (0dd90c): sets target lambda 0xD022 = 0xD024 = 0x400 (lambda 1.000) & stoich bit
   0xD02A.0 = 1 */

void lam_target_boot_init(void)

{
  ushort uVar1;
  
  DAT_00d024 = 0x400;
  v_lam_target = 0x400;
  uVar1 = DAT_00d02a;
  DAT_00d02a = uVar1 | 1;
  return;
}


/* ---- disassembly ----
0c4d18  mov r4,#0x400
0c4d1c  mov 0xd024,r4
0c4d20  mov 0xd022,r4
0c4d24  mov r5,#0x1
0c4d26  or 0xd02a,r5
0c4d2a  rets
*/
