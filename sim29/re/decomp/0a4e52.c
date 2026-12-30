// can_app_boot_init @ 0a4e52  (22 bytes)

/* Boot init (0dd90c): sets 0xFD22.11, opens CAN1 API (code 0x0F via can_api_request 0e4200), calls
   can_app_vars_init 0a69de */

void can_app_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar1 | 0x800;
  DAT_00c934 = 0xf;
  can_api_request(0xc934);
  can_app_vars_init();
  return;
}


/* ---- disassembly ----
0a4e52  bset 0xfd22.0xb
0a4e54  movb RL4,#0xf
0a4e56  movb 0xc934,RL4
0a4e5a  mov r12,#0xc934
0a4e5e  calls 0x0e4200
0a4e62  calls 0x0a69de
0a4e66  rets
*/
