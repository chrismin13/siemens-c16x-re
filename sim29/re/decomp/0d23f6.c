// io_starter_crank_start @ 0d23f6  (70 bytes)

/* Crank-start hook (0ddd88): sets 0xFD70.14, loads max crank time 0xE300 (0xF7412), crank-exit RPM
   0xD256 (0xFBCB2: 1200..700 rpm), and hold delay 0xD258 (0xF73FE: 2.0..0.1 s Focus, 1.0 s warm
   Caterham) */

void io_starter_crank_start(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  
  uVar1 = DAT_00fd70;
  DAT_00fd70 = uVar1 | 0x4000;
  uVar1 = DAT_00fd70;
  DAT_00fd70 = uVar1 & 0x7fff;
  uVar2 = v_ect_at_start;
  lib_axis_set_a_u8(0x15fc,0x3d,uVar2);
  uVar2 = lib_split1d_u8(0x3412,0x3d);
  DAT_00e300 = uVar2;
  uVar3 = lib_split1d_u16(0x3cb2,0x3e);
  v_starter_exit_rpm = uVar3;
  uVar3 = lib_split1d_u16(0x33fe,0x3d);
  v_starter_hold_cnt = uVar3;
  return;
}


/* ---- disassembly ----
0d23f6  bset 0xfd70.0xe
0d23f8  bclr 0xfd70.0xf
0d23fa  mov r12,#0x15fc
0d23fe  mov r13,#0x3d
0d2402  movbz r14,0xe310
0d2406  calls 0x0973ea
0d240a  mov r12,#0x3412
0d240e  mov r13,#0x3d
0d2412  calls 0x0975ec
0d2416  movb 0xe300,RL4
0d241a  mov r12,#0x3cb2
0d241e  mov r13,#0x3e
0d2422  calls 0x0975b4
0d2426  mov 0xd256,r4
0d242a  mov r12,#0x33fe
0d242e  mov r13,#0x3d
0d2432  calls 0x0975b4
0d2436  mov 0xd258,r4
0d243a  rets
*/
