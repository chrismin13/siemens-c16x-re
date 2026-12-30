// can2_nm_bus_off @ 0e3e38  (44 bytes)

/* CAN2 NM bus-off handler: sends 0x1F (reinit) to can2_il_request, broadcasts 'p' (passive), resets
   rx timeouts, sets 0xFDAA.1 and state 0xE6D4=0x30 (S75 09c2ce) */

void can2_nm_bus_off(void)

{
  ushort uVar1;
  
  DAT_00e6cc = 0x1f;
  can2_il_request(0xe6cc);
  can2_mode_broadcast(0x70);
  can2_rx_timeout_init();
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 2) == 0) {
    uVar1 = DAT_00fdaa;
    DAT_00fdaa = uVar1 | 2;
  }
  v_can2_nm_state = 0x30;
  return;
}


/* ---- disassembly ----
0e3e38  movb RL4,#0x1f
0e3e3c  movb 0xe6cc,RL4
0e3e40  mov r12,#0xe6cc
0e3e44  calls 0x0e3216
0e3e48  mov r12,#0x70
0e3e4c  calls 0x0e3df0
0e3e50  calls 0x0e3e20
0e3e54  jb 0xfdaa.0x1,0x0e3e5a
0e3e58  bset 0xfdaa.0x1
0e3e5a  LAB_0e3e5a: mov r4,#0x30
0e3e5e  mov 0xe6d4,r4
0e3e62  rets
*/
