// mon_max_tq_check @ 096d64  (234 bytes)

/* slot 1 (40 ms, flow 0xE3C5): copies v_tq_max 0xD398->0xD444; excess 0xD446 = 0xD398 -
   (0x93FB8(rpm)<<6) > 0 debounced 0xF3F0D/0xF3F1C (1/12) -> 0xFD84.11 sub-code 7 (S75 0a81a8) */

void mon_max_tq_check(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uVar3;
  byte bVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  
  cVar5 = v_mon_flow_slot1;
  v_mon_flow_slot1 = cVar5 + 'O';
  uVar1 = v_mon_tq_max;
  uVar2 = v_mon_tq_max_cpl;
  if (uVar1 != ~uVar2) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  uVar1 = v_mon_tq_max_excess;
  uVar2 = v_mon_tq_max_excess_cpl;
  if (uVar1 != ~uVar2) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  uVar1 = v_mon_cpl_bits_b;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar1 & 0x1000) >> 0xc ^ 1) << 6;
  uVar1 = PSW;
  if ((uVar1 & 1) != 0) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  bVar6 = v_mon_max_tq_cnt;
  bVar4 = v_mon_max_tq_cnt_cpl;
  if (bVar6 != (byte)~bVar4) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  uVar1 = v_mon_enable_flags;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = v_tq_max;
    uVar3 = v_mon_rpm;
    bVar6 = lib_map1d_u8_x8(0x7fb8,uVar3);
    uVar7 = lib_sub_s16_u16_sat_s16(uVar1,(ushort)bVar6 << 6);
    v_mon_tq_max_excess = uVar7;
    v_mon_tq_max_excess_cpl = ~uVar7;
    uVar2 = v_mon_tq_max_excess;
    if (uVar7 != uVar2) {
      uVar2 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar2 | 0x80;
      uVar2 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar2 & 0xbfff;
    }
    if ((short)uVar7 < 1) {
      mon_cnt_dec(0xe376,0xe377);
    }
    else {
      mon_cnt_inc(0xe376,0xe377,c_mon_max_tq_step,c_mon_max_tq_lim);
      uVar2 = PSW;
      if ((uVar2 & 0x40) != 0) {
        uVar2 = v_mon_tq_flags;
        v_mon_tq_flags = uVar2 | 0x800;
        uVar2 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar2 & 0xefff;
        uVar2 = v_mon_tq_flags;
        if ((uVar2 & 0x800) == 0) {
          uVar2 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar2 | 0x80;
          uVar2 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar2 & 0xbfff;
        }
      }
    }
    v_mon_tq_max = uVar1;
    v_mon_tq_max_cpl = ~uVar1;
    uVar2 = v_mon_tq_max;
    if (uVar1 != uVar2) {
      uVar1 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar1 | 0x80;
      uVar1 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar1 & 0xbfff;
    }
  }
  cVar5 = v_mon_flow_slot1;
  v_mon_flow_slot1 = cVar5 << 4;
  return;
}


/* ---- disassembly ----
096d64  mov [-r0],r9
096d66  mov [-r0],r8
096d68  mov [-r0],r6
096d6a  movb RL4,#0x4f
096d6e  addb 0xe3c5,RL4
096d72  mov r4,0xd444
096d76  mov r5,0xd448
096d7a  cpl r5
096d7c  cmp r4,r5
096d7e  jmpr cc_EQ,0x096d84
096d80  bset 0xfd9a.0x7
096d82  bclr 0xfdf0.0xe
096d84  LAB_096d84: mov r4,0xd446
096d88  mov r5,0xd44a
096d8c  cpl r5
096d8e  cmp r4,r5
096d90  jmpr cc_EQ,0x096d96
096d92  bset 0xfd9a.0x7
096d94  bclr 0xfdf0.0xe
096d96  LAB_096d96: bmovn 0xff10.0x6,0xfdf0.0xc
096d9a  bcmp 0xfd84.0xb,0xff10.0x6
096d9e  jnb 0xff10.0x0,0x096da6
096da2  bset 0xfd9a.0x7
096da4  bclr 0xfdf0.0xe
096da6  LAB_096da6: movb RL4,0xe376
096daa  movb RL5,0xe377
096dae  cplb RL5
096db0  cmpb RL4,RL5
096db2  jmpr cc_EQ,0x096db8
096db4  bset 0xfd9a.0x7
096db6  bclr 0xfdf0.0xe
096db8  LAB_096db8: jnb 0xfd58.0xf,0x096e3c
096dbc  mov r8,0xd398
096dc0  mov r12,#0x7fb8
096dc4  movbz r13,0xe2ce
096dc8  calls 0x0979ca
096dcc  movb RL6,RL4
096dce  mov r12,r8
096dd0  movbz r13,RL6
096dd2  shl r13,#0x6
096dd4  calls 0x09910c
096dd8  mov r9,r4
096dda  mov 0xd446,r9
096dde  mov r4,r9
096de0  cpl r4
096de2  mov 0xd44a,r4
096de6  cmp r9,0xd446
096dea  jmpr cc_EQ,0x096df0
096dec  bset 0xfd9a.0x7
096dee  bclr 0xfdf0.0xe
096df0  LAB_096df0: cmp r9,#0x0
096df2  jmpr cc_SLE,0x096e1a
096df4  mov r12,#0xe376
096df8  mov r13,#0xe377
096dfc  movbz r14,0x3f0d
096e00  movbz r15,0x3f1c
096e04  calls 0x094002
096e08  jnb 0xff10.0x6,0x096e26
096e0c  bset 0xfd84.0xb
096e0e  bclr 0xfdf0.0xc
096e10  jb 0xfd84.0xb,0x096e26
096e14  bset 0xfd9a.0x7
096e16  bclr 0xfdf0.0xe
096e18  jmpr cc_UC,0x096e26
096e1a  LAB_096e1a: mov r12,#0xe376
096e1e  mov r13,#0xe377
096e22  calls 0x094046
096e26  LAB_096e26: mov 0xd444,r8
096e2a  mov r4,r8
096e2c  cpl r4
096e2e  mov 0xd448,r4
096e32  cmp r8,0xd444
096e36  jmpr cc_EQ,0x096e3c
096e38  bset 0xfd9a.0x7
096e3a  bclr 0xfdf0.0xe
096e3c  LAB_096e3c: movbz r4,0xe3c5
096e40  shl r4,#0x4
096e42  movb 0xe3c5,RL4
096e46  mov r6,[r0+]
096e48  mov r8,[r0+]
096e4a  mov r9,[r0+]
096e4c  rets
*/
