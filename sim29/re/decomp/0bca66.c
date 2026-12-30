// cam_in_edge_decode @ 0bca66  (160 bytes)

/* Intake cam event 10 helper (0de038): decodes CC10 v_cam_in_angle*10/6 (0.375 degCA/LSB) + RPM
   comp 0x6F98 + ofs 0xF186C -> 0xCB80, snaps load 0xCB72 */

void cam_in_edge_decode(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  char cVar4;
  undefined1 uVar5;
  short sVar6;
  ushort uVar7;
  
  uVar7 = v_cam_crk_flags;
  DAT_00cb81 = (char)((uVar7 & 4) >> 2);
  uVar1 = DAT_00f96a;
  uVar2 = DAT_00f96c;
  DAT_00cb82 = uVar1;
  DAT_00cb84 = uVar2;
  uVar7 = v_cam_in_angle;
  if (0x240 < uVar7) {
    uVar7 = uVar7 - 0x240;
  }
  sVar6 = lib_muldiv_u16_rnd_sat(uVar7,10,6);
  uVar5 = v_rpm_u8;
  cVar4 = lib_map1d_u8_x8(0x6f98,uVar5);
  uVar5 = lib_clamp_s16(c_cam_in_edge_ofs + sVar6 + (short)(char)(cVar4 + -0x80) + -0xa0,0,0xff);
  v_cam_in_angle_raw = uVar5;
  uVar1 = v_tq_air_charge_sp;
  v_cam_load = uVar1;
  uVar7 = DAT_00fd20;
  if (((uVar7 & 0x80) == 0) && (uVar7 = DAT_00fd20, (uVar7 & 0x100) == 0)) {
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf;
  }
  else {
    uVar7 = PSW;
    PSW = uVar7 | 0x40;
  }
  uVar1 = v_cam_flags_b;
  uVar3 = PSW;
  uVar7 = v_cam_flags_b;
  v_cam_flags_b = uVar7 & 0xff7f | ((uVar3 & 0x40) >> 6) << 7;
  DAT_00e1ad = 0;
  uVar1 = v_cam_flags_b;
  uVar3 = v_mon_flags_fd5c;
  uVar7 = v_cam_flags_b;
  v_cam_flags_b = uVar7 & 0xf7ff | ((uVar3 & 0x1000) >> 0xc) << 0xb;
  return;
}


/* ---- disassembly ----
0bca66  mov [-r0],r9
0bca68  mov [-r0],r8
0bca6a  mov [-r0],r7
0bca6c  mov [-r0],r6
0bca6e  movb RL4,#0x0
0bca70  bmov r4.0x0,0xfda6.0x2
0bca74  movb 0xcb81,RL4
0bca78  mov r4,0xf96a
0bca7c  mov r5,0xf96c
0bca80  mov 0xcb82,r4
0bca84  mov 0xcb84,r5
0bca88  mov r8,0xf972
0bca8c  cmp r8,#0x240
0bca90  jmpr cc_ULE,0x0bca96
0bca92  sub r8,#0x240
0bca96  LAB_0bca96: mov r12,r8
0bca98  mov r13,#0xa
0bca9a  mov r14,#0x6
0bca9c  calls 0x098794
0bcaa0  mov r9,r4
0bcaa2  mov r12,#0x6f98
0bcaa6  movbz r13,0xe2c0
0bcaaa  calls 0x0979ca
0bcaae  movb RL6,RL4
0bcab0  subb RL6,#0x80
0bcab4  mov r7,0x186c
0bcab8  add r7,r9
0bcaba  movbs r4,RL6
0bcabc  add r7,r4
0bcabe  sub r7,#0xa0
0bcac2  mov r12,r7
0bcac4  mov r13,#0x0
0bcac6  mov r14,#0xff
0bcaca  calls 0x0989e8
0bcace  mov r8,r4
0bcad0  mov r4,r8
0bcad2  movb 0xcb80,RL4
0bcad6  mov r4,0xd3e2
0bcada  mov 0xcb72,r4
0bcade  jb 0xfd20.0x7,0x0bcaea
0bcae2  jmpr cc_UC,0x0bcae4
0bcae4  LAB_0bcae4: jb 0xfd20.0x8,0x0bcaea
0bcae8  jmpr cc_UC,0x0bcaee
0bcaea  LAB_0bcaea: bset 0xff10.0x6
0bcaec  jmpr cc_UC,0x0bcaf0
0bcaee  LAB_0bcaee: bclr 0xff10.0x6
0bcaf0  LAB_0bcaf0: bmov 0xfd42.0x7,0xff10.0x6
0bcaf4  movb 0xe1ad,0xff1c
0bcaf8  bmov 0xfd42.0xb,0xfd5c.0xc
0bcafc  mov r6,[r0+]
0bcafe  mov r7,[r0+]
0bcb00  mov r8,[r0+]
0bcb02  mov r9,[r0+]
0bcb04  rets
*/
