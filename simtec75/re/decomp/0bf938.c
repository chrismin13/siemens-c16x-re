// cam_ex_edge_decode @ 0bf938  (130 bytes)

/* decode exhaust cam CC14 edge tooth+offset to inverted 0.375 degCA angle D542 with coolant comp
   91CBE */

void cam_ex_edge_decode(void)

{
  char cVar1;
  ushort uVar2;
  
  DAT_00d543 = (undefined1)((v_crk_flags2 & 0x40) >> 6);
  DAT_00d544 = v_camex_edge_stamp;
  DAT_00d546 = DAT_00f74c;
  uVar2 = (ushort)v_camex_edge_tooth;
  if (0x3c < uVar2) {
    uVar2 = uVar2 - 0x3c;
  }
  v_cam_ex_edge_raw = (ushort)(v_camex_edge_ofs << 4) / DAT_00f748 + uVar2 * 0x10;
  cVar1 = lib_map1d_u8_x8(0x9cbe,v_ect);
  cVar1 = lib_clamp_s16(c_cam_ex_edge_ofs + v_cam_ex_edge_raw + (short)(char)(cVar1 + -0x80) + 0x168
                        ,0,0xff);
  v_cam_ex_pos_raw = -1 - cVar1;
  return;
}


/* ---- disassembly ----
0bf938  mov [-r0],r6
0bf93a  movb RL1,#0x0
0bf93c  bmov r1.0x0,0xfd8e.0x6
0bf940  movb 0xd543,RL1
0bf944  mov r12,0xf74a
0bf948  mov r13,0xf74c
0bf94c  mov 0xd544,r12
0bf950  mov 0xd546,r13
0bf954  movbz r14,0xcd42
0bf958  mov r13,0xf748
0bf95c  mov r12,0xf746
0bf960  cmp r14,#0x3c
0bf964  jmpr cc_ULE,0x0bf96a
0bf966  sub r14,#0x3c
0bf96a  LAB_0bf96a: shl r14,#0x4
0bf96c  shl r12,#0x4
0bf96e  mov 0xfe0e,r12
0bf972  divu r13
0bf974  mov r12,0xfe0e
0bf978  add r12,r14
0bf97a  mov 0xd408,r12
0bf97e  mov r12,#0x9cbe
0bf982  movbz r13,0xcb55
0bf986  calls 0x0a349a
0bf98a  movb RL6,RL4
0bf98c  subb RL6,#0x80
0bf990  mov r12,0x8ea
0bf994  add r12,0xd408
0bf998  movbs r6,RL6
0bf99a  add r12,r6
0bf99c  add r12,#0x168
0bf9a0  mov r13,#0x0
0bf9a2  mov r14,#0xff
0bf9a6  calls 0x0a4756
0bf9aa  mov r12,r4
0bf9ac  mov r6,#0xff
0bf9b0  sub r6,r12
0bf9b2  movb 0xd542,RL6
0bf9b6  mov r6,[r0+]
0bf9b8  rets
*/
