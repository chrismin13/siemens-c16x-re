// ign_trans_retard @ 0bab48  (276 bytes)

/* segment task 0x8C: D372 = (D372 + D6E2/2)*decay/256; retard factor D36E = 0x8000 - f(IAT)*(0x80 -
   map(rpm, D372)); runs in part load and idle; reset to no retard in overrun/fuel cut; negative
   load steps give none. Verified in disassembly */

void ign_trans_retard(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  
  if ((v_drv_misc_flags & 0x200) == 0) {
    if (((v_trans_mode == '\x02') && (c_ign_trans_off_easytronic != '\0')) &&
       ((DAT_00fd2e & 0x2000) != 0)) {
      v_diag_ign_flags = v_diag_ign_flags | 0x4000;
    }
    else {
      v_diag_ign_flags = v_diag_ign_flags & 0xbfff;
    }
    if ((((DAT_00fd74 & 1) == 0) && ((v_diag_ign_flags & 0x4000) == 0)) &&
       (((v_eng_flags & 8) != 0 || (((v_eng_flags & 4) != 0 && (c_ign_trans_idle != '\0')))))) {
      uVar1 = c_ign_trans_decay_neg;
      if (-1 < v_ign_trans_dload) {
        uVar1 = lib_map1d_u8_x8(0x9ab8,v_rpm32);
      }
      sVar5 = v_air_charge_grad;
      if ((v_drv_misc_flags & 0x100) != 0) {
        v_ign_trans_dload = lib_mul_s16_u8_shr8(v_ign_trans_dload,uVar1);
        sVar5 = v_air_charge_grad << 1;
      }
      uVar2 = lib_add_sat_s16(v_ign_trans_dload,sVar5 / 2);
      v_ign_trans_dload = lib_mul_s16_u8_shr8(uVar2,uVar1);
      uVar3 = lib_map1d_u8_x8(0x9ac0,v_iat);
      uVar4 = lib_map2d_u8_x8y16(0x9aac,v_rpm32,v_ign_trans_dload + -0x8000);
      v_ign_trans_factor = 0x8000 - (uVar3 & 0xff) * (0x80 - (uVar4 & 0xff));
    }
    else {
      v_ign_trans_dload = 0;
      if ((((DAT_00fd74 & 1) == 0) && ((v_eng_flags & 0x10) == 0)) &&
         (((v_eng_flags & 4) == 0 || (c_ign_trans_idle != '\0')))) {
        v_ign_trans_factor = v_ign_trans_factor + c_ign_trans_recover;
      }
      else {
        v_ign_trans_factor = 0x8000;
      }
    }
    if (v_ign_trans_factor < 0x8000) {
      v_diag_ign_flags = v_diag_ign_flags | 0x2000;
    }
    else {
      v_ign_trans_factor = 0x8000;
      v_diag_ign_flags = v_diag_ign_flags & 0xdfff;
    }
  }
  return;
}


/* ---- disassembly ----
0bab48  mov [-r0],r6
0bab4a  jnb 0xfd3a.0x9,0x0bab52
0bab4e  jmpa cc_UC,0x0bac58
0bab52  LAB_0bab52: movb RL1,0xcbba
0bab56  cmpb RL1,#0x2
0bab58  jmpr cc_NE,0x0bab68
0bab5a  movb RL2,0x494
0bab5e  jmpr cc_EQ,0x0bab68
0bab60  jnb 0xfd2e.0xd,0x0bab68
0bab64  bset 0xfd4a.0xe
0bab66  jmpr cc_UC,0x0bab6a
0bab68  LAB_0bab68: bclr 0xfd4a.0xe
0bab6a  LAB_0bab6a: jb 0xfd74.0x0,0x0bac18
0bab6e  jb 0xfd4a.0xe,0x0bac18
0bab72  jb 0xfdbe.0x3,0x0bab82
0bab76  jnb 0xfdbe.0x2,0x0bac18
0bab7a  movb RL6,0x493
0bab7e  jmpa cc_EQ,0x0bac18
0bab82  LAB_0bab82: mov r6,0xd372
0bab86  cmp r6,#0x0
0bab88  jmpr cc_SLT,0x0bab9a
0bab8a  mov r12,#0x9ab8
0bab8e  movbz r13,0xcada
0bab92  calls 0x0a349a
0bab96  movb RL6,RL4
0bab98  jmpr cc_UC,0x0bab9e
0bab9a  LAB_0bab9a: movb RL6,0x1d5
0bab9e  LAB_0bab9e: jnb 0xfd3a.0x8,0x0babb8
0baba2  mov r12,0xd372
0baba6  movbz r13,RL6
0baba8  calls 0x0a4970
0babac  mov 0xd372,r4
0babb0  mov r12,0xd6e2
0babb4  shl r12,#0x1
0babb6  jmpr cc_UC,0x0babbc
0babb8  LAB_0babb8: mov r12,0xd6e2
0babbc  LAB_0babbc: mov [-r0],r12
0babbe  mov r12,0xd372
0babc2  mov r13,[r0+]
0babc4  mov r14,r13
0babc6  shr r13,#0xf
0babc8  add r13,r14
0babca  ashr r13,#0x1
0babcc  calls 0x0a4270
0babd0  mov r12,r4
0babd2  movbz r13,RL6
0babd4  calls 0x0a4970
0babd8  mov 0xd372,r4
0babdc  mov r12,#0x9ac0
0babe0  movbz r13,0xcb4f
0babe4  calls 0x0a349a
0babe8  movbz r6,RL4
0babea  mov r12,#0x9aac
0babee  movbz r13,0xcada
0babf2  mov r14,0xd372
0babf6  add r14,#0x8000
0babfa  calls 0x0a37e4
0babfe  movbz r12,RL4
0bac00  mov r13,#0x80
0bac04  sub r13,r12
0bac06  mul r6,r13
0bac08  mov r6,0xfe0e
0bac0c  mov r12,#0x8000
0bac10  sub r12,r6
0bac12  mov 0xd36e,r12
0bac16  jmpr cc_UC,0x0bac40
0bac18  LAB_0bac18: mov 0xd372,0xff1c
0bac1c  jb 0xfd74.0x0,0x0bac2e
0bac20  jb 0xfdbe.0x4,0x0bac2e
0bac24  jnb 0xfdbe.0x2,0x0bac38
0bac28  movb RL6,0x493
0bac2c  jmpr cc_NE,0x0bac38
0bac2e  LAB_0bac2e: mov r6,#0x8000
0bac32  mov 0xd36e,r6
0bac36  jmpr cc_UC,0x0bac40
0bac38  LAB_0bac38: mov r6,0x5e0
0bac3c  add 0xd36e,r6
0bac40  LAB_0bac40: mov r6,0xd36e
0bac44  cmp r6,#0x8000
0bac48  jmpr cc_NC,0x0bac4e
0bac4a  bset 0xfd4a.0xd
0bac4c  jmpr cc_UC,0x0bac58
0bac4e  LAB_0bac4e: mov r6,#0x8000
0bac52  mov 0xd36e,r6
0bac56  bclr 0xfd4a.0xd
0bac58  LAB_0bac58: mov r6,[r0+]
0bac5a  rets
*/
