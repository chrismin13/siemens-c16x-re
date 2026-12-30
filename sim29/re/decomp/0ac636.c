// air_ve_dual_vvt_lookup @ 0ac636  (138 bytes)

/* Dual-VVT VE core (called by 0c88b4): RPM (0xF51E0, 20) x cam-overlap (0xF5772, 12) maps
   0xF770E/0xF7A3A + RPM x cam-pos (0xF4F32, 8) maps 0xF75CE/0xF78FA -> 0xCA6A (ofs) / 0xCA6C
   (slope) */

void air_ve_dual_vvt_lookup(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  uVar3 = v_rpm_u16;
  lib_axis_set_a_u16(0x11e0,0x3d,uVar3);
  sVar1 = DAT_00cb74;
  lib_axis_set_b_u16((short)&DAT_0f1772,0x3d,sVar1 + 0x136);
  uVar3 = lib_split2d_u16(0x370e,0x3d);
  uVar4 = lib_split2d_u16(0x3a3a,0x3d);
  uVar2 = DAT_00cc90;
  lib_axis_set_b_u8(0xf32,0x3d,uVar2);
  uVar5 = lib_split2d_u16(0x35ce,0x3d);
  uVar3 = lib_add_sat_u16(uVar3,uVar5);
  v_air_ve_ofs_raw = uVar3;
  uVar3 = lib_split2d_u16(0x38fa,0x3d);
  uVar3 = lib_add_sat_u16(uVar4,uVar3);
  v_air_ve_slope_raw = uVar3;
  return;
}


/* ---- disassembly ----
0ac636  mov [-r0],r9
0ac638  mov [-r0],r8
0ac63a  mov r12,#0x11e0
0ac63e  mov r13,#0x3d
0ac642  mov r14,0xd198
0ac646  calls 0x09749e
0ac64a  mov r12,#0x1772
0ac64e  mov r13,#0x3d
0ac652  mov r14,0xcb74
0ac656  add r14,#0x136
0ac65a  calls 0x097440
0ac65e  mov r12,#0x370e
0ac662  mov r13,#0x3d
0ac666  calls 0x0974f2
0ac66a  mov r9,r4
0ac66c  mov r12,#0x3a3a
0ac670  mov r13,#0x3d
0ac674  calls 0x0974f2
0ac678  mov r8,r4
0ac67a  mov r12,#0xf32
0ac67e  mov r13,#0x3d
0ac682  movbz r14,0xcc90
0ac686  calls 0x09738c
0ac68a  mov r12,#0x35ce
0ac68e  mov r13,#0x3d
0ac692  calls 0x0974f2
0ac696  mov r13,r4
0ac698  mov r12,r9
0ac69a  calls 0x09854e
0ac69e  mov 0xca6a,r4
0ac6a2  mov r12,#0x38fa
0ac6a6  mov r13,#0x3d
0ac6aa  calls 0x0974f2
0ac6ae  mov r13,r4
0ac6b0  mov r12,r8
0ac6b2  calls 0x09854e
0ac6b6  mov 0xca6c,r4
0ac6ba  mov r8,[r0+]
0ac6bc  mov r9,[r0+]
0ac6be  rets
*/
