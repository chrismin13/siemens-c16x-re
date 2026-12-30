// fuel_hotsoak_crank_fac @ 0d41ae  (122 bytes)

/* Event-3 crank hook (0d3cd2): looks up hot-soak crank fuel multiplier 0xE31B (0xF80A0), 0xE31C
   (0xF7FF6) & IAT x ECT base 0xD2AC (0xF6088) when 0xFDF8.4 active */

void fuel_hotsoak_crank_fac(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fdf8;
  if ((uVar2 & 0x10) == 0) {
    DAT_00e31b = 0x40;
    DAT_00e31c = 0x40;
  }
  else {
    uVar1 = v_air_port_temp_cyl;
    lib_axis_set_a_u8(0xc4e,0x3d,uVar1);
    uVar1 = lib_split1d_u8(0xa0,0x3e);
    DAT_00e31b = uVar1;
    uVar1 = lib_split1d_u8(0x3ff6,0x3d);
    DAT_00e31c = uVar1;
  }
  uVar1 = v_air_port_temp_cyl;
  lib_axis_set_a_u8(0xc49,0x3d,uVar1);
  uVar1 = v_ect_at_start;
  lib_axis_set_b_u8(0xb4f,0x3d,uVar1);
  uVar2 = lib_split2d_u8((short)&DAT_0f2088,0x3d);
  DAT_00d2ac = uVar2 & 0xff;
  return;
}


/* ---- disassembly ----
0d41ae  jnb 0xfdf8.0x4,0x0d41e4
0d41b2  mov r12,#0xc4e
0d41b6  mov r13,#0x3d
0d41ba  movbz r14,0xe26a
0d41be  calls 0x0973ea
0d41c2  mov r12,#0xa0
0d41c6  mov r13,#0x3e
0d41ca  calls 0x0975ec
0d41ce  movb 0xe31b,RL4
0d41d2  mov r12,#0x3ff6
0d41d6  mov r13,#0x3d
0d41da  calls 0x0975ec
0d41de  movb 0xe31c,RL4
0d41e2  jmpr cc_UC,0x0d41f4
0d41e4  LAB_0d41e4: movb RL4,#0x40
0d41e8  movb 0xe31b,RL4
0d41ec  movb RL5,#0x40
0d41f0  movb 0xe31c,RL5
0d41f4  LAB_0d41f4: mov r12,#0xc49
0d41f8  mov r13,#0x3d
0d41fc  movbz r14,0xe26a
0d4200  calls 0x0973ea
0d4204  mov r12,#0xb4f
0d4208  mov r13,#0x3d
0d420c  movbz r14,0xe310
0d4210  calls 0x09738c
0d4214  mov r12,#0x2088
0d4218  mov r13,#0x3d
0d421c  calls 0x097624
0d4220  movbz r4,RL4
0d4222  mov 0xd2ac,r4
0d4226  rets
*/
