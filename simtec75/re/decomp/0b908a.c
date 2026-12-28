// diag_devctl_stop_all @ 0b908a  (116 bytes)

/* ends all GMLAN $AE device controls (ign, inj, thr, cruise); if starter/bit-11 mask 0xD0F6/F8
   active sets v_starter_aux_cnt (0xCB3E) = c_devctl_starter_clr_cnt (0x702E5 = 100) */

void diag_devctl_stop_all(void)

{
  undefined4 uVar1;
  
  uVar1 = lib_bitset_u32(0,0,0xb);
  DAT_00d0f8 = (ushort)((uint)uVar1 >> 0x10);
  DAT_00d0f6 = (ushort)uVar1;
  if ((DAT_00d0f6 & DAT_00d34a) != 0 || (DAT_00d0f8 & DAT_00d34c) != 0) {
    v_starter_aux_cnt = c_devctl_starter_clr_cnt;
  }
  diag_devctl_ign_stop();
  diag_devctl_inj_stop();
  thr_devctl_clear_flags();
  v_eng_flags = v_eng_flags & 0xffbf;
  v_diag_ign_flags = v_diag_ign_flags & 0xffec;
  DAT_00d34a = 0;
  DAT_00d34c = 0;
  DAT_00d34e = 0;
  DAT_00d350 = 0;
  DAT_00d352 = 0;
  DAT_00d354 = 0;
  if ((DAT_00fd86 & 0x20) != 0) {
    DAT_00fd86 = DAT_00fd86 & 0xffdf;
    inj_hw_off();
    inj_hw_init();
  }
  v_cru_flags = v_cru_flags & 0xfbff;
  v_diag_ign_flags = v_diag_ign_flags & 0xfff3;
  DAT_00d356 = 0;
  DAT_00d358 = 0;
  DAT_00c900 = 0;
  return;
}


/* ---- disassembly ----
0b908a  mov r12,#0x0
0b908c  mov r13,#0x0
0b908e  mov r14,#0xb
0b9090  calls 0x0ae07a
0b9094  mov 0xd0f6,r4
0b9098  mov 0xd0f8,r5
0b909c  and r4,0xd34a
0b90a0  and r5,0xd34c
0b90a4  or r4,r5
0b90a6  jmpr cc_EQ,0x0b90b0
0b90a8  movb RL1,0x2e5
0b90ac  movb 0xcb3e,RL1
0b90b0  LAB_0b90b0: calls 0x0db492
0b90b4  calls 0x0db546
0b90b8  calls 0x0cfeec
0b90bc  bclr 0xfd4a.0x0
0b90be  bclr 0xfd4a.0x4
0b90c0  bclr 0xfdbe.0x6
0b90c2  bclr 0xfd4a.0x1
0b90c4  mov 0xd34a,0xff1c
0b90c8  mov 0xd34c,0xff1c
0b90cc  mov 0xd34e,0xff1c
0b90d0  mov 0xd350,0xff1c
0b90d4  mov 0xd352,0xff1c
0b90d8  mov 0xd354,0xff1c
0b90dc  jnb 0xfd86.0x5,0x0b90ea
0b90e0  bclr 0xfd86.0x5
0b90e2  calls 0x095f7e
0b90e6  calls 0x095eda
0b90ea  LAB_0b90ea: bclr 0xfd3c.0xa
0b90ec  bclr 0xfd4a.0x3
0b90ee  bclr 0xfd4a.0x2
0b90f0  mov 0xd356,0xff1c
0b90f4  mov 0xd358,0xff1c
0b90f8  movb 0xc900,0xff1c
0b90fc  rets
*/
