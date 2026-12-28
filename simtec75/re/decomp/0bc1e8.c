// cam_start_init @ 0bc1e8  (62 bytes)

/* crank->run init: loads 100 ms timer 0xF666 from 6x6 ECT x oil delay map 75A5A (1.0..5.0 s),
   clears FD4E.6, loads startup rev countdown 0xC941 = 702CB (32) */

void cam_start_init(void)

{
  byte bVar1;
  
  lib_axis_set_a_u8(0x15e,0x1d,v_ect);
  lib_axis_set_b_u8(0x165,0x1d,v_oil_temp);
  bVar1 = lib_split2d_u8(0x1a5a,0x1d);
  v_cam_enable_delay = (ushort)bVar1;
  v_idle_cl_flags = v_idle_cl_flags & 0xffbf;
  DAT_00c941 = c_cam_start_rev_cnt;
  return;
}


/* ---- disassembly ----
0bc1e8  mov r12,#0x15e
0bc1ec  mov r13,#0x1d
0bc1f0  movbz r14,0xcb55
0bc1f4  calls 0x0a3002
0bc1f8  mov r12,#0x165
0bc1fc  mov r13,#0x1d
0bc200  movbz r14,0xcb19
0bc204  calls 0x0a3058
0bc208  mov r12,#0x1a5a
0bc20c  mov r13,#0x1d
0bc210  calls 0x0a31d8
0bc214  movbz r12,RL4
0bc216  mov 0xf666,r12
0bc21a  bclr 0xfd4e.0x6
0bc21c  movb RL1,0x2cb
0bc220  movb 0xc941,RL1
0bc224  rets
*/
