// cam_catheat_ofs_init @ 0c0e54  (110 bytes)

/* lookup post-start/cat-heat cam angle offsets (D520/D522, D654/D656) vs start coolant CB57 */

void cam_catheat_ofs_init(void)

{
  short sVar1;
  
  lib_axis_set_a_u8(0x175,0x1d,v_ect_start);
  if (v_cam_in_struct == '\0') {
    sVar1 = lib_split1d_u16(0x650,0x1e);
    v_cam_in_catheat_idle = sVar1 + -0xa0;
    sVar1 = lib_split1d_u16(0x670,0x1e);
    v_cam_in_catheat_pl = sVar1 + -0xa0;
  }
  if (v_cam_ex_struct == '\0') {
    sVar1 = lib_split1d_u16(0x640,0x1e);
    v_cam_ex_catheat_idle = sVar1 + -0xa0;
    sVar1 = lib_split1d_u16(0x660,0x1e);
    v_cam_ex_catheat_pl = sVar1 + -0xa0;
  }
  return;
}


/* ---- disassembly ----
0c0e54  mov r12,#0x175
0c0e58  mov r13,#0x1d
0c0e5c  movbz r14,0xcb57
0c0e60  calls 0x0a3002
0c0e64  movb RL1,0xd40c
0c0e68  jmpr cc_NE,0x0c0e92
0c0e6a  mov r12,#0x650
0c0e6e  mov r13,#0x1e
0c0e72  calls 0x0a31a0
0c0e76  sub r4,#0xa0
0c0e7a  mov 0xd520,r4
0c0e7e  mov r12,#0x670
0c0e82  mov r13,#0x1e
0c0e86  calls 0x0a31a0
0c0e8a  sub r4,#0xa0
0c0e8e  mov 0xd522,r4
0c0e92  LAB_0c0e92: movb RL1,0xd540
0c0e96  jmpr cc_NE,0x0c0ec0
0c0e98  mov r12,#0x640
0c0e9c  mov r13,#0x1e
0c0ea0  calls 0x0a31a0
0c0ea4  sub r4,#0xa0
0c0ea8  mov 0xd654,r4
0c0eac  mov r12,#0x660
0c0eb0  mov r13,#0x1e
0c0eb4  calls 0x0a31a0
0c0eb8  sub r4,#0xa0
0c0ebc  mov 0xd656,r4
0c0ec0  LAB_0c0ec0: rets
*/
