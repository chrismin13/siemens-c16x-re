// can_app_powerdown @ 0a4e68  (20 bytes)

/* Powerdown hook (0d1460): clears 0xFD22.11 and closes CAN1 API (code 0x10 via can_api_request
   0e4200) */

void can_app_powerdown(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar1 & 0xf7ff;
  DAT_00c934 = 0x10;
  can_api_request(0xc934);
  return;
}


/* ---- disassembly ----
0a4e68  bclr 0xfd22.0xb
0a4e6a  movb RL4,#0x10
0a4e6e  movb 0xc934,RL4
0a4e72  mov r12,#0xc934
0a4e76  calls 0x0e4200
0a4e7a  rets
*/
