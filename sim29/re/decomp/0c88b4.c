// air_ve_dual_vvt_update @ 0c88b4  (166 bytes)

/* Segment (0c7c3e): calls 0ac636 (Dual-VVT VE table lookup) and applies pressure-ratio/temp/wall
   corrections 0xD0C2/0xD0C4 -> final VE offset 0xD0A4 & slope 0xD0A6 */

void air_ve_dual_vvt_update(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  int iVar3;
  
  air_ve_dual_vvt_lookup();
  uVar1 = v_air_ve_baro_ofs;
  uVar2 = v_air_dens_temp_fac;
  lib_mul_u16_shr16(uVar1,uVar2);
  uVar1 = v_air_ve_ofs_raw;
  uVar1 = DAT_00d0c4;
  iVar3 = lib_rt_mul_32x32();
  uVar1 = lib_s32_to_u16_sat((short)(iVar3 >> 0xc),(short)((uint)(iVar3 >> 0xc) >> 0x10));
  v_air_ve_offset = uVar1;
  uVar2 = v_air_dens_temp_fac;
  uVar1 = v_air_ve_baro_slope;
  uVar2 = lib_mul_u16_shr16(uVar2,uVar1);
  uVar1 = v_air_manif_vol_corr;
  lib_mul_u16_shr16(uVar2,uVar1);
  uVar1 = v_air_ve_slope_raw;
  iVar3 = lib_rt_mul_32x32();
  uVar1 = lib_s32_to_u16_sat((short)(iVar3 >> 0xc),(short)((uint)(iVar3 >> 0xc) >> 0x10));
  v_air_ve_slope = uVar1;
  return;
}


/* ---- disassembly ----
0c88b4  mov [-r0],r9
0c88b6  mov [-r0],r8
0c88b8  mov [-r0],r7
0c88ba  calls 0x0ac636
0c88be  mov r12,0xca66
0c88c2  mov r13,0xca6e
0c88c6  calls 0x098c20
0c88ca  mov r9,r4
0c88cc  mov r4,0xca6a
0c88d0  mov r5,#0x0
0c88d2  mov r10,0xd0c4
0c88d6  mov r11,r10
0c88d8  ashr r11,#0xf
0c88da  add r4,r10
0c88dc  addc r5,r11
0c88de  mov r2,r5
0c88e0  shr r4,#0x2
0c88e2  ashr r5,#0x2
0c88e4  shl r2,#0xe
0c88e6  or r4,r2
0c88e8  mov r10,r9
0c88ea  mov r11,#0x0
0c88ec  calls 0x0df5ea
0c88f0  mov r7,r4
0c88f2  mov r8,r5
0c88f4  mov r4,r8
0c88f6  shr r7,#0xc
0c88f8  ashr r8,#0xc
0c88fa  shl r4,#0x4
0c88fc  or r7,r4
0c88fe  mov r12,r7
0c8900  mov r13,r8
0c8902  calls 0x098f36
0c8906  mov 0xd0a4,r4
0c890a  mov r12,0xca6e
0c890e  mov r13,0xca68
0c8912  calls 0x098c20
0c8916  mov r12,r4
0c8918  mov r13,0xd0c2
0c891c  calls 0x098c20
0c8920  mov r9,r4
0c8922  mov r4,0xca6c
0c8926  mov r5,#0x0
0c8928  shr r4,#0x1
0c892a  bmov r4.0xf,r5.0x0
0c892e  ashr r5,#0x1
0c8930  mov r10,r9
0c8932  mov r11,#0x0
0c8934  calls 0x0df5ea
0c8938  mov r7,r4
0c893a  mov r8,r5
0c893c  mov r4,r8
0c893e  shr r7,#0xc
0c8940  ashr r8,#0xc
0c8942  shl r4,#0x4
0c8944  or r7,r4
0c8946  mov r12,r7
0c8948  mov r13,r8
0c894a  calls 0x098f36
0c894e  mov 0xd0a6,r4
0c8952  mov r7,[r0+]
0c8954  mov r8,[r0+]
0c8956  mov r9,[r0+]
0c8958  rets
*/
