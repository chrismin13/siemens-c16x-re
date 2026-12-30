// cat_diag_clear_cb @ 0ce2c2  (76 bytes)

/* Called by 0b1332 (OBD clear): resets catalyst monitor state 0xCF76..8E and sends clear status
   0x80 for DTC 0x71 via 0ae4fc */

void cat_diag_clear_cb(void)

{
  ushort uVar1;
  
  DAT_00cf7c = 0;
  DAT_00cf7e = 0;
  DAT_00cf80 = 0;
  DAT_00cf82 = 0;
  DAT_00cf84 = 0;
  DAT_00cf86 = 0;
  DAT_00cf88 = 0;
  DAT_00cf8a = 0;
  DAT_00cf79 = 0;
  DAT_00cf7a = 0;
  DAT_00cf8e = 0;
  uVar1 = DAT_00cf76;
  DAT_00cf76 = uVar1 & 0xfff0;
  uVar1 = DAT_00cf76;
  DAT_00cf76 = uVar1 & 0xffef;
  obd_fault_report_imm(0x71,0x80,1);
  return;
}


/* ---- disassembly ----
0ce2c2  mov 0xcf7c,0xff1c
0ce2c6  mov 0xcf7e,0xff1c
0ce2ca  mov 0xcf80,0xff1c
0ce2ce  mov 0xcf82,0xff1c
0ce2d2  mov 0xcf84,0xff1c
0ce2d6  mov 0xcf86,0xff1c
0ce2da  mov 0xcf88,0xff1c
0ce2de  mov 0xcf8a,0xff1c
0ce2e2  movb 0xcf79,0xff1c
0ce2e6  mov 0xcf7a,0xff1c
0ce2ea  mov 0xcf8e,0xff1c
0ce2ee  mov r4,#0xfff0
0ce2f2  and 0xcf76,r4
0ce2f6  mov r4,#0xffef
0ce2fa  and 0xcf76,r4
0ce2fe  mov r12,#0x71
0ce302  mov r13,#0x80
0ce306  mov r14,#0x1
0ce308  calls 0x0ae4fc
0ce30c  rets
*/
