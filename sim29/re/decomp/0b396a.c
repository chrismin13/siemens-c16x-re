// ign_exh_temp_retard_lim @ 0b396a  (72 bytes)

/* 1 s task 0x43 (0d2af2): exhaust-temp hysteresis 0xD25C -> 0xCB1A (0xF1FAA/FAC), max retard vs exh
   temp 0xE16D = map(0x92D84, 0xCB1A) (homolog S75 0bae42) */

void ign_exh_temp_retard_lim(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  undefined1 uVar4;
  
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x200) == 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x100) == 0)) {
    uVar1 = v_ign_exh_temp_hyst;
    if (DAT_0f1faa < uVar1) {
      sVar3 = DAT_00d25c;
      v_ign_exh_temp_hyst = sVar3 + DAT_0f1fac;
      if (0x7ff0 < (ushort)(sVar3 + DAT_0f1fac)) {
        v_ign_exh_temp_hyst = 0x7ff0;
      }
    }
    else {
      uVar2 = DAT_00d25c;
      v_ign_exh_temp_hyst = uVar2;
    }
    uVar2 = v_ign_exh_temp_hyst;
    uVar4 = lib_map1d_u8_x16(0x6d84,uVar2);
    v_ign_exh_ret_lim = uVar4;
  }
  return;
}


/* ---- disassembly ----
0b396a  jb 0xfd30.0x9,0x0b39b0
0b396e  jb 0xfd30.0x8,0x0b39b0
0b3972  mov r4,0xcb1a
0b3976  cmp r4,0x1faa
0b397a  jmpr cc_ULE,0x0b3998
0b397c  mov r5,0xd25c
0b3980  add r5,0x1fac
0b3984  mov 0xcb1a,r5
0b3988  cmp r5,#0x7ff0
0b398c  jmpr cc_ULE,0x0b39a0
0b398e  mov r4,#0x7ff0
0b3992  mov 0xcb1a,r4
0b3996  jmpr cc_UC,0x0b39a0
0b3998  LAB_0b3998: mov r4,0xd25c
0b399c  mov 0xcb1a,r4
0b39a0  LAB_0b39a0: mov r12,#0x6d84
0b39a4  mov r13,0xcb1a
0b39a8  calls 0x098116
0b39ac  movb 0xe16d,RL4
0b39b0  LAB_0b39b0: rets
*/
