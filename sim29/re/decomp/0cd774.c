// drv_tcu_fault_flag_upd @ 0cd774  (56 bytes)

/* Called by drv_vss_gear_calc (0dbfc6): updates TCU CAN fault summary 0xFD5A.15 and 0xFD5C.1 when
   0xFDAA.12 set */

void drv_tcu_fault_flag_upd(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = v_sys_cfg_flags;
    if ((((uVar1 & 0x200) == 0) && (uVar1 = v_sys_cfg_flags, (uVar1 & 0x100) == 0)) &&
       (uVar1 = v_misf_ubatt_flags, (uVar1 & 0x2000) == 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar2 = v_mon_state_flags;
    uVar3 = PSW;
    uVar1 = v_mon_state_flags;
    v_mon_state_flags = uVar1 & 0x7fff | ((uVar3 & 0x40) >> 6) << 0xf;
    uVar1 = v_mon_state_flags;
    if (((uVar1 & 0x8000) == 0) || (uVar1 = v_misf_ubatt_flags, (uVar1 & 0x2000) != 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar2 = v_mon_flags_fd5c;
    uVar3 = PSW;
    uVar1 = v_mon_flags_fd5c;
    v_mon_flags_fd5c = uVar1 & 0xfffd | ((uVar3 & 0x40) >> 6) << 1;
  }
  return;
}


/* ---- disassembly ----
0cd774  jnb 0xfdaa.0xc,0x0cd7aa
0cd778  jb 0xfdf4.0x9,0x0cd78a
0cd77c  jmpr cc_UC,0x0cd77e
0cd77e  LAB_0cd77e: jb 0xfdf4.0x8,0x0cd78a
0cd782  jmpr cc_UC,0x0cd784
0cd784  LAB_0cd784: jb 0xfd10.0xd,0x0cd78a
0cd788  jmpr cc_UC,0x0cd78e
0cd78a  LAB_0cd78a: bset 0xff10.0x6
0cd78c  jmpr cc_UC,0x0cd790
0cd78e  LAB_0cd78e: bclr 0xff10.0x6
0cd790  LAB_0cd790: bmov 0xfd5a.0xf,0xff10.0x6
0cd794  jnb 0xfd5a.0xf,0x0cd7a4
0cd798  jmpr cc_UC,0x0cd79a
0cd79a  LAB_0cd79a: jnb 0xfd10.0xd,0x0cd7a0
0cd79e  jmpr cc_UC,0x0cd7a4
0cd7a0  LAB_0cd7a0: bset 0xff10.0x6
0cd7a2  jmpr cc_UC,0x0cd7a6
0cd7a4  LAB_0cd7a4: bclr 0xff10.0x6
0cd7a6  LAB_0cd7a6: bmov 0xfd5c.0x1,0xff10.0x6
0cd7aa  LAB_0cd7aa: rets
*/
