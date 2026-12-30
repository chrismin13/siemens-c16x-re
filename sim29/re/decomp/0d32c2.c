// cat_soak_cooldown_calc @ 0d32c2  (196 bytes)

/* Crank-to-run hook (0dde06): decays stored catalyst temp 0xC36E toward ambient 0xE02F over soak
   time 0xD24C (map 93872 -> 0xD27E) and looks up soak factors 0xE30B/0xE30C (maps 9387e/9388a) */

void cat_soak_cooldown_calc(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  int iVar7;
  
  uVar3 = v_eng_soak_time;
  uVar6 = v_cat_temp_at_stop;
  uVar5 = lib_map2d_u8_x16y16(0x787e,uVar3,uVar6);
  DAT_00e30b = uVar5;
  uVar3 = v_eng_soak_time;
  uVar6 = v_cat_temp_at_stop;
  uVar5 = lib_map2d_u8_x16y16(0x788a,uVar3,uVar6);
  DAT_00e30c = uVar5;
  bVar4 = v_amb_temp;
  uVar1 = (ushort)bVar4 * 0x30 - 0xc00;
  uVar2 = v_cat_temp_at_stop;
  uVar5 = v_amb_temp;
  uVar6 = v_eng_soak_time;
  uVar6 = lib_map2d_u16_x8y16(0x7872,uVar5,uVar6);
  iVar7 = lib_mul_s32_u16_sat((uVar2 - uVar1) - 0x842,
                              (-(ushort)(uVar2 < uVar1) - ((short)uVar1 >> 0xf)) -
                              (ushort)(uVar2 - uVar1 < 0x842),uVar6);
  iVar7 = (iVar7 >> 0xd) + 0x842;
  iVar7 = lib_add_sat_s32((short)iVar7,(short)((uint)iVar7 >> 0x10),(short)uVar1 >> 0xf);
  if ((iVar7 < 0x10000) && (iVar7 < 0)) {
    DAT_00d27e = 0;
  }
  else if ((iVar7 < 0) || (iVar7 < 0x10000)) {
    DAT_00d27e = (short)iVar7;
  }
  else {
    DAT_00d27e = 0xffff;
  }
  return;
}


/* ---- disassembly ----
0d32c2  mov [-r0],r9
0d32c4  mov [-r0],r8
0d32c6  mov [-r0],r7
0d32c8  mov r12,#0x787e
0d32cc  mov r13,0xd24c
0d32d0  mov r14,0xc36e
0d32d4  calls 0x0981a0
0d32d8  movb 0xe30b,RL4
0d32dc  mov r12,#0x788a
0d32e0  mov r13,0xd24c
0d32e4  mov r14,0xc36e
0d32e8  calls 0x0981a0
0d32ec  movb 0xe30c,RL4
0d32f0  movbz r4,0xe02f
0d32f4  mov r7,r4
0d32f6  shl r7,#0x2
0d32f8  sub r7,r4
0d32fa  shl r7,#0x4
0d32fc  sub r7,#0xc00
0d3300  mov r8,0xc36e
0d3304  mov r9,#0x0
0d3306  mov r4,r7
0d3308  mov r5,r4
0d330a  ashr r5,#0xf
0d330c  sub r8,r4
0d330e  subc r9,r5
0d3310  sub r8,#0x842
0d3314  subc r9,#0x0
0d3316  mov r12,#0x7872
0d331a  movbz r13,0xe02f
0d331e  mov r14,0xd24c
0d3322  calls 0x097b7c
0d3326  mov r14,r4
0d3328  mov r12,r8
0d332a  mov r13,r9
0d332c  calls 0x098d44
0d3330  mov r2,r5
0d3332  shr r4,#0xd
0d3334  ashr r5,#0xd
0d3336  shl r2,#0x3
0d3338  or r4,r2
0d333a  mov r8,r4
0d333c  mov r9,r5
0d333e  add r8,#0x842
0d3342  addc r9,#0x0
0d3344  mov r12,r8
0d3346  mov r13,r9
0d3348  mov r14,r7
0d334a  mov r15,r14
0d334c  ashr r15,#0xf
0d334e  calls 0x098480
0d3352  mov r8,r4
0d3354  mov r9,r5
0d3356  cmp r9,#0x0
0d3358  jmpr cc_SGT,0x0d3366
0d335a  jmpr cc_SLT,0x0d3360
0d335c  cmp r8,#0x0
0d335e  jmpr cc_NC,0x0d3366
0d3360  LAB_0d3360: mov 0xd27e,0xff1c
0d3364  jmpr cc_UC,0x0d337e
0d3366  LAB_0d3366: cmp r9,#0x0
0d3368  jmpr cc_SLT,0x0d3378
0d336a  jmpr cc_SGT,0x0d3372
0d336c  cmp r8,#0xffff
0d3370  jmpr cc_ULE,0x0d3378
0d3372  LAB_0d3372: mov 0xd27e,0xff1e
0d3376  jmpr cc_UC,0x0d337e
0d3378  LAB_0d3378: mov r4,r8
0d337a  mov 0xd27e,r4
0d337e  LAB_0d337e: mov r7,[r0+]
0d3380  mov r8,[r0+]
0d3382  mov r9,[r0+]
0d3384  rets
*/
