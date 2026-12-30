// cam_fullload_mode_chk @ 0b868c  (42 bytes)

/* VVT coordinator (0bd1ea): set full-load flag 0xFD40.1 when pedal 0xE2D7 > step1d(0x92E8E, rpm)
   (230 = 90.2%); read mode 0xE198 = step1d(0x92E96, 0xE0E3) (match S75 0c15b6) */

void cam_fullload_mode_chk(void)

{
  undefined2 uVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  undefined1 uVar5;
  
  uVar1 = v_rpm_u16;
  bVar4 = lib_step1d_u8_x16(0x6e8e,uVar1);
  bVar2 = v_pedal_u8;
  if (bVar4 < bVar2) {
    uVar3 = v_cam_flags_a;
    v_cam_flags_a = uVar3 | 2;
  }
  else {
    uVar3 = v_cam_flags_a;
    v_cam_flags_a = uVar3 & 0xfffd;
  }
  uVar5 = DAT_00e0e3;
  uVar5 = lib_step1d_u8_x8(0x6e96,uVar5);
  v_cam_mode_sel = uVar5;
  return;
}


/* ---- disassembly ----
0b868c  mov r12,#0x6e8e
0b8690  mov r13,0xd198
0b8694  calls 0x0982fc
0b8698  cmpb RL4,0xe2d7
0b869c  jmpr cc_NC,0x0b86a2
0b869e  bset 0xfd40.0x1
0b86a0  jmpr cc_UC,0x0b86a4
0b86a2  LAB_0b86a2: bclr 0xfd40.0x1
0b86a4  LAB_0b86a4: mov r12,#0x6e96
0b86a8  movbz r13,0xe0e3
0b86ac  calls 0x09836c
0b86b0  movb 0xe198,RL4
0b86b4  rets
*/
