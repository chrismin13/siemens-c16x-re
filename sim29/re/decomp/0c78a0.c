// lam_o2_up_ready_task @ 0c78a0  (270 bytes)

/* Task 0x47 (100 ms Q3 via timer 6 0c79ae): evaluates upstream O2 voltage/temp/heater readiness ->
   0xFDB2.8/.11 & 0xCEAA.8/.11 */

void lam_o2_up_ready_task(void)

{
  ushort uVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x2000) == 0) || (uVar1 = v_lam_cat_o2_dfco_int, uVar1 <= DAT_0f1b8a)) {
    uVar1 = DAT_00ceaa;
    if ((((uVar1 & 0x800) == 0) && (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x400) == 0)) &&
       (uVar1 = DAT_00fdf8, (uVar1 & 0x80) == 0)) {
      uVar1 = DAT_00ceaa;
      if (((uVar1 & 0x100) == 0) && (uVar1 = DAT_00fd72, (uVar1 & 0x1000) != 0)) {
        if ((DAT_0f0eac < DAT_0f217c) || ((DAT_0f2182 < DAT_0f0eac || (DAT_0f0f12 < DAT_0f1da4)))) {
          uVar1 = v_lam_sw_flags;
          v_lam_sw_flags = uVar1 | 0x100;
          uVar1 = DAT_00ceaa;
          DAT_00ceaa = uVar1 | 0x100;
        }
      }
      else {
        uVar1 = DAT_00fd72;
        if (((uVar1 & 0x1000) == 0) && (uVar1 = v_lam_flags_b, (uVar1 & 0x2000) != 0)) {
          uVar1 = v_lam_sw_flags;
          v_lam_sw_flags = uVar1 & 0xfeff;
          uVar1 = DAT_00ceaa;
          DAT_00ceaa = uVar1 & 0xfeff;
        }
      }
    }
    else {
      uVar1 = v_lam_sw_flags;
      v_lam_sw_flags = uVar1 | 0x800;
      uVar1 = DAT_00ceaa;
      DAT_00ceaa = uVar1 | 0x800;
      uVar1 = DAT_00d25c;
      if ((DAT_0f1fd2 < uVar1) && (uVar1 = DAT_00fd72, (uVar1 & 0x1000) != 0)) {
        if ((DAT_0f2180 <= DAT_0f0eac) || (DAT_0f0eac < DAT_0f217a)) {
          uVar1 = v_lam_sw_flags;
          v_lam_sw_flags = uVar1 | 0x100;
          uVar1 = DAT_00ceaa;
          DAT_00ceaa = uVar1 | 0x100;
        }
      }
      else {
        uVar1 = v_lam_sw_flags;
        v_lam_sw_flags = uVar1 & 0xfeff;
        uVar1 = DAT_00ceaa;
        DAT_00ceaa = uVar1 & 0xfeff;
        uVar1 = v_lam_flags_b;
        if ((uVar1 & 0x800) != 0) {
          DAT_00f810 = 1;
          uVar2 = v_ect_at_start;
          uVar4 = lib_step1d_u16_x8(0x7432,uVar2);
          DAT_00d042 = uVar4;
          uVar1 = v_lam_flags_b;
          v_lam_flags_b = uVar1 & 0xf7ff;
        }
      }
    }
  }
  else {
    uVar1 = v_lam_sw_flags;
    v_lam_sw_flags = uVar1 & 0xfeff;
    uVar1 = DAT_00ceaa;
    DAT_00ceaa = uVar1 & 0xfeff;
    uVar1 = v_lam_flags_b;
    if ((uVar1 & 0x800) != 0) {
      DAT_00f810 = 1;
      uVar2 = v_ect_at_start;
      uVar4 = lib_step1d_u16_x8(0x7432,uVar2);
      DAT_00d042 = uVar4;
      uVar1 = v_lam_flags_b;
      v_lam_flags_b = uVar1 & 0xf7ff;
    }
  }
  uVar4 = v_lam_flags_b;
  uVar3 = DAT_00fd72;
  uVar1 = v_lam_flags_b;
  v_lam_flags_b = uVar1 & 0xdfff | ((uVar3 & 0x1000) >> 0xc) << 0xd;
  return;
}


/* ---- disassembly ----
0c78a0  mov [-r0],r9
0c78a2  mov [-r0],r6
0c78a4  jnb 0xfd30.0xd,0x0c78b4
0c78a8  mov r4,0xd034
0c78ac  cmp r4,0x1b8a
0c78b0  jmpa cc_UGT,0x0c797e
0c78b4  LAB_0c78b4: mov r9,#0xce28
0c78b8  mov r4,0xceaa
0c78bc  and r4,#0x800
0c78c0  cmp r4,#0x0
0c78c2  jmpr cc_NE,0x0c78cc
0c78c4  jb 0xfdf6.0xa,0x0c78cc
0c78c8  jnb 0xfdf8.0x7,0x0c792e
0c78cc  LAB_0c78cc: bset 0xfdb2.0xb
0c78ce  mov r4,#0x800
0c78d2  or 0xceaa,r4
0c78d6  mov r4,0xd25c
0c78da  cmp r4,0x1fd2
0c78de  jmpr cc_ULE,0x0c7906
0c78e0  jnb 0xfd72.0xc,0x0c7906
0c78e4  mov r6,r9
0c78e6  add r6,#0x84
0c78ea  mov r5,[r6]
0c78ec  cmp r5,0x2180
0c78f0  jmpr cc_NC,0x0c78fa
0c78f2  mov r5,[r6]
0c78f4  cmp r5,0x217a
0c78f8  jmpr cc_NC,0x0c79a4
0c78fa  LAB_0c78fa: bset 0xfdb2.0x8
0c78fc  mov r4,#0x100
0c7900  or 0xceaa,r4
0c7904  jmpr cc_UC,0x0c79a4
0c7906  LAB_0c7906: bclr 0xfdb2.0x8
0c7908  mov r4,#0xfeff
0c790c  and 0xceaa,r4
0c7910  jnb 0xfd4c.0xb,0x0c79a4
0c7914  mov r4,#0x1
0c7916  mov 0xf810,r4
0c791a  mov r12,#0x7432
0c791e  movbz r13,0xe310
0c7922  calls 0x098332
0c7926  mov 0xd042,r4
0c792a  bclr 0xfd4c.0xb
0c792c  jmpr cc_UC,0x0c79a4
0c792e  LAB_0c792e: mov r4,0xceaa
0c7932  and r4,#0x100
0c7936  cmp r4,#0x0
0c7938  jmpr cc_NE,0x0c796a
0c793a  jnb 0xfd72.0xc,0x0c796a
0c793e  mov r6,r9
0c7940  add r6,#0x84
0c7944  mov r4,[r6]
0c7946  cmp r4,0x217c
0c794a  jmpr cc_C,0x0c795e
0c794c  mov r4,[r6]
0c794e  cmp r4,0x2182
0c7952  jmpr cc_UGT,0x0c795e
0c7954  mov r4,[r9+#0xea]
0c7958  cmp r4,0x1da4
0c795c  jmpr cc_NC,0x0c79a4
0c795e  LAB_0c795e: bset 0xfdb2.0x8
0c7960  mov r4,#0x100
0c7964  or 0xceaa,r4
0c7968  jmpr cc_UC,0x0c79a4
0c796a  LAB_0c796a: jb 0xfd72.0xc,0x0c79a4
0c796e  jnb 0xfd4c.0xd,0x0c79a4
0c7972  bclr 0xfdb2.0x8
0c7974  mov r4,#0xfeff
0c7978  and 0xceaa,r4
0c797c  jmpr cc_UC,0x0c79a4
0c797e  LAB_0c797e: bclr 0xfdb2.0x8
0c7980  mov r4,#0xfeff
0c7984  and 0xceaa,r4
0c7988  jnb 0xfd4c.0xb,0x0c79a4
0c798c  mov r4,#0x1
0c798e  mov 0xf810,r4
0c7992  mov r12,#0x7432
0c7996  movbz r13,0xe310
0c799a  calls 0x098332
0c799e  mov 0xd042,r4
0c79a2  bclr 0xfd4c.0xb
0c79a4  LAB_0c79a4: bmov 0xfd4c.0xd,0xfd72.0xc
0c79a8  mov r6,[r0+]
0c79aa  mov r9,[r0+]
0c79ac  rets
*/
