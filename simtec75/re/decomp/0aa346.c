// cam_hold_adapt_ptr @ 0aa346  (34 bytes)

/* At start-up, sets the table pointer +0xA6 of one cam to its learned holding-drive table: 0xCF96
   (intake) or 0xCFB6 (exhaust). Called by cam_sys_init 0c0a00 */

void cam_hold_adapt_ptr(void)

{
  if (v_cam_struct_ptr == -0x2bf4) {
    uRam0714b2 = 0xcf96;
  }
  if (v_cam_struct_ptr == -0x2ac0) {
    uRam0715e6 = 0xcfb6;
  }
  return;
}


/* ---- disassembly ----
0aa346  mov r12,0xd676
0aa34a  cmp r12,#0xd40c
0aa34e  jmpr cc_NE,0x0aa358
0aa350  mov r13,#0xcf96
0aa354  mov [r12+#0xa6],r13
0aa358  LAB_0aa358: cmp r12,#0xd540
0aa35c  jmpr cc_NE,0x0aa366
0aa35e  mov r13,#0xcfb6
0aa362  mov [r12+#0xa6],r13
0aa366  LAB_0aa366: rets
*/
