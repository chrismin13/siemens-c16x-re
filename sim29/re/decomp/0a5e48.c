// can_tx_424_diag_stat @ 0a5e48  (38 bytes)

/* CAN1 TX 0x424 (100 ms, 8B, table 0x912D0[6]): packs single PCM diagnostic/status byte 0xC3D6 into
   byte 2 (0xC93A), zeroing bytes 0-1 and 3-7 */

void can_tx_424_diag_stat(void)

{
  undefined1 uVar1;
  
  DAT_00c938 = 0;
  DAT_00c939 = 0;
  uVar1 = v_obd_calc_load;
  DAT_00c93a = uVar1;
  DAT_00c93b = 0;
  DAT_00c93c = 0;
  DAT_00c93d = 0;
  DAT_00c93e = 0;
  DAT_00c93f = 0;
  return;
}


/* ---- disassembly ----
0a5e48  movb 0xc938,0xff1c
0a5e4c  movb 0xc939,0xff1c
0a5e50  movb RL4,0xc3d6
0a5e54  movb 0xc93a,RL4
0a5e58  movb 0xc93b,0xff1c
0a5e5c  movb 0xc93c,0xff1c
0a5e60  movb 0xc93d,0xff1c
0a5e64  movb 0xc93e,0xff1c
0a5e68  movb 0xc93f,0xff1c
0a5e6c  rets
*/
