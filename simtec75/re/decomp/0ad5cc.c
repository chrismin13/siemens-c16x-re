// diag_rx_indication @ 0ad5cc  (66 bytes)

/* ISO-TP rx complete: 0xF428 = length (<=255), SID 0xF436 = first byte, 0xF422 = &data[1], tx ptr
   0xF424 */

void diag_rx_indication(void)

{
  DAT_00fd02 = DAT_00fd02 & 0xefff | ((DAT_00fd00 & 2) >> 1) << 0xc;
  DAT_00fd00 = DAT_00fd00 & 0xfffd;
  if (DAT_00f410 < 0x100) {
    v_diag_len = DAT_00f410;
  }
  else {
    v_diag_len = 0xff;
    DAT_00fd02 = DAT_00fd02 | 0x1000;
  }
  DAT_00fd02 = DAT_00fd02 | 3;
  v_diag_sid = *(undefined1 *)((uint3)(DAT_00f40a - v_diag_len & 0x3fff) + 0x70000);
  v_diag_req_ptr = (DAT_00f40a - v_diag_len) + 1;
  DAT_00f424 = v_isotp_buf_ptr + 1;
  return;
}


/* ---- disassembly ----
0ad5cc  bmov 0xfd02.0xc,0xfd00.0x1
0ad5d0  bclr 0xfd00.0x1
0ad5d2  mov r12,0xf410
0ad5d6  cmp r12,#0xff
0ad5da  jmpr cc_UGT,0x0ad5e2
0ad5dc  mov 0xf428,r12
0ad5e0  jmpr cc_UC,0x0ad5ec
0ad5e2  LAB_0ad5e2: mov r12,#0xff
0ad5e6  mov 0xf428,r12
0ad5ea  bset 0xfd02.0xc
0ad5ec  LAB_0ad5ec: bset 0xfd02.0x0
0ad5ee  bset 0xfd02.0x1
0ad5f0  mov r12,0xf40a
0ad5f4  sub r12,0xf428
0ad5f8  movb 0xf436,[r12]
0ad5fc  add r12,#0x1
0ad5fe  mov 0xf422,r12
0ad602  mov r13,0xf40c
0ad606  add r13,#0x1
0ad608  mov 0xf424,r13
0ad60c  rets
*/
