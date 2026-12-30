// ign_retard_eff_min @ 0b39b2  (66 bytes)

/* 100 ms (0b30dc pass 0): 0xE16C = min(0xE15D, 0xE16D), 0xE16B = 0xE174 - 0xE16C, min-retard spark
   eff 0xCB18 = map(0x92D8C, 0xE16C) (homolog S75 0bae8a) */

void ign_retard_eff_min(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  uVar4 = v_eng_state_flags;
  if (((uVar4 & 0x200) == 0) && (uVar4 = v_eng_state_flags, (uVar4 & 0x100) == 0)) {
    bVar1 = v_ign_max_retard;
    bVar2 = v_ign_exh_ret_lim;
    if (bVar1 < bVar2) {
      uVar5 = v_ign_max_retard;
    }
    else {
      uVar5 = v_ign_exh_ret_lim;
    }
    DAT_00e16c = uVar5;
    uVar3 = v_ign_opt_sum;
    uVar5 = lib_sub_sat_u8(uVar3,uVar5);
    DAT_00e16b = uVar5;
    uVar5 = DAT_00e16c;
    uVar6 = lib_map1d_u16_x8(0x6d8c,uVar5);
    v_ign_eff_min_exh = uVar6;
  }
  return;
}


/* ---- disassembly ----
0b39b2  jb 0xfd30.0x9,0x0b39f2
0b39b6  jb 0xfd30.0x8,0x0b39f2
0b39ba  movb RL4,0xe15d
0b39be  cmpb RL4,0xe16d
0b39c2  jmpr cc_NC,0x0b39cc
0b39c4  jmpr cc_UC,0x0b39c6
0b39c6  LAB_0b39c6: movb RL4,0xe15d
0b39ca  jmpr cc_UC,0x0b39d0
0b39cc  LAB_0b39cc: movb RL4,0xe16d
0b39d0  LAB_0b39d0: movb 0xe16c,RL4
0b39d4  movbz r12,0xe174
0b39d8  movbz r13,RL4
0b39da  calls 0x099064
0b39de  movb 0xe16b,RL4
0b39e2  mov r12,#0x6d8c
0b39e6  movbz r13,0xe16c
0b39ea  calls 0x09808a
0b39ee  mov 0xcb18,r4
0b39f2  LAB_0b39f2: rets
*/
