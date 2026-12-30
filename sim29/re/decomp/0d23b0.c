// io_starter_boot_init @ 0d23b0  (54 bytes)

/* Boot init (0dd90c): resets starter SM 0xE2FF=0, loads max crank time 0xE300 (0xF7412=30 s) and
   warm hold delay 0xD258 (0xF73FE) vs start ECT 0xE310 */

void io_starter_boot_init(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  
  v_starter_state = 0;
  uVar1 = v_ect_at_start;
  lib_axis_set_a_u8(0x15fc,0x3d,uVar1);
  uVar1 = lib_split1d_u8(0x3412,0x3d);
  DAT_00e300 = uVar1;
  uVar2 = lib_split1d_u16(0x33fe,0x3d);
  v_starter_hold_cnt = uVar2;
  return;
}


/* ---- disassembly ----
0d23b0  movb 0xe2ff,0xff1c
0d23b4  mov r12,#0x15fc
0d23b8  mov r13,#0x3d
0d23bc  movbz r14,0xe310
0d23c0  calls 0x0973ea
0d23c4  mov r12,#0x3412
0d23c8  mov r13,#0x3d
0d23cc  calls 0x0975ec
0d23d0  movb 0xe300,RL4
0d23d4  mov r12,#0x33fe
0d23d8  mov r13,#0x3d
0d23dc  calls 0x0975b4
0d23e0  mov 0xd258,r4
0d23e4  rets
*/
