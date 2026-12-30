// tq_runup_floor_calc @ 0d8f4e  (68 bytes)

/* 10 ms (task 0x11): while !0xFD82.1 (pre-run-up latch), computes start/run-up torque floor
   v_tq_runup_floor (0xD38A) from 0x93B46(rpm_err,ECT)-0x8000, instant rise / PT1(0xF20BC) fall */

void tq_runup_floor_calc(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  
  uVar5 = v_tq_flags_b;
  if ((uVar5 & 2) == 0) {
    sVar6 = v_idle_base_err;
    uVar4 = v_ect;
    sVar6 = lib_map2d_u16_x16y8(0x7b46,sVar6 + -0x8000,uVar4);
    sVar6 = sVar6 + -0x8000;
    v_tq_runup_floor_raw = sVar6;
    sVar1 = v_tq_runup_floor;
    sVar2 = v_tq_runup_floor;
    if (sVar6 - sVar2 < 0 == SBORROW2(sVar6,sVar1)) {
      v_tq_runup_floor = sVar6;
      return;
    }
    uVar7 = v_tq_runup_floor;
    uVar3 = v_tq_runup_floor_raw;
    uVar7 = lib_lerp_s16(uVar7,uVar3,(ushort)c_tq_runup_fall_k << 8);
    v_tq_runup_floor = uVar7;
  }
  return;
}


/* ---- disassembly ----
0d8f4e  jb 0xfd82.0x1,0x0d8f90
0d8f52  mov r12,#0x7b46
0d8f56  mov r13,0xd1b6
0d8f5a  add r13,#0x8000
0d8f5e  movbz r14,0xe30e
0d8f62  calls 0x097c9a
0d8f66  add r4,#0x8000
0d8f6a  mov 0xd38e,r4
0d8f6e  cmp r4,0xd38a
0d8f72  jmpr cc_SLT,0x0d8f7a
0d8f74  mov 0xd38a,r4
0d8f78  rets
0d8f7a  LAB_0d8f7a: mov r12,0xd38a
0d8f7e  mov r13,0xd38e
0d8f82  movbz r14,0x20bc
0d8f86  shl r14,#0x8
0d8f88  calls 0x0985e2
0d8f8c  mov 0xd38a,r4
0d8f90  LAB_0d8f90: rets
*/
