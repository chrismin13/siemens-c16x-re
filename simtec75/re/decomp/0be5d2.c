// cam_park_target @ 0be5d2  (62 bytes)

/* 1 s task 0x7A: looks up oil-temp (741C9) park target offsets 777A2 (in) / 7779A (ex, both flat 0)
   -> 0xD514/0xD648 */

void cam_park_target(void)

{
  lib_axis_set_a_u8(0x1c9,0x1d,v_oil_temp);
  if (v_cam_in_struct == '\0') {
    v_cam_in_park = lib_split1d_u8(0x37a2,0x1d);
  }
  if (v_cam_ex_struct == '\0') {
    v_cam_ex_park = lib_split1d_u8(0x379a,0x1d);
  }
  return;
}


/* ---- disassembly ----
0be5d2  mov r12,#0x1c9
0be5d6  mov r13,#0x1d
0be5da  movbz r14,0xcb19
0be5de  calls 0x0a3002
0be5e2  movb RL1,0xd40c
0be5e6  jmpr cc_NE,0x0be5f8
0be5e8  mov r12,#0x37a2
0be5ec  mov r13,#0x1d
0be5f0  calls 0x0a3168
0be5f4  movb 0xd514,RL4
0be5f8  LAB_0be5f8: movb RL1,0xd540
0be5fc  jmpr cc_NE,0x0be60e
0be5fe  mov r12,#0x379a
0be602  mov r13,#0x1d
0be606  calls 0x0a3168
0be60a  movb 0xd648,RL4
0be60e  LAB_0be60e: rets
*/
