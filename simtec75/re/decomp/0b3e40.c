// cru_fuelcut_gate @ 0b3e40  (140 bytes)

/* updates FD3E.1 (demand~0 hyst 0x705C0/0x705BE), FD3E.2 (err hyst 0x709DA/0x709D8), FD3E.3 (err
   window 0x709DE/0x709DC) when ctrl_state==2 (else FD3E.1=1, .2=.3=ctrl_state==1); FD3E.4 = active
   and 0xD192 > map 0x90CDE(rpm32) */

void cru_fuelcut_gate(void)

{
  ushort uVar1;
  
  if (v_cru_ctrl_state == '\x02') {
    if (((v_cru_flags2 & 2) == 0) && (v_cru_demand < c_cru_fc_dem_lo)) {
      v_cru_flags2 = v_cru_flags2 | 2;
    }
    else if (((v_cru_flags2 & 2) != 0) && (c_cru_fc_dem_hi < v_cru_demand)) {
      v_cru_flags2 = v_cru_flags2 & 0xfffd;
    }
    uVar1 = v_cru_flags2;
    if ((v_cru_flags2 & 2) == 0) goto LAB_0b3ea4;
    if (v_cru_err_shaped < c_cru_fc_err_lo) {
      v_cru_flags2 = v_cru_flags2 & 0xfffb;
    }
    else if (c_cru_fc_err_hi < v_cru_err_shaped) {
      v_cru_flags2 = v_cru_flags2 | 4;
    }
    if (v_cru_err_shaped < c_cru_fc_err_win_lo) goto LAB_0b3eac;
    if (v_cru_err_shaped <= c_cru_fc_err_win_hi) goto LAB_0b3eae;
  }
  else {
    uVar1 = v_cru_flags2 | 2;
    if (v_cru_ctrl_state != '\x01') {
      v_cru_flags2 = v_cru_flags2 & 0xfffb | 2;
LAB_0b3eac:
      v_cru_flags2 = v_cru_flags2 & 0xfff7;
      goto LAB_0b3eae;
    }
LAB_0b3ea4:
    v_cru_flags2 = uVar1;
    v_cru_flags2 = v_cru_flags2 | 4;
  }
  v_cru_flags2 = v_cru_flags2 | 8;
LAB_0b3eae:
  if (((v_cru_flags & 0x4000) != 0) &&
     (uVar1 = lib_map1d_u16_x8(0x8cde,v_rpm32), uVar1 < v_cru_demand_f)) {
    v_cru_flags2 = v_cru_flags2 | 0x10;
    return;
  }
  v_cru_flags2 = v_cru_flags2 & 0xffef;
  return;
}


/* ---- disassembly ----
0b3e40  movb RL1,0xc7c7
0b3e44  cmpb RL1,#0x2
0b3e46  jmpr cc_NE,0x0b3e9a
0b3e48  jb 0xfd3e.0x1,0x0b3e5a
0b3e4c  mov r12,0xd18e
0b3e50  cmp r12,0x5c0
0b3e54  jmpr cc_NC,0x0b3e5a
0b3e56  bset 0xfd3e.0x1
0b3e58  jmpr cc_UC,0x0b3e6a
0b3e5a  LAB_0b3e5a: jnb 0xfd3e.0x1,0x0b3e6a
0b3e5e  mov r12,0xd18e
0b3e62  cmp r12,0x5be
0b3e66  jmpr cc_ULE,0x0b3e6a
0b3e68  bclr 0xfd3e.0x1
0b3e6a  LAB_0b3e6a: jnb 0xfd3e.0x1,0x0b3ea4
0b3e6e  mov r12,0xd190
0b3e72  cmp r12,0x9da
0b3e76  jmpr cc_SGE,0x0b3e7c
0b3e78  bclr 0xfd3e.0x2
0b3e7a  jmpr cc_UC,0x0b3e88
0b3e7c  LAB_0b3e7c: mov r12,0xd190
0b3e80  cmp r12,0x9d8
0b3e84  jmpr cc_SLE,0x0b3e88
0b3e86  bset 0xfd3e.0x2
0b3e88  LAB_0b3e88: mov r12,0xd190
0b3e8c  cmp r12,0x9de
0b3e90  jmpr cc_SLT,0x0b3eac
0b3e92  cmp r12,0x9dc
0b3e96  jmpr cc_SLE,0x0b3eae
0b3e98  jmpr cc_UC,0x0b3ea6
0b3e9a  LAB_0b3e9a: bset 0xfd3e.0x1
0b3e9c  movb RL1,0xc7c7
0b3ea0  cmpb RL1,#0x1
0b3ea2  jmpr cc_NE,0x0b3eaa
0b3ea4  LAB_0b3ea4: bset 0xfd3e.0x2
0b3ea6  LAB_0b3ea6: bset 0xfd3e.0x3
0b3ea8  jmpr cc_UC,0x0b3eae
0b3eaa  LAB_0b3eaa: bclr 0xfd3e.0x2
0b3eac  LAB_0b3eac: bclr 0xfd3e.0x3
0b3eae  LAB_0b3eae: jnb 0xfd3c.0xe,0x0b3ec8
0b3eb2  mov r12,#0x8cde
0b3eb6  movbz r13,0xcada
0b3eba  calls 0x0a35ae
0b3ebe  cmp r4,0xd192
0b3ec2  jmpr cc_NC,0x0b3ec8
0b3ec4  bset 0xfd3e.0x4
0b3ec6  rets
0b3ec8  LAB_0b3ec8: bclr 0xfd3e.0x4
0b3eca  rets
*/
