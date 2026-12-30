// fuel_tc_ect_params @ 0dc6a8  (82 bytes)

/* slow slot (0d394c) & 0dc790: updates 4 ECT-dependent wall-film base decay/gain parameters
   0xE3AB..0xE3AE from split1d tables (axis 0xF5607) */

void fuel_tc_ect_params(void)

{
  undefined1 uVar1;
  
  uVar1 = v_ect;
  lib_axis_set_a_u8(0x1607,0x3d,uVar1);
  uVar1 = lib_split1d_u8(0x2da6,0x3f);
  DAT_00e3ab = uVar1;
  uVar1 = lib_split1d_u8(0x2d8e,0x3f);
  DAT_00e3ac = uVar1;
  uVar1 = lib_split1d_u8(0x32d2,0x3d);
  DAT_00e3ad = uVar1;
  uVar1 = lib_split1d_u8(0x32ba,0x3d);
  DAT_00e3ae = uVar1;
  return;
}


/* ---- disassembly ----
0dc6a8  mov r12,#0x1607
0dc6ac  mov r13,#0x3d
0dc6b0  movbz r14,0xe30e
0dc6b4  calls 0x0973ea
0dc6b8  mov r12,#0x2da6
0dc6bc  mov r13,#0x3f
0dc6c0  calls 0x0975ec
0dc6c4  movb 0xe3ab,RL4
0dc6c8  mov r12,#0x2d8e
0dc6cc  mov r13,#0x3f
0dc6d0  calls 0x0975ec
0dc6d4  movb 0xe3ac,RL4
0dc6d8  mov r12,#0x32d2
0dc6dc  mov r13,#0x3d
0dc6e0  calls 0x0975ec
0dc6e4  movb 0xe3ad,RL4
0dc6e8  mov r12,#0x32ba
0dc6ec  mov r13,#0x3d
0dc6f0  calls 0x0975ec
0dc6f4  movb 0xe3ae,RL4
0dc6f8  rets
*/
