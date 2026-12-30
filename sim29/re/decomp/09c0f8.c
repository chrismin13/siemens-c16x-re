// obd_cat_evap_inhibit_1s @ 09c0f8  (132 bytes)

/* 1 s (task 0x42 0d2aac): copies diag byte 0xCAC2->0xE00E (0xFD12.5) and aggregates sensor/system
   fault flags into catalyst-monitor inhibit 0xFD12.0 and EVAP-monitor inhibit 0xFD12.1 */

void obd_cat_evap_inhibit_1s(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar2 = v_obd_byp_clutch_flags;
  uVar4 = PSW;
  uVar3 = v_obd_byp_clutch_flags;
  v_obd_byp_clutch_flags = uVar3 & 0xffdf | ((uVar4 & 0x40) >> 6) << 5;
  uVar1 = DAT_00cac2;
  DAT_00e00e = uVar1;
  uVar3 = v_inj_cut_flags;
  if (((((uVar3 & 0x1000) == 0) && (uVar3 = v_ign_flags_b, (uVar3 & 0x100) == 0)) &&
      (uVar3 = v_misf_flags_b, (uVar3 & 0x10) == 0)) &&
     ((uVar3 = v_mon_flags_fd5c, (uVar3 & 0x1000) == 0 &&
      (uVar3 = v_obd_byp_clutch_flags, (uVar3 & 0x20) == 0)))) {
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf;
  }
  else {
    uVar3 = PSW;
    PSW = uVar3 | 0x40;
  }
  uVar2 = v_obd_byp_clutch_flags;
  uVar4 = PSW;
  uVar3 = v_obd_byp_clutch_flags;
  v_obd_byp_clutch_flags = uVar3 & 0xfffe | (uVar4 & 0x40) >> 6;
  uVar3 = v_sys_cfg_flags;
  if (((((uVar3 & 0x2000) == 0) && (uVar3 = v_mon_flags_fd52, (uVar3 & 0x10) == 0)) &&
      ((uVar3 = v_air_maf_fault_flags, (uVar3 & 0x100) == 0 &&
       ((((uVar3 = DAT_00fd78, (uVar3 & 2) == 0 && (uVar3 = DAT_00fd72, (uVar3 & 0x100) == 0)) &&
         (uVar3 = v_vid_o2_flags, (uVar3 & 0x100) == 0)) &&
        ((uVar3 = v_ign_coil_fault_flags, (uVar3 & 0x400) == 0 &&
         (uVar3 = v_mon_flags_fd5c, (uVar3 & 0x200) == 0)))))))) &&
     (uVar3 = v_mon_state_flags, (uVar3 & 0x100) == 0)) {
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf;
  }
  else {
    uVar3 = PSW;
    PSW = uVar3 | 0x40;
  }
  uVar2 = v_obd_byp_clutch_flags;
  uVar4 = PSW;
  uVar3 = v_obd_byp_clutch_flags;
  v_obd_byp_clutch_flags = uVar3 & 0xfffd | ((uVar4 & 0x40) >> 6) << 1;
  return;
}


/* ---- disassembly ----
09c0f8  mov r4,0xca8e
09c0fc  shr r4,#0x7
09c0fe  and r4,#0x1
09c100  cmp r4,#0x0
09c102  bmovn 0xff10.0x6,0xff10.0x3
09c106  bmov 0xfd12.0x5,0xff10.0x6
09c10a  movb RL4,0xcac2
09c10e  movb 0xe00e,RL4
09c112  jb 0xfd3e.0xc,0x09c130
09c116  jmpr cc_UC,0x09c118
09c118  LAB_09c118: jb 0xfd3a.0x8,0x09c130
09c11c  jmpr cc_UC,0x09c11e
09c11e  LAB_09c11e: jb 0xfd56.0x4,0x09c130
09c122  jmpr cc_UC,0x09c124
09c124  LAB_09c124: jb 0xfd5c.0xc,0x09c130
09c128  jmpr cc_UC,0x09c12a
09c12a  LAB_09c12a: jb 0xfd12.0x5,0x09c130
09c12e  jmpr cc_UC,0x09c134
09c130  LAB_09c130: bset 0xff10.0x6
09c132  jmpr cc_UC,0x09c136
09c134  LAB_09c134: bclr 0xff10.0x6
09c136  LAB_09c136: bmov 0xfd12.0x0,0xff10.0x6
09c13a  jb 0xfdf4.0xd,0x09c170
09c13e  jmpr cc_UC,0x09c140
09c140  LAB_09c140: jb 0xfd52.0x4,0x09c170
09c144  jmpr cc_UC,0x09c146
09c146  LAB_09c146: jb 0xfd50.0x8,0x09c170
09c14a  jmpr cc_UC,0x09c14c
09c14c  LAB_09c14c: jb 0xfd78.0x1,0x09c170
09c150  jmpr cc_UC,0x09c152
09c152  LAB_09c152: jb 0xfd72.0x8,0x09c170
09c156  jmpr cc_UC,0x09c158
09c158  LAB_09c158: jb 0xfd88.0x8,0x09c170
09c15c  jmpr cc_UC,0x09c15e
09c15e  LAB_09c15e: jb 0xfdf6.0xa,0x09c170
09c162  jmpr cc_UC,0x09c164
09c164  LAB_09c164: jb 0xfd5c.0x9,0x09c170
09c168  jmpr cc_UC,0x09c16a
09c16a  LAB_09c16a: jb 0xfd5a.0x8,0x09c170
09c16e  jmpr cc_UC,0x09c174
09c170  LAB_09c170: bset 0xff10.0x6
09c172  jmpr cc_UC,0x09c176
09c174  LAB_09c174: bclr 0xff10.0x6
09c176  LAB_09c176: bmov 0xfd12.0x1,0xff10.0x6
09c17a  rets
*/
