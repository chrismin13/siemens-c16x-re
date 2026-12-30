// cat_temp_alt_step @ 0d315a  (142 bytes)

/* Unused / unreferenced EGT PT1 filter helper (calls 0d31e8, maps 93806/9380e/9381e -> 0xD26A)
   [unused] */

void cat_temp_alt_step(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  
  uVar3 = cat_egt_target_calc();
  DAT_00d276 = uVar3;
  uVar1 = DAT_00d26a;
  if (uVar3 < uVar1) {
    uVar1 = v_eng_state_flags;
    uVar4 = DAT_0f18da;
    if (((uVar1 & 0x2000) == 0) &&
       (uVar1 = v_eng_state_flags, uVar4 = DAT_0f18d8, (uVar1 & 0x1000) == 0)) {
      uVar4 = v_air_maf_pi_ref;
      uVar4 = lib_map1d_u16_x16(0x780e,uVar4);
    }
  }
  else {
    uVar4 = v_air_maf_pi_ref;
    uVar4 = lib_map1d_u16_x16(0x7806,uVar4);
  }
  sVar2 = DAT_00d278;
  if (sVar2 == 0) {
    uVar6 = DAT_00d276;
  }
  else {
    uVar6 = v_air_maf_pi_ref;
    uVar5 = lib_map1d_u16_x16(0x781e,uVar6);
    uVar6 = DAT_00d278;
    uVar5 = lib_sub_sat_u16(uVar6,uVar5);
    DAT_00d278 = uVar5;
    uVar6 = DAT_00d276;
    uVar6 = lib_sub_sat_u16(uVar6,uVar5);
  }
  uVar5 = DAT_00d26a;
  uVar4 = lib_lerp_u16(uVar5,uVar6,uVar4);
  DAT_00d26a = uVar4;
  return;
}


/* ---- disassembly ----
0d315a  mov [-r0],r9
0d315c  mov [-r0],r8
0d315e  calls 0x0d31e8
0d3162  mov 0xd276,r4
0d3166  cmp r4,0xd26a
0d316a  jmpr cc_C,0x0d317c
0d316c  mov r12,#0x7806
0d3170  mov r13,0xd0da
0d3174  calls 0x097dbc
0d3178  mov r9,r4
0d317a  jmpr cc_UC,0x0d319e
0d317c  LAB_0d317c: jnb 0xfd30.0xd,0x0d3186
0d3180  mov r9,0x18da
0d3184  jmpr cc_UC,0x0d319e
0d3186  LAB_0d3186: jnb 0xfd30.0xc,0x0d3190
0d318a  mov r9,0x18d8
0d318e  jmpr cc_UC,0x0d319e
0d3190  LAB_0d3190: mov r12,#0x780e
0d3194  mov r13,0xd0da
0d3198  calls 0x097dbc
0d319c  mov r9,r4
0d319e  LAB_0d319e: mov r4,0xd278
0d31a2  cmp r4,#0x0
0d31a4  jmpr cc_NE,0x0d31ac
0d31a6  mov r8,0xd276
0d31aa  jmpr cc_UC,0x0d31d2
0d31ac  LAB_0d31ac: mov r12,#0x781e
0d31b0  mov r13,0xd0da
0d31b4  calls 0x097dbc
0d31b8  mov r13,r4
0d31ba  mov r12,0xd278
0d31be  calls 0x09909e
0d31c2  mov 0xd278,r4
0d31c6  mov r12,0xd276
0d31ca  mov r13,r4
0d31cc  calls 0x09909e
0d31d0  mov r8,r4
0d31d2  LAB_0d31d2: mov r12,0xd26a
0d31d6  mov r13,r8
0d31d8  mov r14,r9
0d31da  calls 0x098580
0d31de  mov 0xd26a,r4
0d31e2  mov r8,[r0+]
0d31e4  mov r9,[r0+]
0d31e6  rets
*/
