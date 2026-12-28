// mon_cruise_check @ 0a605e  (928 bytes)

/* WARNING: Removing unreachable block (ram,0x0a6372) */
/* WARNING: Removing unreachable block (ram,0x0a62ce) */
/* WARNING: Removing unreachable block (ram,0x0a6260) */
/* WARNING: Removing unreachable block (ram,0x0a6164) */
/* WARNING: Removing unreachable block (ram,0x0a614e) */
/* WARNING: Removing unreachable block (ram,0x0a623a) */
/* WARNING: Removing unreachable block (ram,0x0a62a2) */
/* WARNING: Removing unreachable block (ram,0x0a63b0) */
/* WARNING: Removing unreachable block (ram,0x0a63c2) */
/* WARNING: Removing unreachable block (ram,0x0a62f6) */
/* WARNING: Removing unreachable block (ram,0x0a63ee) */
/* slot 2 (40 ms): cruise demand 0xD18E>>8 -> 0xC7CC while active (0xFD3C.14), held 0x73A3E (85
   passes = 3.4 s) after; checks CAN stalk alive 0xC78B (timeout 0x73A41=4), parity (0x73A3D=4),
   speed 0xD1AD >= 0x73A58 (9), brake 0xFD5C.8, config 0x73A59 (1); debounced 0x73A04/0x73A13 (1/12)
   -> 0xFD3E.6 (sub-code 8, zeros 0xC7CC) */

void mon_cruise_check(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  
  bVar9 = 0;
  v_mon_flow_cnt2 = v_mon_flow_cnt2 + 0xd;
  uVar2 = PSW & 0xffbf;
  if ((bool)((byte)((v_cru_flags2 & 0x20) >> 5) ^ (byte)((v_mon_faults_cpl2 & 4) >> 2) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((bool)((byte)((v_cru_flags2 & 0x40) >> 6) ^ (byte)((v_mon_faults_cpl2 & 8) >> 3) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (DAT_00c7cd != (byte)~DAT_00c7d3) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_cruise_tq != (byte)~DAT_00c7d2) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar4 = (DAT_00fd74 & 0x100) >> 8;
  if ((uVar4 == 0) || (c_mon_cruise_can != '\x01')) {
    bVar10 = 1;
  }
  else {
    bVar10 = (byte)((DAT_00fd32 & 8) >> 3);
  }
  uVar7 = (PSW & 8) >> 3 ^ 1;
  uVar6 = (PSW & 8) >> 3;
  uVar3 = uVar6 << 1;
  bVar1 = (byte)uVar7;
  if ((bool)(bVar1 ^ (byte)((PSW & 8) >> 3) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((uVar4 != 0) && (c_mon_cruise_can == '\x01')) {
    if (DAT_00c7d0 != (byte)~DAT_00c7d5) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (DAT_00c7d1 != (byte)~DAT_00c7d6) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    bVar11 = c_mon_cruise_alive_tmout;
    bVar10 = DAT_00c78b;
    if ((DAT_00c7d1 == DAT_00c78b) && (bVar11 = DAT_00c7d0, bVar10 = DAT_00c7d1, DAT_00c7d0 != 0)) {
      bVar11 = DAT_00c7d0 - 1;
    }
    DAT_00c7d5 = ~bVar11;
    DAT_00c7d6 = ~bVar10;
    bVar9 = DAT_00c78b;
    DAT_00c7d0 = bVar11;
    DAT_00c7d1 = bVar10;
  }
  bVar11 = (byte)uVar6;
  if ((uVar4 != 0) && (c_mon_cruise_can == '\x01')) {
    if ((bool)(bVar1 ^ bVar11 ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    bVar10 = bVar9 + (char)((DAT_00fd32 & 0x20) >> 5) + ((byte)DAT_00fd32 & 1) + bVar1 +
             (char)((DAT_00fd32 & 2) >> 1) + (char)((DAT_00fd32 & 0x40) >> 6) & 1;
  }
  if ((bool)((byte)(v_cru_flags2 >> 8) & 1 ^ (byte)((v_mon_faults_cpl2 & 0x10) >> 4) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((bool)(bVar1 ^ bVar11 ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (DAT_00c7cf != (byte)~DAT_00c7d4) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (uVar7 == 0) {
    DAT_00c7cf = 0;
  }
  else if (DAT_00c7cf < c_mon_cruise_parity_lim) {
    DAT_00c7cf = DAT_00c7cf + 1;
  }
  uVar4 = v_cru_flags2 & 0xfe7f | uVar7 << 7 | ((PSW & 8) >> 3 ^ 1) << 8;
  uVar7 = ((PSW & 8) >> 3) << 4;
  uVar6 = v_mon_faults_cpl2 & 0xffed | uVar3 | uVar7;
  uVar8 = (PSW & 8) >> 3 ^ 1;
  PSW = uVar2 | uVar8 << 6;
  if ((bool)((byte)(uVar4 >> 8) & 1 ^ (byte)uVar8)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  DAT_00c7d4 = ~DAT_00c7cf;
  if ((v_mon_enable & 0x40) == 0) goto LAB_0a63f2;
  v_mon_cruise_tq = (byte)((ushort)v_cru_demand >> 8);
  DAT_00c7d2 = ~v_mon_cruise_tq;
  uVar8 = (v_cru_flags & 0x4000) >> 0xe;
  uVar5 = (v_cru_flags2 & 0x40) >> 6;
  if ((bool)((byte)((v_cru_flags2 & 0x40) >> 6) ^ (byte)((v_mon_faults_cpl2 & 8) >> 3) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((bool)(bVar1 ^ bVar11 ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  v_cru_flags2 = uVar4;
  if ((uVar8 != 0) && (bVar1 == 0)) {
    v_cru_flags2 = uVar4 | 0x20;
    uVar6 = v_mon_faults_cpl2 & 0xffe9 | uVar3 | uVar7;
  }
  v_mon_faults_cpl2 = uVar6;
  if ((bool)((byte)(v_cru_flags2 >> 8) & 1 ^ (byte)((v_mon_faults_cpl2 & 0x10) >> 4) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((((v_cru_flags2 & 0x100) != 0) || (uVar5 != 0)) || (uVar8 == 0)) {
    v_cru_flags2 = v_cru_flags2 & 0xffdf;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 | 4;
  }
  PSW = uVar2;
  if (uVar8 == 0) {
    if (DAT_00c7cd != (byte)~DAT_00c7d3) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (DAT_00c7cd == 0) {
      v_mon_cruise_tq = 0;
      DAT_00c7d2 = 0xff;
    }
    else {
      DAT_00c7cd = DAT_00c7cd - 1;
      DAT_00c7d3 = ~DAT_00c7cd;
    }
  }
  else if (uVar5 == 0) {
    DAT_00c7cd = c_mon_cruise_hold;
    DAT_00c7d3 = ~c_mon_cruise_hold;
    uVar4 = (v_mon_faults_cpl2 & 4) >> 2 ^ 1;
    PSW = uVar2 | uVar4 << 6;
    if ((bool)((byte)((v_cru_flags2 & 0x20) >> 5) ^ (byte)uVar4)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (((v_veh_speed_f._1_1_ < c_mon_cruise_speed_min) || ((v_mon_enable & 0x100) != 0)) ||
       ((v_cru_flags2 & 0x20) == 0)) {
LAB_0a6352:
      mon_cnt_inc(0xc7ce,0xc7d7,c_mon_cruise_step,c_mon_cruise_limit);
      if ((PSW & 0x40) != 0) {
        v_cru_flags2 = v_cru_flags2 | 0x40;
        v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xfff7;
      }
    }
    else {
      if (c_mon_cruise_can == '\x01') {
        if (DAT_00c7d0 != (byte)~DAT_00c7d5) {
          v_mon_status = v_mon_status | 0x80;
          DAT_00fdfe = DAT_00fdfe & 0xf7ff;
        }
        if (((DAT_00c7d0 == 0) || (bVar10 == 1)) ||
           (((DAT_00fd34 & 4) != 0 ||
            (((v_flt_active_50 & 0x20) != 0 || ((v_flt_active_50 & 0x400) != 0))))))
        goto LAB_0a6352;
      }
      mon_cnt_dec(0xc7ce,0xc7d7);
    }
  }
  uVar2 = (v_mon_faults_cpl2 & 8) >> 3 ^ 1;
  PSW = PSW & 0xffbf | uVar2 << 6;
  if ((bool)((byte)((v_cru_flags2 & 0x40) >> 6) ^ (byte)uVar2)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar4 = v_cru_flags2;
  uVar6 = v_mon_faults_cpl2;
  if ((v_cru_flags2 & 0x40) != 0) {
    v_mon_cruise_tq = 0;
    DAT_00c7d2 = 0xff;
  }
LAB_0a63f2:
  v_mon_faults_cpl2 = uVar6;
  v_cru_flags2 = uVar4;
  v_mon_flow_cnt2 = v_mon_flow_cnt2 >> 2;
  return;
}


/* ---- disassembly ----
0a605e  movb RL1,#0x0
0a6060  movb RL2,#0xd
0a6062  addb 0xcf07,RL2
0a6066  bmovn 0xff10.0x6,0xfdfc.0x2
0a606a  bcmp 0xfd3e.0x5,0xff10.0x6
0a606e  jmpr cc_NN,0x0a6074
0a6070  bset 0xfd94.0x7
0a6072  bclr 0xfdfe.0xb
0a6074  LAB_0a6074: bmovn 0xff10.0x6,0xfdfc.0x3
0a6078  bcmp 0xfd3e.0x6,0xff10.0x6
0a607c  jmpr cc_NN,0x0a6082
0a607e  bset 0xfd94.0x7
0a6080  bclr 0xfdfe.0xb
0a6082  LAB_0a6082: movb RL2,0xc7cd
0a6086  movb RL3,0xc7d3
0a608a  cplb RL3
0a608c  cmpb RL2,RL3
0a608e  jmpr cc_EQ,0x0a6094
0a6090  bset 0xfd94.0x7
0a6092  bclr 0xfdfe.0xb
0a6094  LAB_0a6094: movb RL2,0xc7cc
0a6098  movb RL3,0xc7d2
0a609c  cplb RL3
0a609e  cmpb RL2,RL3
0a60a0  jmpr cc_EQ,0x0a60a6
0a60a2  bset 0xfd94.0x7
0a60a4  bclr 0xfdfe.0xb
0a60a6  LAB_0a60a6: mov r12,#0x0
0a60a8  bmov r12.0x0,0xfd74.0x8
0a60ac  cmp r12,#0x0
0a60ae  jmpr cc_EQ,0x0a60c0
0a60b0  movb RL2,0x3a59
0a60b4  cmpb RL2,#0x1
0a60b6  jmpr cc_NE,0x0a60c0
0a60b8  movb RL2,#0x0
0a60ba  bmov r2.0x0,0xfd32.0x3
0a60be  jmpr cc_UC,0x0a60c2
0a60c0  LAB_0a60c0: movb RL2,#0x1
0a60c2  LAB_0a60c2: cmpb RL2,#0x0
0a60c4  bmovn 0xff10.0x6,0xff10.0x3
0a60c8  bmov 0xfd3e.0x7,0xff10.0x6
0a60cc  cmpb RL2,#0x0
0a60ce  bmovn 0xff10.0x6,0xff10.0x3
0a60d2  bmovn 0xfdfc.0x1,0xff10.0x6
0a60d6  cmpb RL2,#0x0
0a60d8  bmovn 0xff10.0x6,0xff10.0x3
0a60dc  bcmp 0xfd3e.0x7,0xff10.0x6
0a60e0  jmpr cc_NN,0x0a60e6
0a60e2  bset 0xfd94.0x7
0a60e4  bclr 0xfdfe.0xb
0a60e6  LAB_0a60e6: cmp r12,#0x0
0a60e8  jmpa cc_EQ,0x0a6168
0a60ec  movb RL3,0x3a59
0a60f0  cmpb RL3,#0x1
0a60f2  jmpa cc_NE,0x0a6168
0a60f6  movbz r13,0xc7d0
0a60fa  movb RL1,0xc7d0
0a60fe  movb RL2,0xc7d5
0a6102  cplb RL2
0a6104  cmpb RL1,RL2
0a6106  jmpr cc_EQ,0x0a610c
0a6108  bset 0xfd94.0x7
0a610a  bclr 0xfdfe.0xb
0a610c  LAB_0a610c: movb RL2,0xc7d1
0a6110  movb RL1,0xc7d1
0a6114  movb RL3,0xc7d6
0a6118  cplb RL3
0a611a  cmpb RL1,RL3
0a611c  jmpr cc_EQ,0x0a6122
0a611e  bset 0xfd94.0x7
0a6120  bclr 0xfdfe.0xb
0a6122  LAB_0a6122: movb RL1,0xc78b
0a6126  cmpb RL2,RL1
0a6128  jmpr cc_EQ,0x0a6132
0a612a  movbz r13,0x3a41
0a612e  movb RL2,RL1
0a6130  jmpr cc_UC,0x0a6138
0a6132  LAB_0a6132: cmp r13,#0x0
0a6134  jmpr cc_EQ,0x0a6138
0a6136  sub r13,#0x1
0a6138  LAB_0a6138: mov r3,r13
0a613a  movb 0xc7d0,RL3
0a613e  mov r3,r13
0a6140  cplb RL3
0a6142  movb 0xc7d5,RL3
0a6146  mov r4,r13
0a6148  cmpb RL4,0xc7d0
0a614c  jmpr cc_EQ,0x0a6152
0a614e  bset 0xfd94.0x7
0a6150  bclr 0xfdfe.0xb
0a6152  LAB_0a6152: movb 0xc7d1,RL2
0a6156  movb RL3,RL2
0a6158  cplb RL3
0a615a  movb 0xc7d6,RL3
0a615e  cmpb RL2,0xc7d1
0a6162  jmpr cc_EQ,0x0a6168
0a6164  bset 0xfd94.0x7
0a6166  bclr 0xfdfe.0xb
0a6168  LAB_0a6168: cmp r12,#0x0
0a616a  jmpr cc_EQ,0x0a61b0
0a616c  movb RL3,0x3a59
0a6170  cmpb RL3,#0x1
0a6172  jmpr cc_NE,0x0a61b0
0a6174  movb RL2,#0x0
0a6176  bmov r2.0x0,0xfd3e.0x7
0a617a  bmovn 0xff10.0x6,0xfdfc.0x1
0a617e  bcmp 0xfd3e.0x7,0xff10.0x6
0a6182  jmpr cc_NN,0x0a6188
0a6184  bset 0xfd94.0x7
0a6186  bclr 0xfdfe.0xb
0a6188  LAB_0a6188: mov r3,r2
0a618a  movb RL2,RL1
0a618c  movb RL1,#0x0
0a618e  bmov r1.0x0,0xfd32.0x5
0a6192  addb RL2,RL1
0a6194  movb RL1,#0x0
0a6196  bmov r1.0x0,0xfd32.0x0
0a619a  addb RL2,RL1
0a619c  addb RL2,RL3
0a619e  movb RL1,#0x0
0a61a0  bmov r1.0x0,0xfd32.0x1
0a61a4  addb RL2,RL1
0a61a6  movb RL1,#0x0
0a61a8  bmov r1.0x0,0xfd32.0x6
0a61ac  addb RL2,RL1
0a61ae  andb RL2,#0x1
0a61b0  LAB_0a61b0: mov r12,#0x0
0a61b2  bmov r12.0x0,0xfd3e.0x8
0a61b6  bmovn 0xff10.0x6,0xfdfc.0x4
0a61ba  bcmp 0xfd3e.0x8,0xff10.0x6
0a61be  jmpr cc_NN,0x0a61c4
0a61c0  bset 0xfd94.0x7
0a61c2  bclr 0xfdfe.0xb
0a61c4  LAB_0a61c4: mov r13,#0x0
0a61c6  bmov r13.0x0,0xfd3e.0x7
0a61ca  bmovn 0xff10.0x6,0xfdfc.0x1
0a61ce  bcmp 0xfd3e.0x7,0xff10.0x6
0a61d2  jmpr cc_NN,0x0a61d8
0a61d4  bset 0xfd94.0x7
0a61d6  bclr 0xfdfe.0xb
0a61d8  LAB_0a61d8: movb RL1,0xc7cf
0a61dc  movb RL3,0xc7cf
0a61e0  movb RL4,0xc7d4
0a61e4  cplb RL4
0a61e6  cmpb RL3,RL4
0a61e8  jmpr cc_EQ,0x0a61ee
0a61ea  bset 0xfd94.0x7
0a61ec  bclr 0xfdfe.0xb
0a61ee  LAB_0a61ee: cmp r13,#0x0
0a61f0  jmpr cc_EQ,0x0a6200
0a61f2  cmpb RL1,0x3a3d
0a61f6  jmpr cc_NC,0x0a61fc
0a61f8  addb RL1,#0x1
0a61fa  jmpr cc_UC,0x0a6204
0a61fc  LAB_0a61fc: mov r12,#0x1
0a61fe  jmpr cc_UC,0x0a6204
0a6200  LAB_0a6200: movb RL1,#0x0
0a6202  mov r12,#0x0
0a6204  LAB_0a6204: cmp r12,#0x0
0a6206  bmovn 0xff10.0x6,0xff10.0x3
0a620a  bmov 0xfd3e.0x8,0xff10.0x6
0a620e  cmp r12,#0x0
0a6210  bmovn 0xff10.0x6,0xff10.0x3
0a6214  bmovn 0xfdfc.0x4,0xff10.0x6
0a6218  cmp r12,#0x0
0a621a  bmovn 0xff10.0x6,0xff10.0x3
0a621e  bcmp 0xfd3e.0x8,0xff10.0x6
0a6222  jmpr cc_NN,0x0a6228
0a6224  bset 0xfd94.0x7
0a6226  bclr 0xfdfe.0xb
0a6228  LAB_0a6228: movb 0xc7cf,RL1
0a622c  movb RL3,RL1
0a622e  cplb RL3
0a6230  movb 0xc7d4,RL3
0a6234  cmpb RL1,0xc7cf
0a6238  jmpr cc_EQ,0x0a623e
0a623a  bset 0xfd94.0x7
0a623c  bclr 0xfdfe.0xb
0a623e  LAB_0a623e: jb 0xfd5c.0x6,0x0a6246
0a6242  jmpa cc_UC,0x0a63f2
0a6246  LAB_0a6246: mov r12,0xd18e
0a624a  shr r12,#0x8
0a624c  mov r1,r12
0a624e  movb 0xc7cc,RL1
0a6252  movb RL3,RL1
0a6254  cplb RL3
0a6256  movb 0xc7d2,RL3
0a625a  cmpb RL1,0xc7cc
0a625e  jmpr cc_EQ,0x0a6264
0a6260  bset 0xfd94.0x7
0a6262  bclr 0xfdfe.0xb
0a6264  LAB_0a6264: mov r12,#0x0
0a6266  bmov r12.0x0,0xfd3c.0xe
0a626a  mov r13,#0x0
0a626c  bmov r13.0x0,0xfd3e.0x6
0a6270  bmovn 0xff10.0x6,0xfdfc.0x3
0a6274  bcmp 0xfd3e.0x6,0xff10.0x6
0a6278  jmpr cc_NN,0x0a627e
0a627a  bset 0xfd94.0x7
0a627c  bclr 0xfdfe.0xb
0a627e  LAB_0a627e: movb RL1,#0x0
0a6280  bmov r1.0x0,0xfd3e.0x7
0a6284  bmovn 0xff10.0x6,0xfdfc.0x1
0a6288  bcmp 0xfd3e.0x7,0xff10.0x6
0a628c  jmpr cc_NN,0x0a6292
0a628e  bset 0xfd94.0x7
0a6290  bclr 0xfdfe.0xb
0a6292  LAB_0a6292: cmp r12,#0x0
0a6294  jmpr cc_EQ,0x0a62a6
0a6296  cmpb RL1,#0x0
0a6298  jmpr cc_NE,0x0a62a6
0a629a  bset 0xfd3e.0x5
0a629c  bclr 0xfdfc.0x2
0a629e  jb 0xfd3e.0x5,0x0a62a6
0a62a2  bset 0xfd94.0x7
0a62a4  bclr 0xfdfe.0xb
0a62a6  LAB_0a62a6: movb RL1,#0x0
0a62a8  bmov r1.0x0,0xfd3e.0x8
0a62ac  bmovn 0xff10.0x6,0xfdfc.0x4
0a62b0  bcmp 0xfd3e.0x8,0xff10.0x6
0a62b4  jmpr cc_NN,0x0a62ba
0a62b6  bset 0xfd94.0x7
0a62b8  bclr 0xfdfe.0xb
0a62ba  LAB_0a62ba: cmpb RL1,#0x0
0a62bc  jmpr cc_NE,0x0a62c6
0a62be  cmp r13,#0x0
0a62c0  jmpr cc_NE,0x0a62c6
0a62c2  cmp r12,#0x0
0a62c4  jmpr cc_NE,0x0a62d2
0a62c6  LAB_0a62c6: bclr 0xfd3e.0x5
0a62c8  bset 0xfdfc.0x2
0a62ca  jnb 0xfd3e.0x5,0x0a62d2
0a62ce  bset 0xfd94.0x7
0a62d0  bclr 0xfdfe.0xb
0a62d2  LAB_0a62d2: cmp r12,#0x0
0a62d4  jmpa cc_EQ,0x0a6382
0a62d8  cmp r13,#0x0
0a62da  jmpa cc_NE,0x0a63c6
0a62de  movb RL1,0x3a3e
0a62e2  movb 0xc7cd,RL1
0a62e6  cplb RL1
0a62e8  movb 0xc7d3,RL1
0a62ec  movb RL3,0xc7cd
0a62f0  cmpb RL3,0x3a3e
0a62f4  jmpr cc_EQ,0x0a62fa
0a62f6  bset 0xfd94.0x7
0a62f8  bclr 0xfdfe.0xb
0a62fa  LAB_0a62fa: mov r12,#0x0
0a62fc  bmov r12.0x0,0xfd3e.0x5
0a6300  bmovn 0xff10.0x6,0xfdfc.0x2
0a6304  bcmp 0xfd3e.0x5,0xff10.0x6
0a6308  jmpr cc_NN,0x0a630e
0a630a  bset 0xfd94.0x7
0a630c  bclr 0xfdfe.0xb
0a630e  LAB_0a630e: movb RL1,0xd1ad
0a6312  cmpb RL1,0x3a58
0a6316  jmpr cc_C,0x0a6352
0a6318  jb 0xfd5c.0x8,0x0a6352
0a631c  cmp r12,#0x0
0a631e  jmpr cc_EQ,0x0a6352
0a6320  movb RL3,0x3a59
0a6324  cmpb RL3,#0x1
0a6326  jmpr cc_NE,0x0a6374
0a6328  movb RL1,0xc7d0
0a632c  movb RL4,0xc7d0
0a6330  movb RL5,0xc7d5
0a6334  cplb RL5
0a6336  cmpb RL4,RL5
0a6338  jmpr cc_EQ,0x0a633e
0a633a  bset 0xfd94.0x7
0a633c  bclr 0xfdfe.0xb
0a633e  LAB_0a633e: cmpb RL1,#0x0
0a6340  jmpr cc_EQ,0x0a6352
0a6342  cmpb RL2,#0x1
0a6344  jmpr cc_EQ,0x0a6352
0a6346  jb 0xfd34.0x2,0x0a6352
0a634a  jb 0xfda8.0x5,0x0a6352
0a634e  jnb 0xfda8.0xa,0x0a6374
0a6352  LAB_0a6352: mov r12,#0xc7ce
0a6356  mov r13,#0xc7d7
0a635a  movbz r14,0x3a04
0a635e  movbz r15,0x3a13
0a6362  calls 0x0a4f16
0a6366  jnb 0xff10.0x6,0x0a63c6
0a636a  bset 0xfd3e.0x6
0a636c  bclr 0xfdfc.0x3
0a636e  jb 0xfd3e.0x6,0x0a63c6
0a6372  jmpr cc_UC,0x0a63c2
0a6374  LAB_0a6374: mov r12,#0xc7ce
0a6378  mov r13,#0xc7d7
0a637c  calls 0x0a4f50
0a6380  jmpr cc_UC,0x0a63c6
0a6382  LAB_0a6382: movb RL1,0xc7cd
0a6386  movb RL2,0xc7cd
0a638a  movb RL3,0xc7d3
0a638e  cplb RL3
0a6390  cmpb RL2,RL3
0a6392  jmpr cc_EQ,0x0a6398
0a6394  bset 0xfd94.0x7
0a6396  bclr 0xfdfe.0xb
0a6398  LAB_0a6398: cmpb RL1,#0x0
0a639a  jmpr cc_EQ,0x0a63b2
0a639c  subb RL1,#0x1
0a639e  movb 0xc7cd,RL1
0a63a2  movb RL2,RL1
0a63a4  cplb RL2
0a63a6  movb 0xc7d3,RL2
0a63aa  cmpb RL1,0xc7cd
0a63ae  jmpr cc_EQ,0x0a63c6
0a63b0  jmpr cc_UC,0x0a63c2
0a63b2  LAB_0a63b2: movb 0xc7cc,0xff1c
0a63b6  movb 0xc7d2,0xff1e
0a63ba  movb RL1,0xc7cc
0a63be  cmpb RL1,#0x0
0a63c0  jmpr cc_EQ,0x0a63c6
0a63c2  LAB_0a63c2: bset 0xfd94.0x7
0a63c4  bclr 0xfdfe.0xb
0a63c6  LAB_0a63c6: mov r13,#0x0
0a63c8  bmov r13.0x0,0xfd3e.0x6
0a63cc  bmovn 0xff10.0x6,0xfdfc.0x3
0a63d0  bcmp 0xfd3e.0x6,0xff10.0x6
0a63d4  jmpr cc_NN,0x0a63da
0a63d6  bset 0xfd94.0x7
0a63d8  bclr 0xfdfe.0xb
0a63da  LAB_0a63da: cmp r13,#0x0
0a63dc  jmpr cc_EQ,0x0a63f2
0a63de  movb 0xc7cc,0xff1c
0a63e2  movb 0xc7d2,0xff1e
0a63e6  movb RL1,0xc7cc
0a63ea  cmpb RL1,#0x0
0a63ec  jmpr cc_EQ,0x0a63f2
0a63ee  bset 0xfd94.0x7
0a63f0  bclr 0xfdfe.0xb
0a63f2  LAB_0a63f2: movbz r1,0xcf07
0a63f6  shr r1,#0x2
0a63f8  movb 0xcf07,RL1
0a63fc  rets
*/
