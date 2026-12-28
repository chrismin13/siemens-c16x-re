// sys_start_conditions @ 0d5234  (322 bytes)

/* CORRECTS sys_start_conditions in 11_tq.tsv: 1 s system/after-run/soak task: calls
   0d4d3e/0c5c16/0c4cf2/0ce65c/0ce8cc, updates v_afterrun_s (0xE6DA) via 0x925B4, computes key-off
   after-run timer 0xF628 on 0xFD7E.13, latches hot-soak flag 0xFDC4.1, increments run-time seconds
   0xE6D6 (DPID 1A b1) */

void sys_start_conditions(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  sys_cal_copy_f6b8();
  air_baro_density_1s();
  air_path_adapt_1s();
  uVar2 = v_afterrun_s;
  if ((v_pwr_flags & 0x800) != 0) {
    if (v_fan_afterrun < v_fan_afterrun_min) {
      uVar1 = lib_step1d_u16_x8(0xa5b4,v_ect);
      uVar2 = v_fan_afterrun_min / 10;
      if (v_fan_afterrun_min / 10 <= uVar1) goto LAB_0d529a;
    }
    else {
      uVar1 = lib_step1d_u16_x8(0xa5b4,v_ect);
      uVar2 = v_fan_afterrun / 10;
      if (v_fan_afterrun / 10 <= uVar1) {
LAB_0d529a:
        uVar2 = lib_step1d_u16_x8(0xa5b4,v_ect);
      }
    }
  }
  v_afterrun_s = uVar2;
  if ((v_eng_flags3 & 0x2000) != 0) {
    DAT_00e6d8 = DAT_00e6d8 + 1;
    uVar2 = lib_step1d_u16_x8(0xa5b4,v_ect);
    if ((((DAT_00e6d8 < uVar2) || (c_fan_afterrun_ect_stop <= v_ect)) ||
        (c_fan_afterrun_off_ect <= v_ect)) || (c_fan_afterrun_oil_stop <= v_oil_temp)) {
      if ((v_ect <= c_afterrun_ect_ext) || (v_iat <= c_afterrun_iat_ext)) goto LAB_0d531e;
      uVar3 = lib_sub_sat_u16(c_afterrun_max_s,v_afterrun_s);
      uVar3 = lib_mul_sat_u16(uVar3,10);
      v_afterrun_tmr = lib_add_sat_u16(v_afterrun_tmr,uVar3);
    }
    else {
      v_afterrun_tmr = 10;
    }
    v_eng_flags3 = v_eng_flags3 & 0xdfff;
  }
LAB_0d531e:
  if ((((v_eng_flags & 1) != 0) || ((v_eng_flags & 2) != 0)) && ((v_eng_flags2 & 0x40) != 0)) {
    v_stop_time_s = v_stop_time_s + 1;
  }
  if (((((v_eng_flags & 1) != 0) && ((v_start_gear_flags & 2) == 0)) && (c_hotsoak_ect_thr < v_ect))
     && (c_hotsoak_iat_thr < v_iat)) {
    v_start_gear_flags = v_start_gear_flags | 2;
  }
  sens_amb_temp_task_1s();
  if ((v_eng_flags & 1) == 0) {
    if ((DAT_00fd78 & 0x10) == 0) {
      DAT_00e6d6 = lib_add_sat_u16(DAT_00e6d6,1);
    }
    else {
      DAT_00e6d6 = 0;
    }
  }
  DAT_00fd78 = DAT_00fd78 & 0xffef | (v_eng_flags & 1) << 4;
  sens_ecu_temp_calc();
  return;
}


/* ---- disassembly ----
0d5234  calls 0x0d4d3e
0d5238  calls 0x0c5c16
0d523c  calls 0x0c4cf2
0d5240  jnb 0xfd8a.0xb,0x0d52aa
0d5244  mov r12,0xd1d8
0d5248  cmp r12,0xd1d6
0d524c  jmpr cc_ULE,0x0d5274
0d524e  mov r12,#0xa5b4
0d5252  movbz r13,0xcb55
0d5256  calls 0x0a404a
0d525a  mov r12,0xd1d8
0d525e  mov r13,#0xa
0d5260  mov 0xfe0e,r12
0d5264  divu r13
0d5266  mov r12,0xfe0e
0d526a  cmp r4,r12
0d526c  jmpr cc_NC,0x0d529a
0d526e  mov 0xe6da,r12
0d5272  jmpr cc_UC,0x0d52aa
0d5274  LAB_0d5274: mov r12,#0xa5b4
0d5278  movbz r13,0xcb55
0d527c  calls 0x0a404a
0d5280  mov r12,0xd1d6
0d5284  mov r13,#0xa
0d5286  mov 0xfe0e,r12
0d528a  divu r13
0d528c  mov r12,0xfe0e
0d5290  cmp r4,r12
0d5292  jmpr cc_NC,0x0d529a
0d5294  mov 0xe6da,r12
0d5298  jmpr cc_UC,0x0d52aa
0d529a  LAB_0d529a: mov r12,#0xa5b4
0d529e  movbz r13,0xcb55
0d52a2  calls 0x0a404a
0d52a6  mov 0xe6da,r4
0d52aa  LAB_0d52aa: jnb 0xfd7e.0xd,0x0d531e
0d52ae  sub 0xe6d8,0xff1e
0d52b2  mov r12,#0xa5b4
0d52b6  movbz r13,0xcb55
0d52ba  calls 0x0a404a
0d52be  cmp r4,0xe6d8
0d52c2  jmpr cc_UGT,0x0d52de
0d52c4  movb RL1,0xcb55
0d52c8  cmpb RL1,0x38b
0d52cc  jmpr cc_NC,0x0d52de
0d52ce  cmpb RL1,0x361
0d52d2  jmpr cc_NC,0x0d52de
0d52d4  movb RL2,0xcb19
0d52d8  cmpb RL2,0x3d1
0d52dc  jmpr cc_C,0x0d5316
0d52de  LAB_0d52de: movb RL1,0xcb55
0d52e2  cmpb RL1,0x399
0d52e6  jmpr cc_ULE,0x0d531e
0d52e8  movb RL2,0xcb4f
0d52ec  cmpb RL2,0x3bc
0d52f0  jmpr cc_ULE,0x0d531e
0d52f2  mov r12,0x73c
0d52f6  mov r13,0xe6da
0d52fa  calls 0x0a4eb2
0d52fe  mov r12,r4
0d5300  mov r13,#0xa
0d5302  calls 0x0a4bfa
0d5306  mov r13,r4
0d5308  mov r12,0xf628
0d530c  calls 0x0a42e6
0d5310  mov 0xf628,r4
0d5314  jmpr cc_UC,0x0d531c
0d5316  LAB_0d5316: mov r12,#0xa
0d5318  mov 0xf628,r12
0d531c  LAB_0d531c: bclr 0xfd7e.0xd
0d531e  LAB_0d531e: jb 0xfdbe.0x0,0x0d5326
0d5322  jnb 0xfdbe.0x1,0x0d532e
0d5326  LAB_0d5326: jnb 0xfdc2.0x6,0x0d532e
0d532a  sub 0xe736,0xff1e
0d532e  LAB_0d532e: jnb 0xfdbe.0x0,0x0d534c
0d5332  jb 0xfdc4.0x1,0x0d534c
0d5336  movb RL1,0xcb55
0d533a  cmpb RL1,0x381
0d533e  jmpr cc_ULE,0x0d534c
0d5340  movb RL2,0xcb4f
0d5344  cmpb RL2,0x3b6
0d5348  jmpr cc_ULE,0x0d534c
0d534a  bset 0xfdc4.0x1
0d534c  LAB_0d534c: calls 0x0ce65c
0d5350  jb 0xfdbe.0x0,0x0d536c
0d5354  jnb 0xfd78.0x4,0x0d535e
0d5358  mov 0xe6d6,0xff1c
0d535c  jmpr cc_UC,0x0d536c
0d535e  LAB_0d535e: mov r12,0xe6d6
0d5362  mov r13,#0x1
0d5364  calls 0x0a42e6
0d5368  mov 0xe6d6,r4
0d536c  LAB_0d536c: bmov 0xfd78.0x4,0xfdbe.0x0
0d5370  calls 0x0ce8cc
0d5374  rets
*/
