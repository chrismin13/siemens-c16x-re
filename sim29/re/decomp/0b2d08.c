// ign_cyl_angle_crank @ 0b2d08  (122 bytes)

/* 10 ms task 0x13 (0d2882): while cranking/stopped (0xFD30.8|.9), copy crank angle 0xE166 to
   0xE149..4C, ~0xF52F..32, 0xF534..37 and set 0xFD38.12 */

void ign_cyl_angle_crank(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar4 = v_ign_flags_a;
  if (((uVar4 & 0x2000) != 0) &&
     ((uVar4 = v_eng_state_flags, (uVar4 & 0x200) != 0 ||
      (uVar4 = v_eng_state_flags, (uVar4 & 0x100) != 0)))) {
    uVar2 = v_ign_adv_start;
    DAT_00e14b = uVar2;
    DAT_00e14a = uVar2;
    v_ign_angle_cyl_int = uVar2;
    uVar2 = v_ign_adv_start;
    DAT_00e14c = uVar2;
    uVar4 = v_ign_flags_a;
    v_ign_flags_a = uVar4 | 0x1000;
    uVar2 = v_ign_adv_start;
    v_ign_angle_mean = uVar2;
    uVar4 = 0;
    do {
      bVar1 = v_ign_adv_start;
      (&v_ign_angle_comp)[uVar4] = ~bVar1;
      bVar1 = lib_add_u8_s8_sat_u8(bVar1,(short)DAT_00f533);
      uVar2 = lib_sub_sat_u8(~bVar1,5);
      uVar3 = lib_mul_u16_shr16(uVar2,0x9999);
      uVar2 = lib_min_u16(uVar3,0x90);
      (&v_ign_angle_cyl)[uVar4] = uVar2;
      uVar4 = uVar4 + 1;
    } while ((short)uVar4 < 4);
  }
  return;
}


/* ---- disassembly ----
0b2d08  mov [-r0],r9
0b2d0a  mov [-r0],r6
0b2d0c  jnb 0xfd38.0xd,0x0b2d7c
0b2d10  jb 0xfd30.0x9,0x0b2d18
0b2d14  jnb 0xfd30.0x8,0x0b2d7c
0b2d18  LAB_0b2d18: movb RL4,0xe166
0b2d1c  movb 0xe14b,RL4
0b2d20  movb 0xe14a,RL4
0b2d24  movb 0xe149,RL4
0b2d28  movb RL5,0xe166
0b2d2c  movb 0xe14c,RL5
0b2d30  bset 0xfd38.0xc
0b2d32  movb RL3,0xe166
0b2d36  movb 0xe147,RL3
0b2d3a  mov r9,#0x0
0b2d3c  LAB_0b2d3c: movb RL6,0xe166
0b2d40  cplb RL6
0b2d42  movb [r9+#0xf52f],RL6
0b2d46  movb RL4,RL6
0b2d48  cplb RL4
0b2d4a  movbz r12,RL4
0b2d4c  movbs r13,0xf533
0b2d50  calls 0x098516
0b2d54  cplb RL4
0b2d56  movbz r12,RL4
0b2d58  mov r13,#0x5
0b2d5a  calls 0x099064
0b2d5e  movbz r12,RL4
0b2d60  mov r13,#0x9999
0b2d64  calls 0x098c20
0b2d68  mov r12,r4
0b2d6a  mov r13,#0x90
0b2d6e  calls 0x0989c6
0b2d72  movb [r9+#0xf534],RL4
0b2d76  add r9,#0x1
0b2d78  cmp r9,#0x4
0b2d7a  jmpr cc_SLT,0x0b2d3c
0b2d7c  LAB_0b2d7c: mov r6,[r0+]
0b2d7e  mov r9,[r0+]
0b2d80  rets
*/
