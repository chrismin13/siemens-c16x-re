// ign_start_adv @ 0aff9a  (56 bytes)

/* Segment 0x0A & 10 ms 0x13 (S75 twin 0aa2d6): when stopped/cranking (0xFD30.8/9), looks up
   cranking advance 0xE166 from 92d3c (normal) or 92d30 (ECT fault 0xFDF4.3) vs RPM x ECT */

void ign_start_adv(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar2 = v_eng_state_flags;
  if (((uVar2 & 0x200) != 0) || (uVar2 = v_eng_state_flags, (uVar2 & 0x100) != 0)) {
    uVar2 = v_sys_cfg_flags;
    if ((uVar2 & 8) == 0) {
      uVar1 = v_rpm_u16;
      uVar3 = v_ect;
      uVar3 = lib_map2d_u8_x16y8(0x6d3c,uVar1,uVar3);
      v_ign_adv_start = uVar3;
      return;
    }
    uVar1 = v_rpm_u16;
    uVar3 = v_ect;
    uVar3 = lib_map2d_u8_x16y8(0x6d30,uVar1,uVar3);
    v_ign_adv_start = uVar3;
  }
  return;
}


/* ---- disassembly ----
0aff9a  jb 0xfd30.0x9,0x0affa2
0aff9e  jnb 0xfd30.0x8,0x0affd0
0affa2  LAB_0affa2: jb 0xfdf4.0x3,0x0affbc
0affa6  mov r12,#0x6d3c
0affaa  mov r13,0xd198
0affae  movbz r14,0xe30e
0affb2  calls 0x097f66
0affb6  movb 0xe166,RL4
0affba  rets
0affbc  LAB_0affbc: mov r12,#0x6d30
0affc0  mov r13,0xd198
0affc4  movbz r14,0xe30e
0affc8  calls 0x097f66
0affcc  movb 0xe166,RL4
0affd0  LAB_0affd0: rets
*/
