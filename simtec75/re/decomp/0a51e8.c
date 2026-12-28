// mon_load_plaus_check @ 0a51e8  (598 bytes)

/* WARNING: Removing unreachable block (ram,0x0a5400) */
/* WARNING: Removing unreachable block (ram,0x0a532c) */
/* WARNING: Removing unreachable block (ram,0x0a53dc) */
/* WARNING: Removing unreachable block (ram,0x0a5416) */
/* WARNING: Removing unreachable block (ram,0x0a5428) */
/* slot 1 (40 ms): TPS1/TPS2 -> 0xC1C0/0xC1C1; |TPS1-TPS2| > 0x73A56 (22) above mon rpm 0x73A3A (832
   rpm) -> fault 0xFD22.5 (sub-code 5); min-load model 0x7E8A0(rpm,thr) * density 0x9099E(IAT,baro)
   PT1 rise k=0x73A64; main load 0xD6DF < model - 0x7E8E0 (50) above 0x73A30 (960 rpm) -> fault
   0xFD22.4 (sub-code 6) */

void mon_load_plaus_check(void)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  
  v_mon_flow_cnt1 = v_mon_flow_cnt1 + '\a';
  if ((bool)((byte)((v_mon_faults_b & 0x10) >> 4) ^ (byte)((v_mon_faults_cpl & 0x40) >> 6) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_load_model_f != ~DAT_00cc72) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_load_main != (byte)~DAT_00c1c6) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar5 = (v_mon_faults_cpl & 0x80) >> 7 ^ 1;
  PSW = PSW & 0xffbf | uVar5 << 6;
  if ((bool)((byte)((v_mon_faults_b & 0x20) >> 5) ^ (byte)uVar5)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) == 0) {
    v_mon_load_model_f = 0;
    DAT_00cc72 = 0xffff;
    goto LAB_0a542c;
  }
  uVar5 = lib_sub_sat_u16(DAT_00f9c0 & 0x3ff,v_thr_zero_tps1);
  uVar5 = uVar5 >> 2;
  v_mon_tps1 = (byte)uVar5;
  uVar6 = lib_sub_sat_u16(v_thr_zero_tps2,DAT_00f9be & 0x3ff);
  uVar6 = uVar6 >> 2;
  v_mon_tps2 = (byte)uVar6;
  if ((DAT_00fda4 & 0x2000) == 0) {
    if ((DAT_00fda4 & 0x1000) != 0) {
      lib_axis_set_b_u8((short)&ax_mon_load_model_thr,0x1c,uVar6 & 0xff);
      goto LAB_0a52aa;
    }
    lib_axis_set_b_u8((short)&ax_mon_load_model_thr,0x1c,((byte)uVar5 >> 1) + (v_mon_tps2 >> 1));
    bVar1 = true;
  }
  else {
    if ((DAT_00fda4 & 0x1000) == 0) {
      lib_axis_set_b_u8((short)&ax_mon_load_model_thr,0x1c,uVar5 & 0xff);
    }
    else {
      lib_axis_set_b_u8((short)&ax_mon_load_model_thr,0x1c,c_mon_tps_subst);
    }
LAB_0a52aa:
    bVar1 = false;
  }
  lib_axis_set_a_u8((short)&ax_mon_load_model_rpm,0x1c,v_mon_rpm);
  v_mon_load_model = lib_split2d_u8(0x28a0,0x1f);
  uVar7 = (ushort)v_mon_load_model;
  bVar2 = lib_absdiff_u8(uVar5 & 0xff,uVar6 & 0xff);
  if ((((c_mon_tps_diff_tol < bVar2) && (c_mon_tps_diff_rpm_min < v_mon_rpm)) && (bVar1)) &&
     ((v_tps_start_flags & 0x200) == 0)) {
    mon_cnt_inc(0xc1c5,0xc1c8,c_mon_tps_step,c_mon_tps_limit);
    if ((PSW & 0x40) != 0) {
      v_mon_faults_b = v_mon_faults_b | 0x20;
      v_mon_faults_cpl = v_mon_faults_cpl & 0xff7f;
    }
  }
  else {
    mon_cnt_dec(0xc1c5,0xc1c8);
  }
  bVar2 = v_air_charge_pred._1_1_;
  uVar5 = v_mon_load_model_f;
  if (v_mon_load_model_f != ~DAT_00cc72) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar3 = lib_map2d_u8_x8y16(0x899e,v_iat,v_air_p_amb);
  uVar7 = lib_mul_u16_u8_shr7_sat(uVar7 << 8,uVar3);
  uVar6 = uVar7;
  if (uVar5 < uVar7) {
    uVar6 = lib_lerp_u16(uVar5,uVar7,c_mon_load_model_k);
  }
  lib_axis_set_a_u8((short)&ax_mon_load_tol,0x1c,uVar7 >> 8);
  if (c_mon_load_rpm_min < v_mon_rpm) {
    uVar3 = lib_split1d_u8(0x28e0,0x1f);
    bVar4 = lib_sub_sat_u8(uVar6 >> 8,uVar3);
    if (bVar4 <= bVar2) goto LAB_0a53e2;
    mon_cnt_inc(0xc1c4,0xc1c7,c_mon_load_step,c_mon_load_limit);
    if ((PSW & 0x40) != 0) {
      v_mon_faults_b = v_mon_faults_b | 0x10;
      v_mon_faults_cpl = v_mon_faults_cpl & 0xffbf;
    }
  }
  else {
LAB_0a53e2:
    mon_cnt_dec(0xc1c4,0xc1c7);
  }
  v_mon_load_main = bVar2;
  DAT_00c1c6 = ~bVar2;
  DAT_00cc72 = ~uVar6;
  v_mon_load_model_f = uVar6;
LAB_0a542c:
  v_mon_flow_cnt1 = v_mon_flow_cnt1 * '\x02';
  return;
}


/* ---- disassembly ----
0a51e8  mov [-r0],r9
0a51ea  mov [-r0],r8
0a51ec  mov [-r0],r7
0a51ee  mov [-r0],r6
0a51f0  movb RL1,#0x7
0a51f2  addb 0xcf06,RL1
0a51f6  bmovn 0xff10.0x6,0xfdfa.0x6
0a51fa  bcmp 0xfd22.0x4,0xff10.0x6
0a51fe  jmpr cc_NN,0x0a5204
0a5200  bset 0xfd94.0x7
0a5202  bclr 0xfdfe.0xb
0a5204  LAB_0a5204: mov r8,0xcc70
0a5208  mov r9,0xcc72
0a520c  cpl r9
0a520e  cmp r8,r9
0a5210  jmpr cc_EQ,0x0a5216
0a5212  bset 0xfd94.0x7
0a5214  bclr 0xfdfe.0xb
0a5216  LAB_0a5216: movb RL6,0xc1c2
0a521a  movb RL7,0xc1c6
0a521e  cplb RL7
0a5220  cmpb RL6,RL7
0a5222  jmpr cc_EQ,0x0a5228
0a5224  bset 0xfd94.0x7
0a5226  bclr 0xfdfe.0xb
0a5228  LAB_0a5228: bmovn 0xff10.0x6,0xfdfa.0x7
0a522c  bcmp 0xfd22.0x5,0xff10.0x6
0a5230  jmpr cc_NN,0x0a5236
0a5232  bset 0xfd94.0x7
0a5234  bclr 0xfdfe.0xb
0a5236  LAB_0a5236: jb 0xfd5c.0x6,0x0a523e
0a523a  jmpa cc_UC,0x0a5418
0a523e  LAB_0a523e: mov r12,0xf9c0
0a5242  and r12,#0x3ff
0a5246  mov r13,0xe494
0a524a  calls 0x0a4eb2
0a524e  shr r4,#0x2
0a5250  movb RL7,RL4
0a5252  movb 0xc1c0,RL7
0a5256  mov r12,0xe496
0a525a  mov r13,0xf9be
0a525e  and r13,#0x3ff
0a5262  calls 0x0a4eb2
0a5266  shr r4,#0x2
0a5268  movb RL6,RL4
0a526a  movb 0xc1c1,RL6
0a526e  jnb 0xfda4.0xd,0x0a5298
0a5272  jnb 0xfda4.0xc,0x0a5288
0a5276  mov r12,#0x3aad
0a527a  mov r13,#0x1c
0a527e  movbz r14,0x3a55
0a5282  calls 0x0a3058
0a5286  jmpr cc_UC,0x0a52aa
0a5288  LAB_0a5288: mov r12,#0x3aad
0a528c  mov r13,#0x1c
0a5290  movbz r14,RL7
0a5292  calls 0x0a3058
0a5296  jmpr cc_UC,0x0a52aa
0a5298  LAB_0a5298: jnb 0xfda4.0xc,0x0a52ae
0a529c  mov r12,#0x3aad
0a52a0  mov r13,#0x1c
0a52a4  movbz r14,RL6
0a52a6  calls 0x0a3058
0a52aa  LAB_0a52aa: mov r9,#0x0
0a52ac  jmpr cc_UC,0x0a52c8
0a52ae  LAB_0a52ae: mov r12,#0x3aad
0a52b2  mov r13,#0x1c
0a52b6  movbz r1,RL7
0a52b8  shr r1,#0x1
0a52ba  movbz r2,RL6
0a52bc  shr r2,#0x1
0a52be  addb RL1,RL2
0a52c0  movbz r14,RL1
0a52c2  calls 0x0a3058
0a52c6  mov r9,#0x1
0a52c8  LAB_0a52c8: mov r12,#0x3aa4
0a52cc  mov r13,#0x1c
0a52d0  movbz r14,0xc1e6
0a52d4  calls 0x0a3002
0a52d8  mov r12,#0x28a0
0a52dc  mov r13,#0x1f
0a52e0  calls 0x0a31d8
0a52e4  movb 0xc1c3,RL4
0a52e8  movbz r8,RL4
0a52ea  shl r8,#0x8
0a52ec  movbz r12,RL7
0a52ee  movbz r13,RL6
0a52f0  calls 0x0a4e82
0a52f4  cmpb RL4,0x3a56
0a52f8  jmpr cc_ULE,0x0a5332
0a52fa  movb RL6,0xc1e6
0a52fe  cmpb RL6,0x3a3a
0a5302  jmpr cc_ULE,0x0a5332
0a5304  cmp r9,#0x0
0a5306  jmpr cc_EQ,0x0a5332
0a5308  jb 0xfd6a.0x9,0x0a5332
0a530c  mov r12,#0xc1c5
0a5310  mov r13,#0xc1c8
0a5314  movbz r14,0x3a0a
0a5318  movbz r15,0x3a19
0a531c  calls 0x0a4f16
0a5320  jnb 0xff10.0x6,0x0a533e
0a5324  bset 0xfd22.0x5
0a5326  bclr 0xfdfa.0x7
0a5328  jb 0xfd22.0x5,0x0a533e
0a532c  bset 0xfd94.0x7
0a532e  bclr 0xfdfe.0xb
0a5330  jmpr cc_UC,0x0a533e
0a5332  LAB_0a5332: mov r12,#0xc1c5
0a5336  mov r13,#0xc1c8
0a533a  calls 0x0a4f50
0a533e  LAB_0a533e: movb RL7,0xd6df
0a5342  mov r9,0xcc70
0a5346  mov r6,0xcc70
0a534a  mov r12,0xcc72
0a534e  cpl r12
0a5350  cmp r6,r12
0a5352  jmpr cc_EQ,0x0a5358
0a5354  bset 0xfd94.0x7
0a5356  bclr 0xfdfe.0xb
0a5358  LAB_0a5358: mov r12,#0x899e
0a535c  movbz r13,0xcb4f
0a5360  mov r14,0xd706
0a5364  calls 0x0a37e4
0a5368  movbz r13,RL4
0a536a  mov r12,r8
0a536c  calls 0x0a4b2a
0a5370  mov r8,r4
0a5372  cmp r8,r9
0a5374  jmpr cc_ULE,0x0a5386
0a5376  mov r12,r9
0a5378  mov r13,r8
0a537a  mov r14,0x3a64
0a537e  calls 0x0a438a
0a5382  mov r9,r4
0a5384  jmpr cc_UC,0x0a5388
0a5386  LAB_0a5386: mov r9,r8
0a5388  LAB_0a5388: mov r12,#0x3a9a
0a538c  mov r13,#0x1c
0a5390  mov r14,r8
0a5392  shr r14,#0x8
0a5394  calls 0x0a3002
0a5398  movb RL6,0xc1e6
0a539c  cmpb RL6,0x3a30
0a53a0  jmpr cc_ULE,0x0a53e2
0a53a2  mov r12,#0x28e0
0a53a6  mov r13,#0x1f
0a53aa  calls 0x0a3168
0a53ae  movbz r13,RL4
0a53b0  mov r12,r9
0a53b2  shr r12,#0x8
0a53b4  calls 0x0a4e94
0a53b8  cmpb RL4,RL7
0a53ba  jmpr cc_ULE,0x0a53e2
0a53bc  mov r12,#0xc1c4
0a53c0  mov r13,#0xc1c7
0a53c4  movbz r14,0x3a06
0a53c8  movbz r15,0x3a15
0a53cc  calls 0x0a4f16
0a53d0  jnb 0xff10.0x6,0x0a53ee
0a53d4  bset 0xfd22.0x4
0a53d6  bclr 0xfdfa.0x6
0a53d8  jb 0xfd22.0x4,0x0a53ee
0a53dc  bset 0xfd94.0x7
0a53de  bclr 0xfdfe.0xb
0a53e0  jmpr cc_UC,0x0a53ee
0a53e2  LAB_0a53e2: mov r12,#0xc1c4
0a53e6  mov r13,#0xc1c7
0a53ea  calls 0x0a4f50
0a53ee  LAB_0a53ee: movb 0xc1c2,RL7
0a53f2  movb RL6,RL7
0a53f4  cplb RL6
0a53f6  movb 0xc1c6,RL6
0a53fa  cmpb RL7,0xc1c2
0a53fe  jmpr cc_EQ,0x0a5404
0a5400  bset 0xfd94.0x7
0a5402  bclr 0xfdfe.0xb
0a5404  LAB_0a5404: mov 0xcc70,r9
0a5408  mov r8,r9
0a540a  cpl r8
0a540c  mov 0xcc72,r8
0a5410  cmp r9,0xcc70
0a5414  jmpr cc_EQ,0x0a542c
0a5416  jmpr cc_UC,0x0a5428
0a5418  LAB_0a5418: mov 0xcc70,0xff1c
0a541c  mov 0xcc72,0xff1e
0a5420  mov r8,0xcc70
0a5424  cmp r8,#0x0
0a5426  jmpr cc_EQ,0x0a542c
0a5428  LAB_0a5428: bset 0xfd94.0x7
0a542a  bclr 0xfdfe.0xb
0a542c  LAB_0a542c: movb RL6,0xcf06
0a5430  addb 0xcf06,RL6
0a5434  mov r6,[r0+]
0a5436  mov r7,[r0+]
0a5438  mov r8,[r0+]
0a543a  mov r9,[r0+]
0a543c  rets
*/
