// air_ve_egr_resid_corr @ 0c5df8  (128 bytes)

/* residual correction E0B2 = f(rpm,overlap D404)*f(rpm, p/p_up); both SA58300A maps are flat 32768
   and both column axes are all zero, so E0B2 is always 0 */

void air_ve_egr_resid_corr(void)

{
  short sVar1;
  
  v_air_pr_exh = lib_muldiv_u16_rnd_sat(v_air_p_man_next,0x8000,v_air_p_up_nom);
  lib_axis_set_a_u16(0x1498,0x1c,v_rpm);
  lib_axis_set_b_u16(0x1434,0x1c,v_cam_overlap);
  sVar1 = lib_split2d_u16(0x2950,0x1e);
  DAT_00e0b8 = sVar1 + -0x8000;
  lib_axis_set_b_u16(0x145c,0x1c,v_air_pr_exh);
  sVar1 = lib_split2d_u16(0x1964,0x1e);
  DAT_00e0b6 = sVar1 + -0x8000;
  v_ve_resid_ofs = lib_muldiv_s16_s16_u16_rnd_sat(DAT_00e0b6,DAT_00e0b8,0x8000);
  return;
}


/* ---- disassembly ----
0c5df8  mov r12,0xd714
0c5dfc  mov r13,#0x8000
0c5e00  mov r14,0xd700
0c5e04  calls 0x0a461a
0c5e08  mov 0xe0ba,r4
0c5e0c  mov r12,#0x1498
0c5e10  mov r13,#0x1c
0c5e14  mov r14,0xe15a
0c5e18  calls 0x0a30b6
0c5e1c  mov r12,#0x1434
0c5e20  mov r13,#0x1c
0c5e24  mov r14,0xd404
0c5e28  calls 0x0a310a
0c5e2c  mov r12,#0x2950
0c5e30  mov r13,#0x1e
0c5e34  calls 0x0a3296
0c5e38  sub r4,#0x8000
0c5e3c  mov 0xe0b8,r4
0c5e40  mov r12,#0x145c
0c5e44  mov r13,#0x1c
0c5e48  mov r14,0xe0ba
0c5e4c  calls 0x0a310a
0c5e50  mov r12,#0x1964
0c5e54  mov r13,#0x1e
0c5e58  calls 0x0a3296
0c5e5c  sub r4,#0x8000
0c5e60  mov 0xe0b6,r4
0c5e64  mov r12,r4
0c5e66  mov r13,0xe0b8
0c5e6a  mov r14,#0x8000
0c5e6e  calls 0x0a4702
0c5e72  mov 0xe0b2,r4
0c5e76  ret
*/
