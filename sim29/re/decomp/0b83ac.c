// cam_start_init @ 0b83ac  (30 bytes)

/* Engine-start init (0bd074): load 100 ms post-start delay timer 0xF822 = step1d(0x92E7E,
   oil_temp), clear 0xFD40.0, load rev countdown 0xE197 = 0xF1DD8 (35) */

void cam_start_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = DAT_00e2d4;
  uVar2 = lib_step1d_u8_x8(0x6e7e,uVar1);
  DAT_00f822 = uVar2 & 0xff;
  uVar2 = v_cam_flags_a;
  v_cam_flags_a = uVar2 & 0xfffe;
  v_cam_start_rev_cnt = c_cam_start_revs;
  return;
}


/* ---- disassembly ----
0b83ac  mov r12,#0x6e7e
0b83b0  movbz r13,0xe2d4
0b83b4  calls 0x09836c
0b83b8  movbz r4,RL4
0b83ba  mov 0xf822,r4
0b83be  bclr 0xfd40.0x0
0b83c0  movb RL4,0x1dd8
0b83c4  movb 0xe197,RL4
0b83c8  rets
*/
