// mon_pedal_check @ 0a560c  (462 bytes)

/* WARNING: Removing unreachable block (ram,0x0a5740) */
/* WARNING: Removing unreachable block (ram,0x0a57c4) */
/* slot 1 (40 ms): APP1 (0xF9BC-0x73A6A)*0x73A53>>8 -> 0xC1EF, APP2 (0xF9BA-0x73A6C)*0x73A54>>7 ->
   0xC1F0; |APP1-APP2| > 0x7E8E7(min) above 0x73A31 (96 rpm) debounced 0x73A09/0x73A18 (1/12) or
   main pedal faults 0xFDA4.9-.11/0xFD5C.9/.10 -> 0xFD28.9 (sub-code 4); degraded pedal clamped to
   0x73A3C (172 = 67%) or 0 on brake 0xFD5C.8 */

void mon_pedal_check(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  byte bVar7;
  ushort uVar8;
  
  v_mon_flow_cnt1 = v_mon_flow_cnt1 + '\x05';
  uVar8 = (v_mon_faults_c & 0x400) >> 10;
  bVar6 = (byte)(v_mon_faults_c >> 8);
  if ((bool)((bVar6 & 4) >> 2 ^ ((byte)(v_mon_faults_cpl >> 8) & 8) >> 3 ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_pedal != (byte)~DAT_00c1ec) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar4 = (v_mon_faults_cpl & 0x400) >> 10 ^ 1;
  PSW = PSW & 0xffbf | uVar4 << 6;
  if ((bool)((bVar6 & 2) >> 1 ^ (byte)uVar4)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x10) == 0) goto LAB_0a57c8;
  uVar3 = lib_sub_sat_u16(DAT_00f9bc & 0x3ff,c_mon_app1_offset);
  uVar4 = lib_mul_u16_u8_shr8(uVar3,c_mon_app1_gain);
  if (0xfe < uVar4) {
    uVar4 = 0xff;
  }
  bVar6 = (byte)uVar4;
  v_mon_app1 = bVar6;
  uVar3 = lib_sub_sat_u16(DAT_00f9ba & 0x3ff,c_mon_app2_offset);
  uVar5 = lib_mul_u16_u8_shr7_sat(uVar3,c_mon_app2_gain);
  if (0xfe < uVar5) {
    uVar5 = 0xff;
  }
  bVar7 = (byte)uVar5;
  v_mon_app2 = bVar7;
  if (c_mon_pedal_rpm_min <= v_mon_rpm) {
    if ((((DAT_00fda4 & 0x400) != 0) ||
        (bVar1 = (byte)(DAT_00fda4 >> 8), (bool)((bVar1 & 2) >> 1 | (bVar1 & 8) >> 3))) ||
       (bVar1 = (byte)(v_mon_enable >> 8), (bool)((bVar1 & 2) >> 1 | (bVar1 & 4) >> 2))) {
      uVar8 = 1;
    }
    else {
      if (uVar4 < uVar5) {
        lib_axis_set_a_u8((short)&ax_mon_pedal_tol,0x1c,uVar4);
      }
      else {
        lib_axis_set_a_u8((short)&ax_mon_pedal_tol,0x1c,uVar5);
      }
      bVar1 = lib_absdiff_u8(uVar4,uVar5);
      bVar2 = lib_split1d_u8(0x28e7,0x1f);
      if (bVar2 < bVar1) {
        mon_cnt_inc(0xc1ed,0xc1ee,c_mon_pedal_step,c_mon_pedal_limit);
        uVar8 = uVar8 | (PSW & 0x40) >> 6;
      }
      else {
        mon_cnt_dec(0xc1ed,0xc1ee);
      }
      if (uVar8 != 0) {
        v_mon_faults_c = v_mon_faults_c | 0x200;
        v_mon_faults_cpl = v_mon_faults_cpl & 0xfbff;
      }
    }
  }
  if (uVar8 != 0) {
    if ((v_mon_enable & 0x100) == 0) {
      bVar1 = (byte)(DAT_00fda4 >> 8);
      bVar2 = (byte)(v_mon_enable >> 8);
      if ((bool)((bVar1 & 8) >> 3 | (bVar2 & 4) >> 2)) {
        if ((bool)((bVar1 & 2 | bVar2 & 2) >> 1)) goto LAB_0a575c;
      }
      else if (((bool)((bVar1 & 2 | bVar2 & 2) >> 1)) || (uVar5 <= uVar4)) {
        if (c_mon_pedal_limp_max <= bVar7) {
          uVar5 = (ushort)c_mon_pedal_limp_max;
        }
        uVar4 = uVar5 & 0xff;
        goto LAB_0a578e;
      }
      if (c_mon_pedal_limp_max <= bVar6) {
        bVar6 = c_mon_pedal_limp_max;
      }
      uVar4 = (ushort)bVar6;
    }
    else {
LAB_0a575c:
      uVar4 = 0;
    }
  }
LAB_0a578e:
  v_mon_faults_c = v_mon_faults_c & 0xfbff | ((PSW & 8) >> 3 ^ 1) << 10;
  v_mon_faults_cpl = v_mon_faults_cpl & 0xf7ff | ((PSW & 8) >> 3) << 0xb;
  uVar8 = (PSW & 8) >> 3 ^ 1;
  PSW = PSW & 0xffbf | uVar8 << 6;
  if ((bool)(((byte)(v_mon_faults_c >> 8) & 4) >> 2 ^ (byte)uVar8)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  v_mon_pedal = (byte)uVar4;
  DAT_00c1ec = ~v_mon_pedal;
LAB_0a57c8:
  v_mon_flow_cnt1 = v_mon_flow_cnt1 << 1;
  return;
}


/* ---- disassembly ----
0a560c  mov [-r0],r9
0a560e  mov [-r0],r8
0a5610  mov [-r0],r6
0a5612  movb RL1,#0x5
0a5614  addb 0xcf06,RL1
0a5618  mov r9,#0x0
0a561a  caseD_55: bmov r9.0x0,0xfd28.0xa
0a561e  bmovn 0xff10.0x6,0xfdfa.0xb
0a5622  bcmp 0xfd28.0xa,0xff10.0x6
0a5626  jmpr cc_NN,0x0a562c
0a5628  bset 0xfd94.0x7
0a562a  bclr 0xfdfe.0xb
0a562c  LAB_0a562c: movb RL6,0xc1eb
0a5630  movb RL1,0xc1ec
0a5634  cplb RL1
0a5636  cmpb RL6,RL1
0a5638  jmpr cc_EQ,0x0a563e
0a563a  bset 0xfd94.0x7
0a563c  bclr 0xfdfe.0xb
0a563e  LAB_0a563e: bmovn 0xff10.0x6,0xfdfa.0xa
0a5642  bcmp 0xfd28.0x9,0xff10.0x6
0a5646  jmpr cc_NN,0x0a564c
0a5648  bset 0xfd94.0x7
0a564a  bclr 0xfdfe.0xb
0a564c  LAB_0a564c: jb 0xfd5c.0x4,0x0a5654
0a5650  jmpa cc_UC,0x0a57c8
0a5654  LAB_0a5654: mov r12,0xf9bc
0a5658  and r12,#0x3ff
0a565c  mov r13,0x3a6a
0a5660  calls 0x0a4eb2
0a5664  mov r12,r4
0a5666  movbz r13,0x3a53
0a566a  calls 0x0a4b1a
0a566e  mov r8,r4
0a5670  cmp r8,#0xff
0a5674  jmpr cc_C,0x0a567a
0a5676  mov r8,#0xff
0a567a  LAB_0a567a: mov r6,r8
0a567c  movb 0xc1ef,RL6
0a5680  mov r12,0xf9ba
0a5684  and r12,#0x3ff
0a5688  mov r13,0x3a6c
0a568c  calls 0x0a4eb2
0a5690  mov r12,r4
0a5692  movbz r13,0x3a54
0a5696  calls 0x0a4b2a
0a569a  mov r6,r4
0a569c  cmp r6,#0xff
0a56a0  jmpr cc_C,0x0a56a6
0a56a2  mov r6,#0xff
0a56a6  LAB_0a56a6: movb 0xc1f0,RL6
0a56aa  movb RL1,0xc1e6
0a56ae  cmpb RL1,0x3a31
0a56b2  jmpa cc_C,0x0a5744
0a56b6  jb 0xfda4.0xa,0x0a56c6
0a56ba  bcmp 0xfda4.0x9,0xfda4.0xb
0a56be  jmpr cc_V,0x0a56c6
0a56c0  bcmp 0xfd5c.0x9,0xfd5c.0xa
0a56c4  jmpr cc_NV,0x0a56cc
0a56c6  LAB_0a56c6: mov r9,#0x1
0a56c8  jmpa cc_UC,0x0a5744
0a56cc  LAB_0a56cc: cmp r8,r6
0a56ce  jmpr cc_NC,0x0a56e0
0a56d0  mov r12,#0x3ab6
0a56d4  mov r13,#0x1c
0a56d8  mov r14,r8
0a56da  calls 0x0a3002
0a56de  jmpr cc_UC,0x0a56ee
0a56e0  LAB_0a56e0: mov r12,#0x3ab6
0a56e4  mov r13,#0x1c
0a56e8  mov r14,r6
0a56ea  calls 0x0a3002
0a56ee  LAB_0a56ee: mov r12,r8
0a56f0  mov r13,r6
0a56f2  calls 0x0a4e82
0a56f6  mov [-r0],r4
0a56f8  mov r12,#0x28e7
0a56fc  mov r13,#0x1f
0a5700  calls 0x0a3168
0a5704  mov r1,[r0+]
0a5706  cmpb RL1,RL4
0a5708  jmpr cc_ULE,0x0a5728
0a570a  mov r12,#0xc1ed
0a570e  mov r13,#0xc1ee
0a5712  movbz r14,0x3a09
0a5716  movbz r15,0x3a18
0a571a  calls 0x0a4f16
0a571e  mov r12,#0x0
0a5720  bmov r12.0x0,0xff10.0x6
0a5724  or r9,r12
0a5726  jmpr cc_UC,0x0a5734
0a5728  LAB_0a5728: mov r12,#0xc1ed
0a572c  mov r13,#0xc1ee
0a5730  calls 0x0a4f50
0a5734  LAB_0a5734: cmp r9,#0x0
0a5736  jmpr cc_EQ,0x0a5744
0a5738  bset 0xfd28.0x9
0a573a  bclr 0xfdfa.0xa
0a573c  jb 0xfd28.0x9,0x0a5744
0a5740  bset 0xfd94.0x7
0a5742  bclr 0xfdfe.0xb
0a5744  LAB_0a5744: cmp r9,#0x0
0a5746  jmpr cc_NE,0x0a574c
0a5748  mov r6,r8
0a574a  jmpr cc_UC,0x0a578e
0a574c  LAB_0a574c: jb 0xfd5c.0x8,0x0a575c
0a5750  bcmp 0xfda4.0xb,0xfd5c.0xa
0a5754  jmpr cc_NV,0x0a5760
0a5756  bcmp 0xfda4.0x9,0xfd5c.0x9
0a575a  jmpr cc_NV,0x0a576a
0a575c  LAB_0a575c: movb RL6,#0x0
0a575e  jmpr cc_UC,0x0a578e
0a5760  LAB_0a5760: bcmp 0xfda4.0x9,0xfd5c.0x9
0a5764  jmpr cc_V,0x0a577e
0a5766  cmp r8,r6
0a5768  jmpr cc_NC,0x0a577e
0a576a  LAB_0a576a: mov r1,r8
0a576c  cmpb RL1,0x3a3c
0a5770  jmpr cc_NC,0x0a5776
0a5772  mov r1,r8
0a5774  jmpr cc_UC,0x0a577a
0a5776  LAB_0a5776: movb RL1,0x3a3c
0a577a  LAB_0a577a: movb RL6,RL1
0a577c  jmpr cc_UC,0x0a578e
0a577e  LAB_0a577e: cmpb RL6,0x3a3c
0a5782  jmpr cc_NC,0x0a5786
0a5784  jmpr cc_UC,0x0a578a
0a5786  LAB_0a5786: movb RL6,0x3a3c
0a578a  LAB_0a578a: mov r1,r6
0a578c  movb RL6,RL1
0a578e  LAB_0a578e: cmp r9,#0x0
0a5790  bmovn 0xff10.0x6,0xff10.0x3
0a5794  bmov 0xfd28.0xa,0xff10.0x6
0a5798  cmp r9,#0x0
0a579a  bmovn 0xff10.0x6,0xff10.0x3
0a579e  bmovn 0xfdfa.0xb,0xff10.0x6
0a57a2  cmp r9,#0x0
0a57a4  bmovn 0xff10.0x6,0xff10.0x3
0a57a8  bcmp 0xfd28.0xa,0xff10.0x6
0a57ac  jmpr cc_NN,0x0a57b2
0a57ae  bset 0xfd94.0x7
0a57b0  bclr 0xfdfe.0xb
0a57b2  LAB_0a57b2: movb 0xc1eb,RL6
0a57b6  movb RL1,RL6
0a57b8  cplb RL1
0a57ba  movb 0xc1ec,RL1
0a57be  cmpb RL6,0xc1eb
0a57c2  jmpr cc_EQ,0x0a57c8
0a57c4  bset 0xfd94.0x7
0a57c6  bclr 0xfdfe.0xb
0a57c8  LAB_0a57c8: movbz r6,0xcf06
0a57cc  shl r6,#0x1
0a57ce  movb 0xcf06,RL6
0a57d2  mov r6,[r0+]
0a57d4  mov r8,[r0+]
0a57d6  mov r9,[r0+]
0a57d8  rets
*/
