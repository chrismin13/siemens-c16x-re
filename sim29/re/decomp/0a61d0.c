// can_rx_ipc_defaults @ 0a61d0  (182 bytes)

/* Resets all IPC/BCM/cruise-switch RX signals (0x190/0x433/0x430/0x275) in 0xC946/48/4A/4C/60 and
   0xE0A6/A7/A8 to safe timeout defaults */

void can_rx_ipc_defaults(void)

{
  ushort uVar1;
  
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xfffd;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xfff7;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xffbf;
  DAT_00c94c = 0;
  DAT_00e0a6 = 0;
  v_can_fuel_level = 0xff;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xffef;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 | 0x1000;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xffef;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xf7ff;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xbfff;
  DAT_00c960 = 0x3fff;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xfeff;
  uVar1 = v_can_rx_flags_c;
  v_can_rx_flags_c = uVar1 & 0xffdf;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xfffe;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xfffd;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xfffb;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 | 0x80;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xbfff;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 | 0x8000;
  uVar1 = v_can_rx_flags_c;
  v_can_rx_flags_c = uVar1 | 1;
  uVar1 = v_can_rx_flags_c;
  v_can_rx_flags_c = uVar1 | 2;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xffdf;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 | 0x80;
  DAT_00e0a8 = 0;
  return;
}


/* ---- disassembly ----
0a61d0  mov r4,#0xfffd
0a61d4  and 0xc946,r4
0a61d8  mov r4,#0xfff7
0a61dc  and 0xc946,r4
0a61e0  mov r4,#0xffbf
0a61e4  and 0xc946,r4
0a61e8  mov 0xc94c,0xff1c
0a61ec  movb 0xe0a6,0xff1c
0a61f0  movb 0xe0a7,0xff1e
0a61f4  mov r4,#0xffef
0a61f8  and 0xc946,r4
0a61fc  mov r4,#0x1000
0a6200  or 0xc948,r4
0a6204  mov r4,#0xffef
0a6208  and 0xc948,r4
0a620c  mov r4,#0xf7ff
0a6210  and 0xc948,r4
0a6214  mov r4,#0xbfff
0a6218  and 0xc946,r4
0a621c  mov r4,#0x3fff
0a6220  mov 0xc960,r4
0a6224  mov r5,#0xfeff
0a6228  and 0xc946,r5
0a622c  mov r2,#0xffdf
0a6230  and 0xc94a,r2
0a6234  mov r2,#0xfffe
0a6238  and 0xc948,r2
0a623c  mov r2,#0xfffd
0a6240  and 0xc948,r2
0a6244  mov r2,#0xfffb
0a6248  and 0xc948,r2
0a624c  mov r2,#0x80
0a6250  or 0xc948,r2
0a6254  mov r2,#0xbfff
0a6258  and 0xc948,r2
0a625c  mov r2,#0x8000
0a6260  or 0xc948,r2
0a6264  mov r2,#0x1
0a6266  or 0xc94a,r2
0a626a  mov r2,#0x2
0a626c  or 0xc94a,r2
0a6270  mov r2,#0xffdf
0a6274  and 0xc946,r2
0a6278  mov r2,#0x80
0a627c  or 0xc946,r2
0a6280  movb 0xe0a8,0xff1c
0a6284  rets
*/
