// cool_oil_temp_task_1s @ 0cf9a8  (322 bytes)

/* task 0x6C (1 s Q3, runs unconditionally even KOEO): updates Q8 oil temp 0xE488 -> 0xCB19 (peak
   0xCB1A/0xCB69) with heat 0x71F0E(rpm32,load)*0x73142(oil)/32 + amb cool 0x71F8E(damb,spd) + ECT
   exchange 0x71FEE(dect) in 1/256 K/s; KOEO cooling verified against snap_keyon.log */

void cool_oil_temp_task_1s(void)

{
  ushort uVar1;
  undefined1 uVar2;
  char cVar3;
  undefined2 uVar4;
  short sVar5;
  short sVar6;
  
  uVar1 = v_oil_temp_q8 >> 8;
  uVar4 = lib_mul_u16_shr16(v_amb_temp,0xc000);
  uVar2 = lib_sub_sat_u8(uVar4,8);
  v_oil_delta_amb = lib_sub_sat_u8(uVar1,uVar2);
  uVar4 = lib_mul_u16_shr16(v_ect,0xc000);
  uVar2 = lib_sub_sat_u8(uVar4,8);
  cVar3 = lib_sub_u8_sat_s8(uVar1,uVar2);
  v_oil_delta_ect = cVar3 + -0x80;
  lib_axis_set_a_u8(0xbba,0x1c,v_rpm32);
  lib_axis_set_b_u8(0xbc3,0x1c,v_air_charge_pred._1_1_);
  sVar5 = lib_split2d_u16((short)&m_oil_heat_rate,0x1c);
  lib_axis_set_a_u8(0xbf7,0x1c,uVar1);
  sVar6 = lib_split1d_u8((short)&m_oil_heat_scale,0x1c);
  uVar4 = lib_muldiv_s16_u16_u16_trunc_sat(sVar5 + -0x8000,sVar6 << 8,0x2000);
  lib_axis_set_a_u8(0xbde,0x1c,v_oil_delta_amb);
  lib_axis_set_b_u8(0xbe5,0x1c,v_vehicle_speed);
  sVar5 = lib_split2d_u16((short)&m_oil_cool_amb,0x1c);
  uVar4 = lib_add_sat_s16(uVar4,sVar5 + -0x8000);
  lib_axis_set_a_u8(0xbee,0x1c,v_oil_delta_ect);
  sVar5 = lib_split1d_u16((short)&m_oil_cool_ect,0x1c);
  uVar4 = lib_add_sat_s16(uVar4,sVar5 + -0x8000);
  v_oil_temp_q8 = lib_add_u16_s16_sat_u16(v_oil_temp_q8,uVar4);
  uVar4 = v_oil_temp_q8;
  v_oil_temp_q8._1_1_ = (byte)(v_oil_temp_q8 >> 8);
  if (v_oil_temp_max_run < v_oil_temp_q8._1_1_) {
    v_oil_temp_max_run = v_oil_temp_q8._1_1_;
  }
  v_oil_temp = v_oil_temp_q8._1_1_;
  v_oil_temp_peak = v_oil_temp_max_run;
  v_oil_temp_q8 = uVar4;
  return;
}


/* ---- disassembly ----
0cf9a8  mov [-r0],r8
0cf9aa  mov [-r0],r6
0cf9ac  mov r12,0xe488
0cf9b0  shr r12,#0x8
0cf9b2  mov r6,r12
0cf9b4  movbz r12,0xcb44
0cf9b8  mov r13,#0xc000
0cf9bc  calls 0x0a4b74
0cf9c0  mov r12,r4
0cf9c2  mov r13,#0x8
0cf9c4  calls 0x0a4e94
0cf9c8  movbz r13,RL4
0cf9ca  movbz r12,RL6
0cf9cc  calls 0x0a4e94
0cf9d0  movb 0xcb67,RL4
0cf9d4  movbz r12,0xcb55
0cf9d8  mov r13,#0xc000
0cf9dc  calls 0x0a4b74
0cf9e0  mov r12,r4
0cf9e2  mov r13,#0x8
0cf9e4  calls 0x0a4e94
0cf9e8  movbz r13,RL4
0cf9ea  movbz r12,RL6
0cf9ec  calls 0x0a4e06
0cf9f0  addb RL4,#0x80
0cf9f4  movb 0xcb68,RL4
0cf9f8  mov r12,#0xbba
0cf9fc  mov r13,#0x1c
0cfa00  movbz r14,0xcada
0cfa04  calls 0x0a3002
0cfa08  mov r12,#0xbc3
0cfa0c  mov r13,#0x1c
0cfa10  movbz r14,0xd6df
0cfa14  calls 0x0a3058
0cfa18  mov r12,#0x1f0e
0cfa1c  mov r13,#0x1c
0cfa20  calls 0x0a3296
0cfa24  mov r8,r4
0cfa26  sub r8,#0x8000
0cfa2a  mov r12,#0xbf7
0cfa2e  mov r13,#0x1c
0cfa32  movbz r14,RL6
0cfa34  calls 0x0a3002
0cfa38  mov r12,#0x3142
0cfa3c  mov r13,#0x1c
0cfa40  calls 0x0a3168
0cfa44  movbz r13,RL4
0cfa46  shl r13,#0x8
0cfa48  mov r12,r8
0cfa4a  mov r14,#0x2000
0cfa4e  calls 0x0a4a12
0cfa52  mov r8,r4
0cfa54  mov r12,#0xbde
0cfa58  mov r13,#0x1c
0cfa5c  movbz r14,0xcb67
0cfa60  calls 0x0a3002
0cfa64  mov r12,#0xbe5
0cfa68  mov r13,#0x1c
0cfa6c  movbz r14,0xcbc6
0cfa70  calls 0x0a3058
0cfa74  mov r12,#0x1f8e
0cfa78  mov r13,#0x1c
0cfa7c  calls 0x0a3296
0cfa80  mov r13,r4
0cfa82  sub r13,#0x8000
0cfa86  mov r12,r8
0cfa88  calls 0x0a4270
0cfa8c  mov r8,r4
0cfa8e  mov r12,#0xbee
0cfa92  mov r13,#0x1c
0cfa96  movbz r14,0xcb68
0cfa9a  calls 0x0a3002
0cfa9e  mov r12,#0x1fee
0cfaa2  mov r13,#0x1c
0cfaa6  calls 0x0a31a0
0cfaaa  mov r13,r4
0cfaac  sub r13,#0x8000
0cfab0  mov r12,r8
0cfab2  calls 0x0a4270
0cfab6  mov r8,r4
0cfab8  mov r12,0xe488
0cfabc  mov r13,r8
0cfabe  calls 0x0a42f4
0cfac2  mov 0xe488,r4
0cfac6  movb RL6,0xe489
0cfaca  cmpb RL6,0xcb69
0cface  jmpr cc_ULE,0x0cfad4
0cfad0  movb 0xcb69,RL6
0cfad4  LAB_0cfad4: movb RL6,0xe489
0cfad8  movb 0xcb19,RL6
0cfadc  movb RL1,0xcb69
0cfae0  movb 0xcb1a,RL1
0cfae4  mov r6,[r0+]
0cfae6  mov r8,[r0+]
0cfae8  rets
*/
