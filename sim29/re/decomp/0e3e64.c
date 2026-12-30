// can2_nm_go_offline @ 0e3e64  (44 bytes)

/* CAN2 NM go-offline handler: sends 0x1E (stop) to can2_il_request, broadcasts 'n' (off),
   increments offline counter 0xE408 via 0e3e90 if 0xFDAA.1 set, state 0xE6D4=0 (S75 09c2fa) */

void can2_nm_go_offline(void)

{
  ushort uVar1;
  
  DAT_00e6cc = 0x1e;
  can2_il_request(0xe6cc);
  can2_mode_broadcast(0x6e);
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 2) != 0) {
    can2_sat_inc_u8(0xe408);
    uVar1 = DAT_00fdaa;
    DAT_00fdaa = uVar1 & 0xfffd;
  }
  v_can2_nm_state = 0;
  return;
}


/* ---- disassembly ----
0e3e64  movb RL4,#0x1e
0e3e68  movb 0xe6cc,RL4
0e3e6c  mov r12,#0xe6cc
0e3e70  calls 0x0e3216
0e3e74  mov r12,#0x6e
0e3e78  calls 0x0e3df0
0e3e7c  jnb 0xfdaa.0x1,0x0e3e8a
0e3e80  mov r12,#0xe408
0e3e84  calls 0x0e3e90
0e3e88  bclr 0xfdaa.0x1
0e3e8a  LAB_0e3e8a: mov 0xe6d4,0xff1c
0e3e8e  rets
*/
