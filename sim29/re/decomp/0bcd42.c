// cam_overlap_calc @ 0bcd42  (60 bytes)

/* Computes valve overlap (((0xF1866+0xF1865)/2 + 200) - ex - in) clamped [-310,455] -> 0xCB6E/70/74
   (S75 twin 0bfa04) */

void cam_overlap_calc(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  
  bVar2 = v_cam_ex_angle_act;
  bVar1 = v_cam_in_angle_act;
  uVar3 = lib_clamp_s16(((((ushort)(byte)c_cam_overlap_ofs_b + (ushort)c_cam_overlap_ofs_a >> 1) +
                         200) - (ushort)bVar2) - (ushort)bVar1,0xfeca,0x1c7);
  v_cam_overlap = uVar3;
  DAT_00cb70 = uVar3;
  DAT_00cb74 = uVar3;
  return;
}


/* ---- disassembly ----
0bcd42  mov [-r0],r9
0bcd44  movbz r9,0x1866
0bcd48  movbz r4,0x1865
0bcd4c  add r9,r4
0bcd4e  shr r9,#0x1
0bcd50  add r9,#0xc8
0bcd54  movbz r4,0xcca8
0bcd58  sub r9,r4
0bcd5a  movbz r4,0xcb92
0bcd5e  sub r9,r4
0bcd60  mov r12,r9
0bcd62  mov r13,#0xfeca
0bcd66  mov r14,#0x1c7
0bcd6a  calls 0x0989e8
0bcd6e  mov 0xcb6e,r4
0bcd72  mov 0xcb70,r4
0bcd76  mov 0xcb74,r4
0bcd7a  mov r9,[r0+]
0bcd7c  rets
*/
