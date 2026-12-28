// cam_overlap_calc @ 0bfa04  (48 bytes)

/* compute valve overlap D404/D40A = ((c10B+c10A)/2 + 200) - ex_pos - in_pos clamped 0..455 */

void cam_overlap_calc(void)

{
  v_cam_overlap =
       lib_clamp_s16(((((ushort)(byte)c_cam_overlap_const_a + (ushort)c_vvt_ex_bp_last._1_1_ >> 1) +
                      200) - (ushort)v_cam_ex_pos_filt) - (ushort)v_cam_in_pos_filt,0,0x1c7);
  v_cam_overlap_copy = v_cam_overlap;
  return;
}


/* ---- disassembly ----
0bfa04  movbz r12,0x10b
0bfa08  movbz r13,0x10a
0bfa0c  add r12,r13
0bfa0e  shr r12,#0x1
0bfa10  add r12,#0xc8
0bfa14  movbz r13,0xd552
0bfa18  sub r12,r13
0bfa1a  movbz r13,0xd41e
0bfa1e  sub r12,r13
0bfa20  mov r13,#0x0
0bfa22  mov r14,#0x1c7
0bfa26  calls 0x0a4756
0bfa2a  mov 0xd404,r4
0bfa2e  mov 0xd40a,r4
0bfa32  rets
*/
