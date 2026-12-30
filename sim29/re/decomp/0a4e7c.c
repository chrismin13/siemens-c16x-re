// can_app_kl15_on @ 0a4e7c  (62 bytes)

/* KL15-on init (0ddb62): clears 0xC946 bits 0/2, ensures CAN1 open, latches 0xC966.7 -> 0xFD22.12,
   syncs 0xC95A=0xC956, clears 0xC970 */

void can_app_kl15_on(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xfffb;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xfffe;
  uVar1 = v_mon_flags_fd22;
  if ((uVar1 & 0x800) == 0) {
    DAT_00c934 = 0xf;
    can_api_request(0xc934);
  }
  uVar1 = v_can_tx_flags;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = v_mon_flags_fd22;
    v_mon_flags_fd22 = uVar1 & 0xefff;
  }
  else {
    uVar1 = v_mon_flags_fd22;
    v_mon_flags_fd22 = uVar1 | 0x1000;
  }
  uVar2 = DAT_00c956;
  DAT_00c95a = uVar2;
  DAT_00c970 = 0;
  return;
}


/* ---- disassembly ----
0a4e7c  mov r4,#0xfffb
0a4e80  and 0xc946,r4
0a4e84  mov r4,#0xfffe
0a4e88  and 0xc946,r4
0a4e8c  jb 0xfd22.0xb,0x0a4e9e
0a4e90  movb RL4,#0xf
0a4e92  movb 0xc934,RL4
0a4e96  mov r12,#0xc934
0a4e9a  calls 0x0e4200
0a4e9e  LAB_0a4e9e: mov r4,0xc966
0a4ea2  jnb r4.0x7,0x0a4eaa
0a4ea6  bset 0xfd22.0xc
0a4ea8  jmpr cc_UC,0x0a4eac
0a4eaa  LAB_0a4eaa: bclr 0xfd22.0xc
0a4eac  LAB_0a4eac: mov r4,0xc956
0a4eb0  mov 0xc95a,r4
0a4eb4  mov 0xc970,0xff1c
0a4eb8  rets
*/
