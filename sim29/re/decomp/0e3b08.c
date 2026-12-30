// can2_nm_init @ 0e3b08  (32 bytes)

/* CAN2 network manager init: clears states 0xE6D0/0xE6D2/0xE6D4, 0xFDAA.0, error counters
   0xE401..0xE403, calls can2_buf_reset_entry 0e3ec8 (S75 09bf70) */

void can2_nm_init(void)

{
  ushort uVar1;
  
  DAT_00e6d0 = 0;
  DAT_00e6d2 = 0;
  v_can2_nm_state = 0;
  uVar1 = DAT_00fdaa;
  DAT_00fdaa = uVar1 & 0xfffe;
  DAT_00e403 = 0;
  DAT_00e402 = 0;
  DAT_00e401 = 0;
  can2_buf_reset_entry();
  return;
}


/* ---- disassembly ----
0e3b08  mov 0xe6d0,0xff1c
0e3b0c  mov 0xe6d2,0xff1c
0e3b10  mov 0xe6d4,0xff1c
0e3b14  bclr 0xfdaa.0x0
0e3b16  movb 0xe403,0xff1c
0e3b1a  movb 0xe402,0xff1c
0e3b1e  movb 0xe401,0xff1c
0e3b22  calls 0x0e3ec8
0e3b26  rets
*/
