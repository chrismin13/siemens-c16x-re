// misf_wheel_adapt_update @ 0cadf4  (202 bytes)

/* slot 0: updates 3 relative tooth-error terms 0xE3D2..E3D6 (1 LSB = 2^-22 relative period) and
   decrements 0xE3CE */

void misf_wheel_adapt_update(void)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  short sVar7;
  undefined2 uVar8;
  short sVar9;
  ushort uVar10;
  
  uVar8 = c_misf_adapt_gain;
  if ((v_mon_flags_1 & 0x4000) != 0) {
    uVar4 = lib_sub_u16_sat_s16(v_tooth_period_x120,DAT_00e3bc);
    sVar3 = c_misf_adapt_max_err;
    sVar2 = c_misf_adapt_max_err * 0x40;
    v_mon_flags_1 = v_mon_flags_1 & 0xdfff;
    uVar10 = 0xe3d2;
    sVar9 = 1;
    do {
      uVar5 = misf_muldiv_s16(sVar9,uVar4,4);
      uVar6 = lib_sub_u16_sat_s16(*(undefined2 *)((int3)&DAT_00e3bc + (uint3)(ushort)(sVar9 << 1)),
                                  DAT_00e3bc);
      uVar5 = lib_sub_sat_s16(uVar6,uVar5);
      uVar5 = lib_shl6_sat_s16(uVar5);
      uVar5 = lib_div_s16_u16_rnd_l(uVar5,DAT_00e3bc);
      sVar7 = lib_lerp_s16(*(undefined2 *)((uint3)(uVar10 & 0x3fff) + 0x70000),uVar5,uVar8);
      if (sVar3 * -0x40 < sVar7) {
        if (sVar2 <= sVar7) {
          v_mon_flags_1 = v_mon_flags_1 | 0x2000;
          sVar7 = sVar2;
        }
      }
      else {
        v_mon_flags_1 = v_mon_flags_1 | 0x2000;
        sVar7 = sVar3 * -0x40;
      }
      *(short *)((uint3)(uVar10 & 0x3fff) + 0x70000) = sVar7;
      uVar10 = uVar10 + 2;
      bVar1 = sVar9 < 3;
      sVar9 = sVar9 + 1;
    } while (bVar1);
    if ((v_misf_ols_ped_flags & 1) == 0) {
      uVar8 = lib_muldiv_u16_rnd_sat(c_misf_adapt_max_err << 2,uVar8,0xbfba);
      v_misf_adapt_rem = lib_sub_sat_u16(v_misf_adapt_rem,uVar8);
      if (v_misf_adapt_rem == 0) {
        v_misf_ols_ped_flags = v_misf_ols_ped_flags | 1;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0cadf4  mov [-r0],r9
0cadf6  mov [-r0],r8
0cadf8  mov [-r0],r7
0cadfa  mov [-r0],r6
0cadfc  sub r0,#0x4
0cadfe  jnb 0xfd62.0xe,0x0caeb2
0cae02  mov [r0],0x6d8
0cae06  mov r12,0xf744
0cae0a  mov r13,0xe3bc
0cae0e  calls 0x0a4e66
0cae12  mov [r0+#0x2],r4
0cae16  mov r9,0x532
0cae1a  shl r9,#0x6
0cae1c  bclr 0xfd62.0xd
0cae1e  mov r8,#0xe3d2
0cae22  mov r7,#0x1
0cae24  LAB_0cae24: mov r12,r7
0cae26  mov r13,[r0+#0x2]
0cae2a  mov r14,#0x4
0cae2c  calls 0x0cad2a
0cae30  mov [-r0],r4
0cae32  mov r12,r7
0cae34  shl r12,#0x1
0cae36  mov r13,r12
0cae38  mov r12,[r13+#0xe3bc]
0cae3c  mov r13,0xe3bc
0cae40  calls 0x0a4e66
0cae44  mov r12,r4
0cae46  mov r13,[r0+]
0cae48  calls 0x0a4e2a
0cae4c  mov r6,r4
0cae4e  mov r12,r6
0cae50  calls 0x0a4db0
0cae54  mov r12,r4
0cae56  mov r13,0xe3bc
0cae5a  calls 0x0a444a
0cae5e  mov r6,r4
0cae60  mov r12,[r8]
0cae62  mov r13,r6
0cae64  mov r14,[r0]
0cae66  calls 0x0a4352
0cae6a  mov r6,r4
0cae6c  mov r12,r9
0cae6e  neg r12
0cae70  cmp r12,r6
0cae72  jmpr cc_SGE,0x0cae7e
0cae74  cmp r6,r9
0cae76  jmpr cc_SLT,0x0cae82
0cae78  bset 0xfd62.0xd
0cae7a  mov r6,r9
0cae7c  jmpr cc_UC,0x0cae82
0cae7e  LAB_0cae7e: bset 0xfd62.0xd
0cae80  mov r6,r12
0cae82  LAB_0cae82: mov [r8],r6
0cae84  add r8,#0x2
0cae86  cmpi1 r7,#0x3
0cae88  jmpr cc_SLT,0x0cae24
0cae8a  jb 0xfd64.0x0,0x0caeb2
0cae8e  mov r12,0x532
0cae92  shl r12,#0x2
0cae94  mov r13,[r0]
0cae96  mov r14,#0xbfba
0cae9a  calls 0x0a461a
0cae9e  mov r13,r4
0caea0  mov r12,0xe3ce
0caea4  calls 0x0a4eb2
0caea8  mov 0xe3ce,r4
0caeac  cmp r4,#0x0
0caeae  jmpr cc_NE,0x0caeb2
0caeb0  bset 0xfd64.0x0
0caeb2  LAB_0caeb2: add r0,#0x4
0caeb4  mov r6,[r0+]
0caeb6  mov r7,[r0+]
0caeb8  mov r8,[r0+]
0caeba  mov r9,[r0+]
0caebc  ret
*/
