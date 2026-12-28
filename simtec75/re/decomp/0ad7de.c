// diag_svc_04 @ 0ad7de  (28 bytes)

/* $04 clear DTCs (len 1) -> 0cb6ce */

void diag_svc_04(void)

{
  if (v_diag_len != 1) {
    v_diag_nrc = 0x12;
    return;
  }
  obd_mode04_clear();
  v_diag_nrc = 0;
  return;
}


/* ---- disassembly ----
0ad7de  mov r12,0xf428
0ad7e2  cmp r12,#0x1
0ad7e4  jmpr cc_NE,0x0ad7f0
0ad7e6  calls 0x0cb6ce
0ad7ea  movb 0xf435,0xff1c
0ad7ee  rets
0ad7f0  LAB_0ad7f0: movb RL1,#0x12
0ad7f4  movb 0xf435,RL1
0ad7f8  rets
*/
