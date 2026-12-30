// tq_max_calc @ 0d90a8  (108 bytes)

/* 40 ms (via 0d928e): indicated max torque v_tq_max_ind (0xD39C) = 0xFEB4E(rpm,max_charge 0xD050);
   *c_tq_max_fac (0xF20D4=1.05) -> 0xD39A; +PT1(0xF18E6) loss 0xD3A0 -> net v_tq_max (0xD398) (S75
   0cff9a) */

void tq_max_calc(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  
  uVar3 = v_rpm_u8;
  lib_axis_set_a_u8(0x1249,0x3d,uVar3);
  uVar4 = v_air_charge_max;
  lib_axis_set_b_u16(0x101e,0x3d,uVar4);
  uVar4 = lib_split2d_u16(0x2b4e,0x3f);
  v_tq_max_ind = uVar4;
  uVar4 = lib_mul_s16_u16_shr15_sat(uVar4,c_tq_max_fac);
  v_tq_max_scaled = uVar4;
  uVar1 = v_tq_loss_max_lo;
  uVar2 = v_tq_loss_max;
  uVar4 = v_tq_loss;
  uVar5 = lib_pt1_hl32(uVar1,uVar2,uVar4,c_tq_loss_max_k);
  v_tq_loss_max_lo = (short)uVar5;
  v_tq_loss_max = (short)((uint)uVar5 >> 0x10);
  uVar4 = v_tq_max_scaled;
  uVar1 = v_tq_loss_max;
  uVar4 = lib_add_sat_s16(uVar4,uVar1);
  v_tq_max = uVar4;
  return;
}


/* ---- disassembly ----
0d90a8  mov r12,#0x1249
0d90ac  mov r13,#0x3d
0d90b0  movbz r14,0xe2c0
0d90b4  calls 0x0973ea
0d90b8  mov r12,#0x101e
0d90bc  mov r13,#0x3d
0d90c0  mov r14,0xd050
0d90c4  calls 0x097440
0d90c8  mov r12,#0x2b4e
0d90cc  mov r13,#0x3f
0d90d0  calls 0x0974f2
0d90d4  mov 0xd39c,r4
0d90d8  mov r12,r4
0d90da  mov r13,0x20d4
0d90de  calls 0x098ba0
0d90e2  mov 0xd39a,r4
0d90e6  mov r12,0xd39e
0d90ea  mov r13,0xd3a0
0d90ee  mov r14,0xd376
0d90f2  mov r15,0x18e6
0d90f6  calls 0x0985b8
0d90fa  mov 0xd39e,r4
0d90fe  mov 0xd3a0,r5
0d9102  mov r12,0xd39a
0d9106  mov r13,0xd3a0
0d910a  calls 0x0984b2
0d910e  mov 0xd398,r4
0d9112  rets
*/
