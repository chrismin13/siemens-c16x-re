// cam_catheat_ofs_init @ 0bd404  (114 bytes)

/* Start-coolant lookup of catalyst-heating cam offsets 0xCC88/8A (in) & 0xCD9E/A0 (ex) from
   0xF69E8..0xF6A18 (all 0 in cal; S75 twin 0c0e54) */

void cam_catheat_ofs_init(void)

{
  char cVar1;
  undefined1 uVar2;
  short sVar3;
  
  uVar2 = v_ect_at_start;
  lib_axis_set_a_u8(0x15e5,0x3d,uVar2);
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    sVar3 = lib_split1d_u16(0x29f8,0x3d);
    DAT_00cc88 = sVar3 + -0xa0;
    sVar3 = lib_split1d_u16(0x2a18,0x3d);
    DAT_00cc8a = sVar3 + -0xa0;
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    sVar3 = lib_split1d_u16(0x29e8,0x3d);
    DAT_00cd9e = sVar3 + -0xa0;
    sVar3 = lib_split1d_u16(0x2a08,0x3d);
    DAT_00cda0 = sVar3 + -0xa0;
  }
  return;
}


/* ---- disassembly ----
0bd404  mov r12,#0x15e5
0bd408  mov r13,#0x3d
0bd40c  movbz r14,0xe310
0bd410  calls 0x0973ea
0bd414  movb RL4,0xcb7e
0bd418  cmpb RL4,#0x0
0bd41a  jmpr cc_NE,0x0bd444
0bd41c  mov r12,#0x29f8
0bd420  mov r13,#0x3d
0bd424  calls 0x0975b4
0bd428  sub r4,#0xa0
0bd42c  mov 0xcc88,r4
0bd430  mov r12,#0x2a18
0bd434  mov r13,#0x3d
0bd438  calls 0x0975b4
0bd43c  sub r4,#0xa0
0bd440  mov 0xcc8a,r4
0bd444  LAB_0bd444: movb RL4,0xcc94
0bd448  cmpb RL4,#0x0
0bd44a  jmpr cc_NE,0x0bd474
0bd44c  mov r12,#0x29e8
0bd450  mov r13,#0x3d
0bd454  calls 0x0975b4
0bd458  sub r4,#0xa0
0bd45c  mov 0xcd9e,r4
0bd460  mov r12,#0x2a08
0bd464  mov r13,#0x3d
0bd468  calls 0x0975b4
0bd46c  sub r4,#0xa0
0bd470  mov 0xcda0,r4
0bd474  LAB_0bd474: rets
*/
