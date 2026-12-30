// lam_target_stall_init @ 0c4d2c  (20 bytes)

/* Stall init (0ddcb2): resets target lambda 0xD022 = 0xD024 = 0x400 (lambda 1.000) & 0xD02A.0 = 1
    */

void lam_target_stall_init(void)

{
  ushort uVar1;
  
  DAT_00d024 = 0x400;
  v_lam_target = 0x400;
  uVar1 = DAT_00d02a;
  DAT_00d02a = uVar1 | 1;
  return;
}


/* ---- disassembly ----
0c4d2c  mov r4,#0x400
0c4d30  mov 0xd024,r4
0c4d34  mov 0xd022,r4
0c4d38  mov r5,#0x1
0c4d3a  or 0xd02a,r5
0c4d3e  rets
*/
