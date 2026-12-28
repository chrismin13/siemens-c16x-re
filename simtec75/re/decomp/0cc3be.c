// sys_ols_calc_remaining @ 0cc3be  (434 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* called by sys_ols_task_1s: computes remaining % of 6 oil-life criteria -> min % in 0xCB21 and
   limiting-factor mask in 0xCB30 */

void sys_ols_calc_remaining(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  byte bVar4;
  byte bVar5;
  
  DAT_00cb2c = lib_div_shl8_sat_u8(v_ols_rem_dist,c_ols_days_max);
  DAT_00cb2f = lib_div_shl8_sat_u8(v_ols_rem_days,c_ols_rev_therm_max);
  DAT_00cb2b = lib_div_shl8_sat_u8(v_ols_rem_fuel1,c_ols_shorttrip_max);
  DAT_00cb2a = lib_div_shl8_sat_u8(v_ols_rem_fuel2,c_ols_coldstart_max);
  uVar3 = lib_div_u32_u16_rnd_sat
                    (_DAT_00e698 << 5,_DAT_00e69a << 5 | _DAT_00e698 >> 0xb,c_ols_dist_max_km);
  DAT_00cb2d = lib_u16_to_u8_sat(uVar3);
  if ((v_ols_limit_mask & 0x40) == 0) {
    if (DAT_00cb2c < DAT_00cb2f) {
      v_ols_life_pct = DAT_00cb2c;
      v_ols_limit_mask = 0x20;
    }
    else {
      v_ols_life_pct = DAT_00cb2f;
      v_ols_limit_mask = 2;
    }
    if (DAT_00cb2b < v_ols_life_pct) {
      v_ols_life_pct = DAT_00cb2b;
      v_ols_limit_mask = 0x10;
    }
    if (DAT_00cb2a < v_ols_life_pct) {
      v_ols_life_pct = DAT_00cb2a;
      v_ols_limit_mask = 8;
    }
    if (DAT_00cb2d < v_ols_life_pct) {
      v_ols_limit_mask = 4;
      v_ols_life_pct = DAT_00cb2d;
    }
    if (DAT_00cb2e < v_ols_life_pct) {
      v_ols_life_pct = DAT_00cb2e;
      v_ols_limit_mask = 0x80;
    }
  }
  else {
    bVar1 = DAT_00cb2d;
    if (DAT_00cb2e <= DAT_00cb2d) {
      bVar1 = DAT_00cb2e;
    }
    bVar2 = DAT_00cb2a;
    if (bVar1 <= DAT_00cb2a) {
      bVar2 = bVar1;
    }
    bVar4 = DAT_00cb2b;
    if (bVar2 <= DAT_00cb2b) {
      bVar4 = bVar2;
    }
    bVar5 = DAT_00cb2f;
    if (bVar4 <= DAT_00cb2f) {
      bVar5 = bVar4;
    }
    v_ols_life_pct = DAT_00cb2c;
    if ((((bVar5 <= DAT_00cb2c) && (v_ols_life_pct = DAT_00cb2f, bVar4 <= DAT_00cb2f)) &&
        (v_ols_life_pct = DAT_00cb2b, bVar2 <= DAT_00cb2b)) &&
       ((v_ols_life_pct = DAT_00cb2a, bVar1 <= DAT_00cb2a &&
        (v_ols_life_pct = DAT_00cb2d, DAT_00cb2e <= DAT_00cb2d)))) {
      v_ols_life_pct = DAT_00cb2e;
    }
  }
  DAT_00e418 = lib_muldiv_u16_rnd_sat(v_ols_life_pct,c_ols_ipc_disp_scale,0xff);
  return;
}


/* ---- disassembly ----
0cc3be  sub r0,#0x6
0cc3c0  mov r12,0xe426
0cc3c4  mov r13,0x74e
0cc3c8  calls 0x0a44e6
0cc3cc  movb 0xcb2c,RL4
0cc3d0  mov r12,0xe42e
0cc3d4  mov r13,0x6ce
0cc3d8  calls 0x0a44e6
0cc3dc  movb 0xcb2f,RL4
0cc3e0  mov r12,0xe41c
0cc3e4  mov r13,0x558
0cc3e8  calls 0x0a44e6
0cc3ec  movb 0xcb2b,RL4
0cc3f0  mov r12,0xe41a
0cc3f4  mov r13,0x556
0cc3f8  calls 0x0a44e6
0cc3fc  movb 0xcb2a,RL4
0cc400  mov r12,0xe698
0cc404  mov r13,0xe69a
0cc408  mov r14,r12
0cc40a  shl r12,#0x5
0cc40c  shl r13,#0x5
0cc40e  shr r14,#0xb
0cc410  or r13,r14
0cc412  mov r14,0x56a
0cc416  calls 0x0a4528
0cc41a  mov r12,r4
0cc41c  calls 0x0a4c94
0cc420  movb 0xcb2d,RL4
0cc424  movb RL1,0xcb30
0cc428  jb r1.0x6,0x0cc4ac
0cc42c  movb RL2,0xcb2c
0cc430  cmpb RL2,0xcb2f
0cc434  jmpr cc_NC,0x0cc444
0cc436  movb 0xcb21,RL2
0cc43a  movb RL3,#0x20
0cc43e  movb 0xcb30,RL3
0cc442  jmpr cc_UC,0x0cc452
0cc444  LAB_0cc444: movb RL1,0xcb2f
0cc448  movb 0xcb21,RL1
0cc44c  movb RL2,#0x2
0cc44e  movb 0xcb30,RL2
0cc452  LAB_0cc452: movb RL1,0xcb2b
0cc456  cmpb RL1,0xcb21
0cc45a  jmpr cc_NC,0x0cc468
0cc45c  movb 0xcb21,RL1
0cc460  movb RL2,#0x10
0cc464  movb 0xcb30,RL2
0cc468  LAB_0cc468: movb RL1,0xcb2a
0cc46c  cmpb RL1,0xcb21
0cc470  jmpr cc_NC,0x0cc47c
0cc472  movb 0xcb21,RL1
0cc476  movb RL2,#0x8
0cc478  movb 0xcb30,RL2
0cc47c  LAB_0cc47c: movb RL1,0xcb2d
0cc480  cmpb RL1,0xcb21
0cc484  jmpr cc_NC,0x0cc490
0cc486  movb 0xcb21,RL1
0cc48a  movb RL2,#0x4
0cc48c  movb 0xcb30,RL2
0cc490  LAB_0cc490: movb RL1,0xcb2e
0cc494  cmpb RL1,0xcb21
0cc498  jmpa cc_NC,0x0cc558
0cc49c  movb 0xcb21,RL1
0cc4a0  movb RL2,#0x80
0cc4a4  movb 0xcb30,RL2
0cc4a8  jmpa cc_UC,0x0cc558
0cc4ac  LAB_0cc4ac: movb RL1,0xcb2d
0cc4b0  cmpb RL1,0xcb2e
0cc4b4  jmpr cc_NC,0x0cc4bc
0cc4b6  movbz r12,0xcb2d
0cc4ba  jmpr cc_UC,0x0cc4c0
0cc4bc  LAB_0cc4bc: movbz r12,0xcb2e
0cc4c0  LAB_0cc4c0: mov [r0+#0x2],r12
0cc4c4  movbz r13,0xcb2a
0cc4c8  cmp r12,r13
0cc4ca  jmpr cc_SLE,0x0cc4d2
0cc4cc  movbz r12,0xcb2a
0cc4d0  jmpr cc_UC,0x0cc4d6
0cc4d2  LAB_0cc4d2: mov r12,[r0+#0x2]
0cc4d6  LAB_0cc4d6: mov [r0],r12
0cc4d8  movbz r13,0xcb2b
0cc4dc  cmp r12,r13
0cc4de  jmpr cc_SLE,0x0cc4e6
0cc4e0  movbz r12,0xcb2b
0cc4e4  jmpr cc_UC,0x0cc4e8
0cc4e6  LAB_0cc4e6: mov r12,[r0]
0cc4e8  LAB_0cc4e8: mov [r0+#0x4],r12
0cc4ec  movbz r13,0xcb2f
0cc4f0  cmp r12,r13
0cc4f2  jmpr cc_SLE,0x0cc4fa
0cc4f4  movbz r12,0xcb2f
0cc4f8  jmpr cc_UC,0x0cc4fe
0cc4fa  LAB_0cc4fa: mov r12,[r0+#0x4]
0cc4fe  LAB_0cc4fe: movbz r13,0xcb2c
0cc502  cmp r12,r13
0cc504  jmpr cc_SLE,0x0cc50c
0cc506  movb RL1,0xcb2c
0cc50a  jmpr cc_UC,0x0cc554
0cc50c  LAB_0cc50c: mov r12,[r0+#0x4]
0cc510  movbz r13,0xcb2f
0cc514  cmp r12,r13
0cc516  jmpr cc_SLE,0x0cc51e
0cc518  movb RL1,0xcb2f
0cc51c  jmpr cc_UC,0x0cc554
0cc51e  LAB_0cc51e: mov r12,[r0]
0cc520  movbz r13,0xcb2b
0cc524  cmp r12,r13
0cc526  jmpr cc_SLE,0x0cc52e
0cc528  movb RL1,0xcb2b
0cc52c  jmpr cc_UC,0x0cc554
0cc52e  LAB_0cc52e: mov r12,[r0+#0x2]
0cc532  movbz r13,0xcb2a
0cc536  cmp r12,r13
0cc538  jmpr cc_SLE,0x0cc540
0cc53a  movb RL1,0xcb2a
0cc53e  jmpr cc_UC,0x0cc554
0cc540  LAB_0cc540: movb RL1,0xcb2d
0cc544  cmpb RL1,0xcb2e
0cc548  jmpr cc_NC,0x0cc550
0cc54a  movb RL1,0xcb2d
0cc54e  jmpr cc_UC,0x0cc554
0cc550  LAB_0cc550: movb RL1,0xcb2e
0cc554  LAB_0cc554: movb 0xcb21,RL1
0cc558  LAB_0cc558: movbz r12,0xcb21
0cc55c  mov r13,0x568
0cc560  mov r14,#0xff
0cc564  calls 0x0a461a
0cc568  mov 0xe418,r4
0cc56c  add r0,#0x6
0cc56e  rets
*/
