// ign_base_angle @ 0b32be  (120 bytes)

/* 10 ms (0b30dc): base spark map 0xF9562 (16x12 rpm x load) + lambda offset 0xF9622 (8 u8 - 0x80)
   -> 0xE15C (0.375 degCA/LSB, 63 = TDC) */

void ign_base_angle(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar2 = DAT_00d02c;
  lib_axis_set_a_u16(0xffa,0x3d,uVar2);
  uVar4 = lib_split1d_u8(0x1622,0x3e);
  uVar3 = v_rpm_u8;
  lib_axis_set_a_u8(0x12e1,0x3d,uVar3);
  uVar3 = v_air_charge._1_1_;
  lib_axis_set_b_u8(0x1092,0x3d,uVar3);
  uVar5 = lib_split2d_u8(0x1562,0x3e);
  sVar1 = (uVar5 & 0xff) + (uVar4 & 0xff) + -0x80;
  if (sVar1 < 0x100) {
    if (sVar1 < 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = (undefined1)sVar1;
    }
  }
  else {
    uVar3 = 0xff;
  }
  v_ign_base_map_out = uVar3;
  return;
}


/* ---- disassembly ----
0b32be  mov [-r0],r9
0b32c0  mov r12,#0xffa
0b32c4  mov r13,#0x3d
0b32c8  mov r14,0xd02c
0b32cc  calls 0x09749e
0b32d0  mov r12,#0x1622
0b32d4  mov r13,#0x3e
0b32d8  calls 0x0975ec
0b32dc  movbz r9,RL4
0b32de  mov r12,#0x12e1
0b32e2  mov r13,#0x3d
0b32e6  movbz r14,0xe2c0
0b32ea  calls 0x0973ea
0b32ee  mov r12,#0x1092
0b32f2  mov r13,#0x3d
0b32f6  movbz r14,0xd047
0b32fa  calls 0x09738c
0b32fe  mov r12,#0x1562
0b3302  mov r13,#0x3e
0b3306  calls 0x097624
0b330a  movbz r4,RL4
0b330c  add r4,r9
0b330e  sub r4,#0x80
0b3312  mov r9,r4
0b3314  cmp r9,#0xff
0b3318  jmpr cc_SLE,0x0b3322
0b331a  jmpr cc_UC,0x0b331c
0b331c  LAB_0b331c: mov r4,#0xff
0b3320  jmpr cc_UC,0x0b332e
0b3322  LAB_0b3322: cmp r9,#0x0
0b3324  jmpr cc_SGE,0x0b332c
0b3326  jmpr cc_UC,0x0b3328
0b3328  LAB_0b3328: mov r4,#0x0
0b332a  jmpr cc_UC,0x0b332e
0b332c  LAB_0b332c: mov r4,r9
0b332e  LAB_0b332e: movb 0xe15c,RL4
0b3332  mov r9,[r0+]
0b3334  rets
*/
