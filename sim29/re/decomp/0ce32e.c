// lam_trim_diag_stop_hook @ 0ce32e  (64 bytes)

/* Engine stop hook (0ddcb2): subtracts oil-temp boil-off 0x9369A(peak_oil_temp 0xC87F) from 0xC283,
   resets trim diag timers 0xD1DE..E4, clears DTC 0x72 via 0b15ae */

void lam_trim_diag_stop_hook(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  
  uVar5 = DAT_00c87f;
  uVar4 = lib_map1d_u8_x8(0x769a,uVar5);
  uVar5 = DAT_00c283;
  uVar5 = lib_sub_sat_u8(uVar5,uVar4);
  DAT_00c283 = uVar5;
  DAT_00d1de = 0;
  DAT_00d1e0 = 0;
  DAT_00d1e2 = DAT_0f1ef2;
  DAT_00d1e4 = DAT_0f1ef2;
  obd_fault_pass_reset(0x72);
  uVar1 = v_mon_flags_fd5c;
  uVar3 = PSW;
  uVar2 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar2 & 0xfdff | ((uVar3 & 0x40) >> 6) << 9;
  return;
}


/* ---- disassembly ----
0ce32e  mov r12,#0x769a
0ce332  movbz r13,0xc87f
0ce336  calls 0x0979ca
0ce33a  movbz r13,RL4
0ce33c  movbz r12,0xc283
0ce340  calls 0x099064
0ce344  movb 0xc283,RL4
0ce348  mov 0xd1de,0xff1c
0ce34c  mov 0xd1e0,0xff1c
0ce350  mov r4,0x1ef2
0ce354  mov 0xd1e2,r4
0ce358  mov r5,0x1ef2
0ce35c  mov 0xd1e4,r5
0ce360  mov r12,#0x72
0ce364  calls 0x0b15ae
0ce368  bmov 0xfd5c.0x9,0xff10.0x6
0ce36c  rets
*/
