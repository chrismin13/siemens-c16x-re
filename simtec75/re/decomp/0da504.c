// lam_cmd_calc @ 0da504  (124 bytes)

/* task 0x85 (10 ms): computes relative lambda 0xCC0D (u8) and 0xE74E = 0xCC0D<<3 (0x400 = 1.0 when
   0xFDB6.0 closed-loop) as (base*LTFT + add) / (F6B2/E700 + purge - E6B4) */

void lam_cmd_calc(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = lib_div_shl16_rnd_sat(v_inj_quantity,v_inj_dp_corr);
  uVar4 = (uVar1 >> 2) + v_purge_per_stroke;
  uVar2 = lib_s32_to_u16_sat(uVar4 - v_fuel_tc,
                             ((ushort)CARRY2(uVar1 >> 2,v_purge_per_stroke) -
                             ((short)v_fuel_tc >> 0xf)) - (ushort)(uVar4 < v_fuel_tc));
  uVar3 = lib_add_u16_s16_sat_u16(0x8000,v_lam_ltft_mul >> 1);
  uVar3 = lib_mul_u16_shr15_sat(v_fuel_base,uVar3);
  uVar4 = lib_add_u16_s16_sat_u16(uVar3,v_lam_trim_add);
  v_lam_cmd = lib_div_shl8_sat_u8(uVar4 >> 1,uVar2);
  if ((v_lam_obj & 1) == 0) {
    v_lam_w = (ushort)v_lam_cmd << 3;
    return;
  }
  v_lam_w = 0x400;
  return;
}


/* ---- disassembly ----
0da504  mov r12,0xf6b2
0da508  mov r13,0xe700
0da50c  calls 0x0a4504
0da510  shr r4,#0x2
0da512  mov r12,r4
0da514  mov r13,#0x0
0da516  mov r14,0xd176
0da51a  mov r15,#0x0
0da51c  add r12,r14
0da51e  addc r13,r15
0da520  mov r1,0xe6b4
0da524  mov r2,r1
0da526  ashr r2,#0xf
0da528  sub r12,r1
0da52a  subc r13,r2
0da52c  calls 0x0a4dc6
0da530  mov [-r0],r4
0da532  mov r12,#0x8000
0da536  mov r13,0xf470
0da53a  ashr r13,#0x1
0da53c  calls 0x0a42f4
0da540  mov r13,r4
0da542  mov r12,0xcc74
0da546  calls 0x0a4b7c
0da54a  mov r12,r4
0da54c  mov r13,0xf47e
0da550  calls 0x0a42f4
0da554  mov r12,r4
0da556  shr r12,#0x1
0da558  mov r13,[r0+]
0da55a  calls 0x0a44e6
0da55e  movb 0xcc0d,RL4
0da562  mov r12,0xf460
0da566  jnb r12.0x0,0x0da574
0da56a  mov r13,#0x400
0da56e  mov 0xe74e,r13
0da572  rets
0da574  LAB_0da574: movbz r12,0xcc0d
0da578  shl r12,#0x3
0da57a  mov 0xe74e,r12
0da57e  rets
*/
