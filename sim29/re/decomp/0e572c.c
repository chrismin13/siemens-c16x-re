// can_isotp_reset @ 0e572c  (64 bytes)

/* Reset ISO-TP state machine to idle: clears timer 0xF7E4, state 0xC102, lengths 0xC0FC/0xC0FE,
   counters 0xC054..0xC05B, flags 0xFD06.1..3, resets buf ptrs 0xC0F4/0xC0F6=0xC170, room
   0xC0FA=0x88 (S75 0994da) */

void can_isotp_reset(void)

{
  ushort uVar1;
  
  DAT_00f7e4 = 0;
  v_isotp_state = 0;
  v_kwp_msg_len = 0;
  DAT_00c0fe = 0;
  DAT_00c0fa = 0x88;
  v_kwp_buf_ptr = 0xc170;
  v_kwp_rx_ptr_sav = 0xc170;
  DAT_00c055 = 0;
  DAT_00c05a = 0;
  DAT_00c056 = 0;
  DAT_00c05b = 0;
  uVar1 = v_kwp_flags;
  v_kwp_flags = uVar1 & 0xfffd;
  uVar1 = v_kwp_flags;
  v_kwp_flags = uVar1 & 0xfffb;
  uVar1 = v_kwp_flags;
  v_kwp_flags = uVar1 & 0xfff7;
  DAT_00c054 = 0;
  return;
}


/* ---- disassembly ----
0e572c  mov 0xf7e4,0xff1c
0e5730  mov 0xc102,0xff1c
0e5734  mov 0xc0fc,0xff1c
0e5738  mov 0xc0fe,0xff1c
0e573c  mov r4,#0x88
0e5740  mov 0xc0fa,r4
0e5744  mov r5,#0xc170
0e5748  mov 0xc0f6,r5
0e574c  mov 0xc0f4,r5
0e5750  movb 0xc055,0xff1c
0e5754  movb 0xc05a,0xff1c
0e5758  movb 0xc056,0xff1c
0e575c  movb 0xc05b,0xff1c
0e5760  bclr 0xfd06.0x1
0e5762  bclr 0xfd06.0x2
0e5764  bclr 0xfd06.0x3
0e5766  movb 0xc054,0xff1c
0e576a  rets
*/
