// crk_ang_gap_search @ 09ce14  (1460 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CORRECTS the older row. Waits for the gap in the crank teeth (2.2 to 5.5 times the expected tooth
   time, at most 100 ms) and synchronises at the FIRST gap it sees: the intake cam level at the last
   two teeth, compared with 0xF78A, says which half of the cycle it is. Same = tooth 1 with 0xCD43 =
   3 (table 0x93558), opposite = tooth 61 with 0xCD43 = 1 (table 0x93584), mixed = stop. Then it
   arms coils and injectors, sets 0xFD8C.5 (09cf06) and raises events 14, 10 and 9. A longer check
   over several gaps (0xFD90.1/.2, 0xCD44) is in the code but can never start: 0xCD44 only counts
   when 0xFD90.1 is set, and that is only set when 0xCD44 is not 0 */

void crk_ang_gap_search(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  byte bVar6;
  ushort uVar7;
  ushort uVar8;
  byte bVar9;
  char cVar10;
  ushort in_r1;
  ushort in_r3;
  short unaff_r6;
  short unaff_r9;
  ushort uVar11;
  
  uVar8 = T0;
  uVar7 = v_sched_evt_enable;
  uVar1 = CC15 - unaff_r9;
  if (uVar1 < 0x16) {
    v_crk_flags = v_crk_flags & 0xfdff;
    v_crk_tooth_no = 0;
    CC24 = 0x1002;
    T0 = (ushort)&PTR_DAT_071001;
    S0EIC = S0EIC & 0xff7f;
    v_crk_flags2 = v_crk_flags2 | 0x1000;
    _v_crk_sync_err = 0x8080;
    T78CON = T78CON & 0xffbf | 0x40;
    bVar9 = v_crk_tooth_no;
    goto LAB_09d3be;
  }
  uVar2 = unaff_r6 << 1;
  uVar3 = (P2 & 0x2000) >> 0xd;
  bVar6 = (byte)((P2 & 0x2000) >> 8);
  if (((v_crk_flags3 & 2) == 0) && ((bool)(bVar6 >> 5 ^ (byte)((uVar2 & 2) >> 1)))) {
    v_crk_flags = v_crk_flags | 0x200;
    if (uVar3 == 0) {
      v_crk_tooth_no = DAT_00cd40;
    }
    else {
      v_crk_tooth_no = DAT_00cd41;
    }
  }
  if (0x77 < v_crk_tooth_no) {
    v_crk_tooth_no = 0;
  }
  bVar9 = v_crk_tooth_no + 1;
  uVar4 = ((uint)in_r1 * (uint)in_r1) / (uint)in_r3;
  if (in_r3 == 0 || 0xffff < uVar4) {
LAB_09ce86:
    uVar11 = 0xffff;
    in_r1 = in_r3;
  }
  else {
    DAT_00fe0f = (undefined1)uVar1;
    uVar5 = ((uint)(uVar1 >> 8) << 0x10) / (uVar4 & 0xffff);
    uVar11 = (ushort)uVar5;
    in_r3 = in_r1;
    if ((short)uVar4 == 0 || 0xffff < uVar5) goto LAB_09ce86;
  }
  T0 = uVar8;
  if ((0x580 < uVar11) || (uVar11 < 0x233)) {
    if (uVar1 < 0x186b) {
      if ((uVar11 < 0x201) && (0x7f < uVar11)) {
        CC15IC = CC15IC | 0x80;
        CC24 = CC24 + 1;
        v_tooth_period = uVar1;
        if (((v_crk_flags3 & 2) != 0) && ((bool)(bVar6 >> 5 ^ (byte)((uVar2 & 2) >> 1)))) {
          v_crk_flags3 = v_crk_flags3 | 4;
          v_crk_flags = v_crk_flags & 0xfeff | 0x800 | uVar3 << 8 | 0x80;
          v_camin_edge_tooth = v_crk_tooth_no;
          if (uVar3 == (v_crk_flags2 & 0x80) >> 7) {
            if ((bVar9 < 9) || (0x19 < bVar9)) {
              v_crk_cam_gap_cnt = v_crk_cam_gap_cnt + 1;
            }
            else if (v_crk_cam_gap_cnt != 0) {
              v_crk_cam_gap_cnt = v_crk_cam_gap_cnt - 1;
            }
          }
          else if ((bVar9 < 0x45) || (0x55 < bVar9)) {
            v_crk_cam_gap_cnt = v_crk_cam_gap_cnt + 1;
          }
          else if (v_crk_cam_gap_cnt != 0) {
            v_crk_cam_gap_cnt = v_crk_cam_gap_cnt - 1;
          }
        }
      }
      else {
        v_crk_flags = v_crk_flags & 0xfdff;
        v_crk_tooth_no = 0;
        CC24 = 0x1002;
        T0 = (ushort)&PTR_DAT_071001;
        S0EIC = S0EIC & 0xff7f;
        v_crk_flags2 = v_crk_flags2 | 0x1000;
        _v_crk_sync_err = 0x4040;
        T78CON = T78CON & 0xffbf | 0x40;
        bVar9 = v_crk_tooth_no;
      }
    }
    else {
      S0EIC = S0EIC | 0xff;
      T6IC = T6IC | 0xff;
      __atomic(1);
      CC13IC = CC13IC | 0xff;
      __atomic(1);
      CC15IC = CC15IC | 0xff;
      T5IC = T5IC | 0xff;
      CRIC = CRIC | 0xff;
      T6CON = T6CON & 0xffbf;
      T5CON = T5CON & 0xffbf;
      T01CON = T01CON & 0xffbf;
      T78CON = T78CON & 0xffbf;
      v_crk_flags = v_crk_flags & 0xffbf | 8;
      v_crk_flags3 = v_crk_flags3 & 0xfffe;
      v_seg_time_t1 = 0xffff;
      DAT_00f732 = 0xffff;
      v_crk_flags2 = v_crk_flags2 & 0xffef;
      v_seg_period_t5 = 0xffff;
      v_tooth_period_x120 = 0xffff;
    }
    goto LAB_09d3be;
  }
  if (0x493e < uVar1) {
    S0EIC = S0EIC | 0xff;
    T6IC = T6IC | 0xff;
    __atomic(1);
    CC13IC = CC13IC | 0xff;
    __atomic(1);
    CC15IC = CC15IC | 0xff;
    T5IC = T5IC | 0xff;
    CRIC = CRIC | 0xff;
    T6CON = T6CON & 0xffbf;
    T5CON = T5CON & 0xffbf;
    T01CON = T01CON & 0xffbf;
    T78CON = T78CON & 0xffbf;
    v_crk_flags = v_crk_flags & 0xffbf | 8;
    v_crk_flags3 = v_crk_flags3 & 0xfffe;
    v_seg_time_t1 = 0xffff;
    DAT_00f732 = 0xffff;
    v_crk_flags2 = v_crk_flags2 & 0xffef;
    v_seg_period_t5 = 0xffff;
    v_tooth_period_x120 = 0xffff;
    goto LAB_09d3be;
  }
  if (v_crk_cam_gap_cnt == 0) {
    T78CON = T78CON & 0xffbf;
    uVar3 = uVar2 & 2 | uVar3;
    T0._0_1_ = (byte)T7;
    v_crk_tooth_no = bVar9;
    if (uVar3 == v_crk_cam_phase_ref) {
      v_seg_cyl_isr = 3;
      CC24 = DAT_073558;
      if ((v_crk_flags2 & 0x100) != 0) {
        CRIC = 0x73;
      }
      if (0x3c < bVar9) {
        v_crk_tooth_no = (byte)T0;
      }
      CC4 = 4;
      bVar9 = -('\x01' - (byte)T0);
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x78;
      }
      if (2 < bVar9) {
        __atomic(1);
        CC4IC = CC4IC & 0xff7f | 0x80;
      }
      cVar10 = -('\x01' - (byte)T0);
      if (cVar10 < '\0') {
        cVar10 = cVar10 + 'x';
      }
      if (cVar10 != '\0') {
        __atomic(1);
        CC6IC = CC6IC & 0xff7f | 0x80;
      }
      CC7 = 0x20;
      bVar9 = -('\x01' - (byte)T0);
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x78;
      }
      if (0x1e < bVar9) {
        __atomic(1);
        CC7IC = CC7IC & 0xff7f | 0x80;
      }
      bVar9 = -('\x01' - (byte)T0);
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x78;
      }
      if (0x3c < bVar9) {
        __atomic(1);
        CC5IC = CC5IC & 0xff7f | 0x80;
      }
      CC23 = 0x1f;
      uVar1 = S0RIC & 0xffa7 | 0x7f;
      uVar8 = P8 | 0x80;
      if (0x1e < T7) {
        uVar1 = S0RIC & 0xff27 | 0xff;
        uVar8 = P8 & 0xff7f;
      }
      P8 = uVar8;
      S0RIC = uVar1;
      v_knk_cyl = DAT_00b555;
      CC12 = (undefined1 *)(ushort)*(byte *)(DAT_00b555 + 0xcde3);
      if ((undefined1 *)((short)&DAT_070077 + 1) < CC12) {
        CC12 = CC12 + -0x78;
      }
      v_sched_evt_overrun =
           v_sched_evt_overrun & 0xfbff | v_sched_evt_overrun & 0x400 | v_sched_evt_pend & 0x400;
      v_sched_evt_pend = v_sched_evt_pend & 0xfbff | (v_sched_evt_enable | 0x4400) & 0x400;
    }
    else {
      if ((~uVar3 & 3) != v_crk_cam_phase_ref) {
        S0EIC = S0EIC | 0xff;
        T6IC = T6IC | 0xff;
        __atomic(1);
        CC13IC = CC13IC | 0xff;
        __atomic(1);
        CC15IC = CC15IC | 0xff;
        T5IC = T5IC | 0xff;
        CRIC = CRIC | 0xff;
        T6CON = T6CON & 0xffbf;
        T5CON = T5CON & 0xffbf;
        T01CON = T01CON & 0xffbf;
        v_crk_flags = v_crk_flags & 0xffbf | 8;
        v_crk_flags3 = v_crk_flags3 & 0xfffe;
        v_seg_time_t1 = 0xffff;
        DAT_00f732 = 0xffff;
        v_crk_flags2 = v_crk_flags2 & 0xffef;
        v_seg_period_t5 = 0xffff;
        v_tooth_period_x120 = 0xffff;
        goto LAB_09d3be;
      }
      v_seg_cyl_isr = 1;
      CC24 = DAT_073584;
      if ((v_crk_flags2 & 0x100) != 0) {
        CRIC = 0x73;
      }
      if (bVar9 < 0x3d) {
        v_crk_tooth_no = (byte)T0;
      }
      CC4 = 0x5c;
      bVar9 = -('=' - (byte)T0);
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x78;
      }
      if (0x1e < bVar9) {
        __atomic(1);
        CC4IC = CC4IC & 0xff7f | 0x80;
      }
      bVar9 = -('=' - (byte)T0);
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x78;
      }
      if (0x3c < bVar9) {
        __atomic(1);
        CC6IC = CC6IC & 0xff7f | 0x80;
      }
      CC7 = 0x40;
      bVar9 = -('=' - (byte)T0);
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x78;
      }
      if (2 < bVar9) {
        __atomic(1);
        CC7IC = CC7IC & 0xff7f | 0x80;
      }
      cVar10 = -('=' - (byte)T0);
      if (cVar10 < '\0') {
        cVar10 = cVar10 + 'x';
      }
      if (cVar10 != '\0') {
        __atomic(1);
        CC5IC = CC5IC & 0xff7f | 0x80;
      }
      CC23 = 0x5b;
      uVar1 = S0RIC & 0xffa7 | 0x7f;
      uVar8 = P8 | 0x80;
      if (0x5a < T7) {
        uVar1 = S0RIC & 0xff27 | 0xff;
        uVar8 = P8 & 0xff7f;
      }
      P8 = uVar8;
      S0RIC = uVar1;
      v_knk_cyl = DAT_00b553;
      CC12 = (undefined1 *)(ushort)*(byte *)(DAT_00b553 + 0xcde3);
      if ((undefined1 *)((short)&DAT_070077 + 1) < CC12) {
        CC12 = CC12 + -0x78;
      }
      v_sched_evt_overrun =
           v_sched_evt_overrun & 0xfbff | v_sched_evt_overrun & 0x400 | v_sched_evt_pend & 0x400;
      v_sched_evt_pend = v_sched_evt_pend & 0xfbff | (v_sched_evt_enable | 0x4400) & 0x400;
    }
    DP8 = DP8 | 0x80;
    CCM1 = 0x66ff;
    T01CON = T01CON | 0x40;
    CCM5 = CCM5 & 0x8fff | 0x5000;
    T78CON = T78CON | 0x40;
    v_sched_evt_enable = v_sched_evt_enable | 0x4400;
    v_crk_flags = v_crk_flags | 0x20;
    v_tooth_stamp_prev = CC15 - in_r1;
    CC6 = 2;
    CC5 = 0x3e;
    T0 = T7;
    DAT_00f756 = CC15;
    DAT_00cd2d = 0;
    DAT_00cd2c = 0;
    DAT_00cd2b = 0;
    v_ign_state = 0;
    if ((v_crk_flags2 & 4) != 0) {
      v_sched_evt_enable = uVar7 | 0x4600;
      v_sched_evt_overrun =
           v_sched_evt_overrun & 0xfdff | v_sched_evt_overrun & 0x200 | v_sched_evt_pend & 0x200;
      v_sched_evt_pend = v_sched_evt_pend & 0xfdff | 0x200;
    }
    CC15IC = CC15IC | 0x80;
    bVar9 = v_crk_tooth_no;
    v_tooth_period = in_r1;
    goto LAB_09d3be;
  }
  if ((v_crk_flags3 & 2) == 2) {
    if ((v_crk_flags3 & 4) == 0) {
      v_crk_cam_gap_cnt = v_crk_cam_gap_cnt + 1;
    }
    else {
      v_crk_flags3 = v_crk_flags3 & 0xfffb;
    }
  }
  else {
    v_crk_flags3 = v_crk_flags3 | 2;
  }
  if (v_crk_cam_gap_cnt < DAT_00cd45) {
    uVar3 = uVar2 & 2 | uVar3;
    if (uVar3 == v_crk_cam_phase_ref) {
      v_crk_tooth_no = 1;
    }
    else {
      if ((~uVar3 & 3) != v_crk_cam_phase_ref) goto LAB_09d218;
      v_crk_tooth_no = 0x3d;
    }
    v_crk_flags = v_crk_flags | 0x200;
    CC24 = CC24 + 1;
    bVar9 = v_crk_tooth_no;
  }
  else {
LAB_09d218:
    S0EIC = S0EIC | 0xff;
    T6IC = T6IC | 0xff;
    __atomic(1);
    CC13IC = CC13IC | 0xff;
    __atomic(1);
    CC15IC = CC15IC | 0xff;
    T5IC = T5IC | 0xff;
    CRIC = CRIC | 0xff;
    T6CON = T6CON & 0xffbf;
    T5CON = T5CON & 0xffbf;
    T01CON = T01CON & 0xffbf;
    T78CON = T78CON & 0xffbf;
    v_crk_flags = v_crk_flags & 0xffbf | 8;
    v_crk_flags3 = v_crk_flags3 & 0xfffe;
    v_seg_time_t1 = 0xffff;
    DAT_00f732 = 0xffff;
    v_crk_flags2 = v_crk_flags2 & 0xffef;
    v_seg_period_t5 = 0xffff;
    v_tooth_period_x120 = 0xffff;
  }
LAB_09d3be:
  v_crk_tooth_no = bVar9;
  if (CC24 <= T0) {
    S0EIC = S0EIC | 0x80;
  }
  return;
}


/* ---- disassembly ----
09ce14  scxt 0xff0e,#0x0
09ce18  push 0xfe0c
09ce1a  push 0xfe0e
09ce1c  mov r5,0xfe9e
09ce20  sub r5,r9
09ce22  mov r9,0xfe9e
09ce26  cmp r5,#0x16
09ce2a  jmpa cc_C,0x09d398
09ce2e  shl r6,#0x1
09ce30  bmov r6.0x0,0xffc0.0xd
09ce34  jb 0xfd90.0x1,0x09ce58
09ce38  bcmp r6.0x0,r6.0x1
09ce3c  jmpr cc_NN,0x09ce58
09ce3e  bset 0xfd8c.0x9
09ce40  jb r6.0x0,0x09ce4e
09ce44  movb RL0,0xcd40
09ce48  movb 0xcd46,RL0
09ce4c  jmpr cc_UC,0x09ce58
09ce4e  LAB_09ce4e: movb RL0,0xcd41
09ce52  movb 0xcd46,RL0
09ce56  jmpr cc_UC,0x09ce58
09ce58  LAB_09ce58: movb RL0,0xcd46
09ce5c  cmpb RL0,#0x78
09ce60  jmpr cc_C,0x09ce66
09ce62  movb 0xcd46,0xff1c
09ce66  LAB_09ce66: subb 0xcd46,0xff1e
09ce6a  mulu r1,r1
09ce6c  divlu r3
09ce6e  jmpr cc_V,0x09ce86
09ce70  mov r3,r1
09ce72  mov r1,0xfe0e
09ce76  movbz 0xfe0c,RH5
09ce7a  mov 0xfe0e,#0x0
09ce7e  movb 0xfe0f,RL5
09ce82  divlu r1
09ce84  jmpr cc_NV,0x09ce8a
09ce86  LAB_09ce86: mov 0xfe0e,0xff1e
09ce8a  LAB_09ce8a: mov r1,r5
09ce8c  mov r7,0xfe0e
09ce90  cmp r7,#0x580
09ce94  jmpa cc_UGT,0x09d29e
09ce98  cmp r7,#0x233
09ce9c  jmpa cc_C,0x09d29e
09cea0  cmp r5,#0x493e
09cea4  jmpa cc_UGT,0x09d25c
09cea8  movb RL0,0xcd44
09ceac  jmpa cc_NE,0x09d1d0
09ceb0  bclr 0xff20.0x6
09ceb2  and r6,#0x3
09ceb4  cmp r6,0xf78a
09ceb8  jmpa cc_NE,0x09d012
09cebc  movb RL0,#0x3
09cebe  movb 0xcd43,RL0
09cec2  mov r0,0xfe9e
09cec6  mov 0xf756,r0
09ceca  sub r0,r3
09cecc  mov 0xf754,r0
09ced0  mov 0xf77c,r3
09ced4  mov r7,r3
09ced6  mov r6,#0xb558
09ceda  mov r0,[r6+]
09cedc  mov 0xfe70,r0
09cee0  mov r4,[r6+]
09cee2  jnb 0xfd8e.0x8,0x09ceea
09cee6  mov 0xff6a,#0x73
09ceea  LAB_09ceea: extr #0x1
09ceec  mov 0xfe50,#0x1
09cef0  mov 0xfe50,0xf050
09cef4  movb RL0,0xcd46
09cef8  cmpb RL0,#0x3c
09cefc  jmpr cc_ULE,0x09cf02
09cefe  movb 0xcd46,0xfe50
09cf02  LAB_09cf02: bset 0xff50.0x6
09cf04  bset 0xff20.0x6
09cf06  bset 0xfd8c.0x5
09cf08  mov r2,#0x0
09cf0a  bset 0xfdf6.0xe
09cf0c  movb RL0,#0x0
09cf0e  movb 0xcd2a,RL0
09cf12  movb RL0,#0x4
09cf14  movbz 0xfe88,RL0
09cf18  bfldl 0xff54,#0x6,#0xf
09cf1c  movb RL0,#0x1
09cf1e  subb RL0,0xfe50
09cf22  negb RL0
09cf24  cmpb RL0,#0x0
09cf26  jmpr cc_SGE,0x09cf2c
09cf28  addb RL0,#0x78
09cf2c  LAB_09cf2c: cmpb RL0,#0x3
09cf2e  jmpr cc_C,0x09cf36
09cf30  atomic #0x1
09cf32  bfldl 0xff80,#0x80,#0x80
09cf36  LAB_09cf36: movb RL0,#0x0
09cf38  movb 0xcd2b,RL0
09cf3c  movb RL0,#0x2
09cf3e  movbz 0xfe8c,RL0
09cf42  bfldh 0xff54,#0xf,#0x6
09cf46  movb RL0,#0x1
09cf48  subb RL0,0xfe50
09cf4c  negb RL0
09cf4e  cmpb RL0,#0x0
09cf50  jmpr cc_SGE,0x09cf56
09cf52  addb RL0,#0x78
09cf56  LAB_09cf56: cmpb RL0,#0x1
09cf58  jmpr cc_C,0x09cf60
09cf5a  atomic #0x1
09cf5c  bfldl 0xff84,#0x80,#0x80
09cf60  LAB_09cf60: movb RL0,#0x0
09cf62  movb 0xcd2c,RL0
09cf66  movb RL0,#0x20
09cf6a  movbz 0xfe8e,RL0
09cf6e  bfldh 0xff54,#0xf0,#0x60
09cf72  movb RL0,#0x1
09cf74  subb RL0,0xfe50
09cf78  negb RL0
09cf7a  cmpb RL0,#0x0
09cf7c  jmpr cc_SGE,0x09cf82
09cf7e  addb RL0,#0x78
09cf82  LAB_09cf82: cmpb RL0,#0x1f
09cf86  jmpr cc_C,0x09cf8e
09cf88  atomic #0x1
09cf8a  bfldl 0xff86,#0x80,#0x80
09cf8e  LAB_09cf8e: movb RL0,#0x0
09cf90  movb 0xcd2d,RL0
09cf94  movb RL0,#0x3e
09cf98  movbz 0xfe8a,RL0
09cf9c  bfldl 0xff54,#0x60,#0xf0
09cfa0  movb RL0,#0x1
09cfa2  subb RL0,0xfe50
09cfa6  negb RL0
09cfa8  cmpb RL0,#0x0
09cfaa  jmpr cc_SGE,0x09cfb0
09cfac  addb RL0,#0x78
09cfb0  LAB_09cfb0: cmpb RL0,#0x3d
09cfb4  jmpr cc_C,0x09cfbc
09cfb6  atomic #0x1
09cfb8  bfldl 0xff82,#0x80,#0x80
09cfbc  LAB_09cfbc: bset 0xffd6.0x7
09cfbe  bset 0xffd4.0x7
09cfc0  mov r0,0xf050
09cfc4  add r0,0xff1e
09cfc8  mov 0xfe6e,r0
09cfcc  bfldh 0xff24,#0x70,#0x50
09cfd0  extr #0x1
09cfd2  bfldl 0xff6e,#0x58,#0x7f
09cfd6  mov 0xfe6e,#0x1f
09cfda  cmp 0xfe6e,0xf050
09cfde  jmpr cc_UGT,0x09cfe8
09cfe0  extr #0x1
09cfe2  bfldl 0xff6e,#0x80,#0x80
09cfe6  bclr 0xffd4.0x7
09cfe8  LAB_09cfe8: mov r0,#0x3
09cfea  movb RL0,[r0+#0xb552]
09cfee  movb 0xcdfb,RL0
09cff2  movb RL0,[r0+#0xcde3]
09cff6  cmp r0,#0x78
09cffa  jmpr cc_ULE,0x09d000
09cffc  sub r0,#0x78
09d000  LAB_09d000: mov 0xfe98,r0
09d004  bset 0xfdf6.0xa
09d006  bor 0xfdf8.0xa,0xfdf4.0xa
09d00a  bmov 0xfdf4.0xa,0xfdf6.0xa
09d00e  jmpa cc_UC,0x09d1bc
09d012  LAB_09d012: cpl r6
09d014  and r6,#0x3
09d016  cmp r6,0xf78a
09d01a  jmpa cc_NE,0x09d17c
09d01e  movb RL0,#0x1
09d020  movb 0xcd43,RL0
09d024  mov r0,0xfe9e
09d028  mov 0xf756,r0
09d02c  sub r0,r3
09d02e  mov 0xf754,r0
09d032  mov 0xf77c,r3
09d036  mov r7,r3
09d038  mov r6,#0xb584
09d03c  mov r0,[r6+]
09d03e  mov 0xfe70,r0
09d042  mov r4,[r6+]
09d044  jnb 0xfd8e.0x8,0x09d04c
09d048  mov 0xff6a,#0x73
09d04c  LAB_09d04c: extr #0x1
09d04e  mov 0xfe50,#0x3d
09d052  mov 0xfe50,0xf050
09d056  movb RL0,0xcd46
09d05a  cmpb RL0,#0x3c
09d05e  jmpr cc_UGT,0x09d064
09d060  movb 0xcd46,0xfe50
09d064  LAB_09d064: bset 0xff50.0x6
09d066  bset 0xff20.0x6
09d068  bset 0xfd8c.0x5
09d06a  mov r2,#0x0
09d06c  bset 0xfdf6.0xe
09d06e  movb RL0,#0x0
09d070  movb 0xcd2a,RL0
09d074  movb RL0,#0x5c
09d078  movbz 0xfe88,RL0
09d07c  bfldl 0xff54,#0x6,#0xf
09d080  movb RL0,#0x3d
09d084  subb RL0,0xfe50
09d088  negb RL0
09d08a  cmpb RL0,#0x0
09d08c  jmpr cc_SGE,0x09d092
09d08e  addb RL0,#0x78
09d092  LAB_09d092: cmpb RL0,#0x1f
09d096  jmpr cc_C,0x09d09e
09d098  atomic #0x1
09d09a  bfldl 0xff80,#0x80,#0x80
09d09e  LAB_09d09e: movb RL0,#0x0
09d0a0  movb 0xcd2b,RL0
09d0a4  movb RL0,#0x2
09d0a6  movbz 0xfe8c,RL0
09d0aa  bfldh 0xff54,#0xf,#0x6
09d0ae  movb RL0,#0x3d
09d0b2  subb RL0,0xfe50
09d0b6  negb RL0
09d0b8  cmpb RL0,#0x0
09d0ba  jmpr cc_SGE,0x09d0c0
09d0bc  addb RL0,#0x78
09d0c0  LAB_09d0c0: cmpb RL0,#0x3d
09d0c4  jmpr cc_C,0x09d0cc
09d0c6  atomic #0x1
09d0c8  bfldl 0xff84,#0x80,#0x80
09d0cc  LAB_09d0cc: movb RL0,#0x0
09d0ce  movb 0xcd2c,RL0
09d0d2  movb RL0,#0x40
09d0d6  movbz 0xfe8e,RL0
09d0da  bfldh 0xff54,#0xf0,#0x60
09d0de  movb RL0,#0x3d
09d0e2  subb RL0,0xfe50
09d0e6  negb RL0
09d0e8  cmpb RL0,#0x0
09d0ea  jmpr cc_SGE,0x09d0f0
09d0ec  addb RL0,#0x78
09d0f0  LAB_09d0f0: cmpb RL0,#0x3
09d0f2  jmpr cc_C,0x09d0fa
09d0f4  atomic #0x1
09d0f6  bfldl 0xff86,#0x80,#0x80
09d0fa  LAB_09d0fa: movb RL0,#0x0
09d0fc  movb 0xcd2d,RL0
09d100  movb RL0,#0x3e
09d104  movbz 0xfe8a,RL0
09d108  bfldl 0xff54,#0x60,#0xf0
09d10c  movb RL0,#0x3d
09d110  subb RL0,0xfe50
09d114  negb RL0
09d116  cmpb RL0,#0x0
09d118  jmpr cc_SGE,0x09d11e
09d11a  addb RL0,#0x78
09d11e  LAB_09d11e: cmpb RL0,#0x1
09d120  jmpr cc_C,0x09d128
09d122  atomic #0x1
09d124  bfldl 0xff82,#0x80,#0x80
09d128  LAB_09d128: bset 0xffd6.0x7
09d12a  bset 0xffd4.0x7
09d12c  mov r0,0xf050
09d130  add r0,0xff1e
09d134  mov 0xfe6e,r0
09d138  bfldh 0xff24,#0x70,#0x50
09d13c  extr #0x1
09d13e  bfldl 0xff6e,#0x58,#0x7f
09d142  mov 0xfe6e,#0x5b
09d146  cmp 0xfe6e,0xf050
09d14a  jmpr cc_UGT,0x09d154
09d14c  extr #0x1
09d14e  bfldl 0xff6e,#0x80,#0x80
09d152  bclr 0xffd4.0x7
09d154  LAB_09d154: mov r0,#0x1
09d156  movb RL0,[r0+#0xb552]
09d15a  movb 0xcdfb,RL0
09d15e  movb RL0,[r0+#0xcde3]
09d162  cmp r0,#0x78
09d166  jmpr cc_ULE,0x09d16c
09d168  sub r0,#0x78
09d16c  LAB_09d16c: mov 0xfe98,r0
09d170  bset 0xfdf6.0xa
09d172  bor 0xfdf8.0xa,0xfdf4.0xa
09d176  bmov 0xfdf4.0xa,0xfdf6.0xa
09d17a  jmpr cc_UC,0x09d1bc
09d17c  LAB_09d17c: extr #0x1
09d17e  bfldl 0xff70,#0x0,#0xff
09d182  bfldl 0xff68,#0x0,#0xff
09d186  atomic #0x1
09d188  bfldl 0xff92,#0x0,#0xff
09d18c  atomic #0x1
09d18e  bfldl 0xff96,#0x0,#0xff
09d192  bfldl 0xff66,#0x0,#0xff
09d196  bfldl 0xff6a,#0x0,#0xff
09d19a  bclr 0xff48.0x6
09d19c  bclr 0xff46.0x6
09d19e  bclr 0xff50.0x6
09d1a0  bclr 0xff20.0x6
09d1a2  bclr 0xfd8c.0x6
09d1a4  bset 0xfd8c.0x3
09d1a6  bclr 0xfd90.0x0
09d1a8  mov 0xf730,0xff1e
09d1ac  mov 0xf732,0xff1e
09d1b0  bclr 0xfd8e.0x4
09d1b2  mov 0xf788,0xff1e
09d1b6  mov 0xf744,0xff1e
09d1ba  jmpr cc_UC,0x09d258
09d1bc  LAB_09d1bc: jnb 0xfd8e.0x2,0x09d1ca
09d1c0  bset 0xfdf6.0x9
09d1c2  bor 0xfdf8.0x9,0xfdf4.0x9
09d1c6  bmov 0xfdf4.0x9,0xfdf6.0x9
09d1ca  LAB_09d1ca: extr #0x1
09d1cc  bset 0xff96.0x7
09d1ce  jmpr cc_UC,0x09d258
09d1d0  LAB_09d1d0: jnbs 0xfd90.0x1,0x09d1dc
09d1d4  jbc 0xfd90.0x2,0x09d1dc
09d1d8  subb 0xcd44,0xff1e
09d1dc  LAB_09d1dc: movb RL0,0xcd44
09d1e0  cmpb RL0,0xcd45
09d1e4  jmpr cc_NC,0x09d218
09d1e6  mov r0,r6
09d1e8  and r0,#0x3
09d1ea  cmp r0,0xf78a
09d1ee  jmpr cc_NE,0x09d1fa
09d1f0  bset 0xfd8c.0x9
09d1f2  movb RL0,#0x1
09d1f4  movb 0xcd46,RL0
09d1f8  jmpr cc_UC,0x09d210
09d1fa  LAB_09d1fa: cpl r0
09d1fc  and r0,#0x3
09d1fe  cmp r0,0xf78a
09d202  jmpr cc_NE,0x09d218
09d204  bset 0xfd8c.0x9
09d206  movb RL0,#0x3d
09d20a  movb 0xcd46,RL0
09d20e  jmpr cc_UC,0x09d210
09d210  LAB_09d210: mov r1,r3
09d212  sub 0xfe70,0xff1e
09d216  jmpr cc_UC,0x09d258
09d218  LAB_09d218: extr #0x1
09d21a  bfldl 0xff70,#0x0,#0xff
09d21e  bfldl 0xff68,#0x0,#0xff
09d222  atomic #0x1
09d224  bfldl 0xff92,#0x0,#0xff
09d228  atomic #0x1
09d22a  bfldl 0xff96,#0x0,#0xff
09d22e  bfldl 0xff66,#0x0,#0xff
09d232  bfldl 0xff6a,#0x0,#0xff
09d236  bclr 0xff48.0x6
09d238  bclr 0xff46.0x6
09d23a  bclr 0xff50.0x6
09d23c  bclr 0xff20.0x6
09d23e  bclr 0xfd8c.0x6
09d240  bset 0xfd8c.0x3
09d242  bclr 0xfd90.0x0
09d244  mov 0xf730,0xff1e
09d248  mov 0xf732,0xff1e
09d24c  bclr 0xfd8e.0x4
09d24e  mov 0xf788,0xff1e
09d252  mov 0xf744,0xff1e
09d256  jmpr cc_UC,0x09d258
09d258  LAB_09d258: jmpa cc_UC,0x09d3be
09d25c  LAB_09d25c: extr #0x1
09d25e  bfldl 0xff70,#0x0,#0xff
09d262  bfldl 0xff68,#0x0,#0xff
09d266  atomic #0x1
09d268  bfldl 0xff92,#0x0,#0xff
09d26c  atomic #0x1
09d26e  bfldl 0xff96,#0x0,#0xff
09d272  bfldl 0xff66,#0x0,#0xff
09d276  bfldl 0xff6a,#0x0,#0xff
09d27a  bclr 0xff48.0x6
09d27c  bclr 0xff46.0x6
09d27e  bclr 0xff50.0x6
09d280  bclr 0xff20.0x6
09d282  bclr 0xfd8c.0x6
09d284  bset 0xfd8c.0x3
09d286  bclr 0xfd90.0x0
09d288  mov 0xf730,0xff1e
09d28c  mov 0xf732,0xff1e
09d290  bclr 0xfd8e.0x4
09d292  mov 0xf788,0xff1e
09d296  mov 0xf744,0xff1e
09d29a  jmpa cc_UC,0x09d3be
09d29e  LAB_09d29e: cmp r5,#0x186a
09d2a2  jmpr cc_UGT,0x09d358
09d2a4  cmp r7,#0x200
09d2a8  jmpr cc_UGT,0x09d330
09d2aa  cmp r7,#0x80
09d2ae  jmpr cc_C,0x09d330
09d2b0  mov 0xf77c,r5
09d2b4  mov r8,0xfe9e
09d2b8  extr #0x1
09d2ba  bset 0xff96.0x7
09d2bc  sub 0xfe70,0xff1e
09d2c0  jnb 0xfd90.0x1,0x09d32e
09d2c4  bcmp r6.0x0,r6.0x1
09d2c8  jmpr cc_NN,0x09d32e
09d2ca  bset 0xfd90.0x2
09d2cc  bset 0xfd8c.0xb
09d2ce  bmov 0xfd8c.0x8,r6.0x0
09d2d2  bset 0xfd8c.0x7
09d2d4  movb RL0,0xcd46
09d2d8  subb RL0,#0x1
09d2da  movb 0xcd3f,RL0
09d2de  bmov r0.0x0,r6.0x0
09d2e2  bxor r0.0x0,0xfd8e.0x7
09d2e6  jnb r0.0x0,0x09d30c
09d2ea  movb RL0,0xcd46
09d2ee  cmpb RL0,#0x45
09d2f2  jmpr cc_C,0x09d306
09d2f4  cmpb RL0,#0x55
09d2f8  jmpr cc_UGT,0x09d306
09d2fa  movb RL0,0xcd44
09d2fe  jmpr cc_EQ,0x09d304
09d300  addb 0xcd44,0xff1e
09d304  LAB_09d304: jmpr cc_UC,0x09d32e
09d306  LAB_09d306: subb 0xcd44,0xff1e
09d30a  jmpr cc_UC,0x09d32e
09d30c  LAB_09d30c: movb RL0,0xcd46
09d310  cmpb RL0,#0x9
09d314  jmpr cc_C,0x09d328
09d316  cmpb RL0,#0x19
09d31a  jmpr cc_UGT,0x09d328
09d31c  movb RL0,0xcd44
09d320  jmpr cc_EQ,0x09d326
09d322  addb 0xcd44,0xff1e
09d326  LAB_09d326: jmpr cc_UC,0x09d32e
09d328  LAB_09d328: subb 0xcd44,0xff1e
09d32c  jmpr cc_UC,0x09d32e
09d32e  LAB_09d32e: jmpr cc_UC,0x09d3be
09d330  LAB_09d330: bclr 0xff20.0x6
09d332  bclr 0xfd8c.0x9
09d334  movb 0xcd46,0xff1c
09d338  mov r4,#0xcbac
09d33c  mov 0xfe70,#0x1002
09d340  extr #0x1
09d342  mov 0xfe50,#0x1001
09d346  extr #0x1
09d348  bclr 0xff70.0x7
09d34a  bset 0xfd8e.0xc
09d34c  mov r0,#0x4040
09d350  mov 0xf750,r0
09d354  bset 0xff20.0x6
09d356  jmpr cc_UC,0x09d3be
09d358  LAB_09d358: extr #0x1
09d35a  bfldl 0xff70,#0x0,#0xff
09d35e  bfldl 0xff68,#0x0,#0xff
09d362  atomic #0x1
09d364  bfldl 0xff92,#0x0,#0xff
09d368  atomic #0x1
09d36a  bfldl 0xff96,#0x0,#0xff
09d36e  bfldl 0xff66,#0x0,#0xff
09d372  bfldl 0xff6a,#0x0,#0xff
09d376  bclr 0xff48.0x6
09d378  bclr 0xff46.0x6
09d37a  bclr 0xff50.0x6
09d37c  bclr 0xff20.0x6
09d37e  bclr 0xfd8c.0x6
09d380  bset 0xfd8c.0x3
09d382  bclr 0xfd90.0x0
09d384  mov 0xf730,0xff1e
09d388  mov 0xf732,0xff1e
09d38c  bclr 0xfd8e.0x4
09d38e  mov 0xf788,0xff1e
09d392  mov 0xf744,0xff1e
09d396  jmpr cc_UC,0x09d3be
09d398  LAB_09d398: bclr 0xff20.0x6
09d39a  bclr 0xfd8c.0x9
09d39c  movb 0xcd46,0xff1c
09d3a0  mov r4,#0xcbac
09d3a4  mov 0xfe70,#0x1002
09d3a8  extr #0x1
09d3aa  mov 0xfe50,#0x1001
09d3ae  extr #0x1
09d3b0  bclr 0xff70.0x7
09d3b2  bset 0xfd8e.0xc
09d3b4  mov r0,#0x8080
09d3b8  mov 0xf750,r0
09d3bc  bset 0xff20.0x6
09d3be  LAB_09d3be: pop 0xfe0e
09d3c0  pop 0xfe0c
09d3c2  pop 0xff0e
09d3c4  jmpa cc_UC,0x09dafa
*/
