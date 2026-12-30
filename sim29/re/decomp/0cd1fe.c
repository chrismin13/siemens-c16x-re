// idle_target_boot_init @ 0cd1fe  (226 bytes)

/* Boot init (0dd90c): seeds idle target 0xD1AC (0x935F8), base 0xE2CB (0x935EC), rate limiters
   0xD1BC/BE, moving hyst 0xE2CA, and all 6 cached 2D idle target tables 0xD1C2..CC */

void idle_target_boot_init(void)

{
  short sVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  
  uVar3 = v_ect;
  uVar4 = v_amb_temp;
  uVar5 = lib_map2d_u16_x8y8(0x75f8,uVar3,uVar4);
  v_idle_rpm_target = uVar5;
  uVar3 = v_ect;
  uVar4 = v_amb_temp;
  uVar4 = lib_map2d_u8_x8y8(0x75ec,uVar3,uVar4);
  v_idle_rpm_base_u8 = uVar4;
  sVar1 = v_idle_rpm_target;
  DAT_00d1bc = sVar1 << 2;
  sVar1 = v_idle_psp_boost;
  DAT_00d1be = sVar1 << 2;
  bVar2 = v_idle_rpm_base_u8;
  v_idle_base_err = (ushort)bVar2 << 5;
  DAT_00e2c7 = 0xff;
  uVar4 = lib_add_sat_u8(c_idle_vss_mov_thr,c_idle_vss_mov_hys);
  DAT_00e2ca = uVar4;
  DAT_00e2c9 = 9;
  uVar4 = v_ect;
  lib_axis_set_a_u8(0x159b,0x3d,uVar4);
  uVar4 = v_amb_temp;
  lib_axis_set_b_u8(0x1545,0x3d,uVar4);
  uVar5 = lib_split2d_u16(0x3cd0,0x3e);
  v_idle_tgt_stat_noac = uVar5;
  uVar5 = lib_split2d_u16((short)&DAT_0f1f4a,0x3d);
  v_idle_tgt_stat_ac = uVar5;
  uVar5 = lib_split2d_u16(0x7dc,0x3f);
  v_idle_tgt_mov_noac = uVar5;
  uVar5 = lib_split2d_u16(0x794,0x3f);
  v_idle_tgt_mov_ac = uVar5;
  uVar5 = lib_split2d_u16(0x3d6c,0x3e);
  v_idle_tgt_psp_mov = uVar5;
  uVar5 = lib_split2d_u16(0x3d24,0x3e);
  v_idle_tgt_psp_stat = uVar5;
  return;
}


/* ---- disassembly ----
0cd1fe  mov r12,#0x75f8
0cd202  movbz r13,0xe30e
0cd206  movbz r14,0xe02f
0cd20a  calls 0x097e3e
0cd20e  mov 0xd1ac,r4
0cd212  mov r12,#0x75ec
0cd216  movbz r13,0xe30e
0cd21a  movbz r14,0xe02f
0cd21e  calls 0x0978a6
0cd222  movb 0xe2cb,RL4
0cd226  mov r4,0xd1ac
0cd22a  shl r4,#0x2
0cd22c  mov 0xd1bc,r4
0cd230  mov r5,0xd1b8
0cd234  shl r5,#0x2
0cd236  mov 0xd1be,r5
0cd23a  movbz r2,0xe2cb
0cd23e  shl r2,#0x5
0cd240  mov 0xd1b6,r2
0cd244  movb 0xe2c7,0xff1e
0cd248  movbz r12,0x1d1c
0cd24c  movbz r13,0x1d1d
0cd250  calls 0x09853e
0cd254  movb 0xe2ca,RL4
0cd258  movb RL5,#0x9
0cd25a  movb 0xe2c9,RL5
0cd25e  mov r12,#0x159b
0cd262  mov r13,#0x3d
0cd266  movbz r14,0xe30e
0cd26a  calls 0x0973ea
0cd26e  mov r12,#0x1545
0cd272  mov r13,#0x3d
0cd276  movbz r14,0xe02f
0cd27a  calls 0x09738c
0cd27e  mov r12,#0x3cd0
0cd282  mov r13,#0x3e
0cd286  calls 0x0974f2
0cd28a  mov 0xd1c2,r4
0cd28e  mov r12,#0x1f4a
0cd292  mov r13,#0x3d
0cd296  calls 0x0974f2
0cd29a  mov 0xd1c4,r4
0cd29e  mov r12,#0x7dc
0cd2a2  mov r13,#0x3f
0cd2a6  calls 0x0974f2
0cd2aa  mov 0xd1c6,r4
0cd2ae  mov r12,#0x794
0cd2b2  mov r13,#0x3f
0cd2b6  calls 0x0974f2
0cd2ba  mov 0xd1c8,r4
0cd2be  mov r12,#0x3d6c
0cd2c2  mov r13,#0x3e
0cd2c6  calls 0x0974f2
0cd2ca  mov 0xd1cc,r4
0cd2ce  mov r12,#0x3d24
0cd2d2  mov r13,#0x3e
0cd2d6  calls 0x0974f2
0cd2da  mov 0xd1ca,r4
0cd2de  rets
*/
