// cam_ex_edge_decode @ 0bcb06  (126 bytes)

/* Exhaust cam event 9 helper (0de0a2): decodes CC11 v_cam_ex_angle*10/6 + RPM comp 0x6FA0 + ofs
   0xF186A + 0x168 -> inverted 255-x in 0xCC96 */

void cam_ex_edge_decode(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  char cVar4;
  short sVar5;
  ushort uVar6;
  
  uVar6 = v_cam_crk_flags;
  DAT_00cc97 = (char)((uVar6 & 0x10) >> 4);
  uVar2 = DAT_00f97a;
  uVar3 = DAT_00f97c;
  DAT_00cc98 = uVar2;
  DAT_00cc9a = uVar3;
  uVar6 = v_cam_ex_angle;
  if (0x240 < uVar6) {
    uVar6 = uVar6 - 0x240;
  }
  sVar5 = lib_muldiv_u16_rnd_sat(uVar6,10,6);
  uVar1 = v_rpm_u8;
  cVar4 = lib_map1d_u8_x8(0x6fa0,uVar1);
  cVar4 = lib_clamp_s16(c_cam_ex_edge_ofs + sVar5 + (short)(char)(cVar4 + -0x80) + 0x168,0,0xff);
  v_cam_ex_angle_raw = -1 - cVar4;
  return;
}


/* ---- disassembly ----
0bcb06  mov [-r0],r9
0bcb08  mov [-r0],r8
0bcb0a  mov [-r0],r7
0bcb0c  mov [-r0],r6
0bcb0e  movb RL4,#0x0
0bcb10  bmov r4.0x0,0xfda6.0x4
0bcb14  movb 0xcc97,RL4
0bcb18  mov r4,0xf97a
0bcb1c  mov r5,0xf97c
0bcb20  mov 0xcc98,r4
0bcb24  mov 0xcc9a,r5
0bcb28  mov r8,0xf97e
0bcb2c  cmp r8,#0x240
0bcb30  jmpr cc_ULE,0x0bcb36
0bcb32  sub r8,#0x240
0bcb36  LAB_0bcb36: mov r12,r8
0bcb38  mov r13,#0xa
0bcb3a  mov r14,#0x6
0bcb3c  calls 0x098794
0bcb40  mov r9,r4
0bcb42  mov r12,#0x6fa0
0bcb46  movbz r13,0xe2c0
0bcb4a  calls 0x0979ca
0bcb4e  movb RL6,RL4
0bcb50  subb RL6,#0x80
0bcb54  mov r7,0x186a
0bcb58  add r7,r9
0bcb5a  movbs r4,RL6
0bcb5c  add r7,r4
0bcb5e  add r7,#0x168
0bcb62  mov r12,r7
0bcb64  mov r13,#0x0
0bcb66  mov r14,#0xff
0bcb6a  calls 0x0989e8
0bcb6e  mov r7,r4
0bcb70  mov r4,#0xff
0bcb74  sub r4,r7
0bcb76  movb 0xcc96,RL4
0bcb7a  mov r6,[r0+]
0bcb7c  mov r7,[r0+]
0bcb7e  mov r8,[r0+]
0bcb80  mov r9,[r0+]
0bcb82  rets
*/
