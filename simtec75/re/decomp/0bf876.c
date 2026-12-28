// cam_in_edge_decode @ 0bf876  (126 bytes)

/* decode intake cam CC13 edge tooth+offset to 0.375 degCA angle D40E with coolant comp 91CB6 */

void cam_in_edge_decode(void)

{
  char cVar1;
  ushort uVar2;
  
  DAT_00d40f = (byte)((ushort)v_crk_flags >> 8) & 1;
  DAT_00d410 = v_camin_edge_stamp;
  DAT_00d412 = DAT_00f73e;
  uVar2 = (ushort)v_camin_edge_tooth;
  if (0x3c < uVar2) {
    uVar2 = uVar2 - 0x3c;
  }
  v_cam_in_edge_raw = (ushort)(v_camin_edge_ofs << 4) / DAT_00f73a + uVar2 * 0x10;
  cVar1 = lib_map1d_u8_x8(0x9cb6,v_ect);
  v_cam_in_pos_raw =
       lib_clamp_s16(c_cam_in_edge_ofs + v_cam_in_edge_raw + (short)(char)(cVar1 + -0x80) + -0xa0,0,
                     0xff);
  return;
}


/* ---- disassembly ----
0bf876  mov [-r0],r6
0bf878  movb RL1,#0x0
0bf87a  bmov r1.0x0,0xfd8c.0x8
0bf87e  movb 0xd40f,RL1
0bf882  mov r12,0xf73c
0bf886  mov r13,0xf73e
0bf88a  mov 0xd410,r12
0bf88e  mov 0xd412,r13
0bf892  movbz r14,0xcd3f
0bf896  mov r13,0xf73a
0bf89a  mov r12,0xf738
0bf89e  cmp r14,#0x3c
0bf8a2  jmpr cc_ULE,0x0bf8a8
0bf8a4  sub r14,#0x3c
0bf8a8  LAB_0bf8a8: shl r14,#0x4
0bf8aa  shl r12,#0x4
0bf8ac  mov 0xfe0e,r12
0bf8b0  divu r13
0bf8b2  mov r12,0xfe0e
0bf8b6  add r12,r14
0bf8b8  mov 0xd406,r12
0bf8bc  mov r12,#0x9cb6
0bf8c0  movbz r13,0xcb55
0bf8c4  calls 0x0a349a
0bf8c8  movb RL6,RL4
0bf8ca  subb RL6,#0x80
0bf8ce  mov r12,0x8ec
0bf8d2  add r12,0xd406
0bf8d6  movbs r6,RL6
0bf8d8  add r12,r6
0bf8da  sub r12,#0xa0
0bf8de  mov r13,#0x0
0bf8e0  mov r14,#0xff
0bf8e4  calls 0x0a4756
0bf8e8  mov r12,r4
0bf8ea  mov r6,r12
0bf8ec  movb 0xd40e,RL6
0bf8f0  mov r6,[r0+]
0bf8f2  rets
*/
