// ign_temp_corr_base @ 0b45ae  (74 bytes)

/* 1 s task 0x42 (0d2aac): raw ECT x IAT spark temp corrections 0xE177 (opt, 0xF9DC0 - 0x80) and
   0xE178 (base, 0xF962A - 0x80) (homolog S75 0aa0c6) */

void ign_temp_corr_base(void)

{
  undefined1 uVar1;
  char cVar2;
  
  uVar1 = v_ect;
  lib_axis_set_a_u8(0x15ca,0x3d,uVar1);
  uVar1 = v_iat;
  lib_axis_set_b_u8(0x1666,0x3d,uVar1);
  cVar2 = lib_split2d_u8((short)&c_gbox_ratio_g1_lo,0x3e);
  DAT_00e177 = cVar2 + -0x80;
  cVar2 = lib_split2d_u8(0x162a,0x3e);
  DAT_00e178 = cVar2 + -0x80;
  return;
}


/* ---- disassembly ----
0b45ae  mov r12,#0x15ca
0b45b2  mov r13,#0x3d
0b45b6  movbz r14,0xe30e
0b45ba  calls 0x0973ea
0b45be  mov r12,#0x1666
0b45c2  mov r13,#0x3d
0b45c6  movbz r14,0xe311
0b45ca  calls 0x09738c
0b45ce  mov r12,#0x1dc0
0b45d2  mov r13,#0x3e
0b45d6  calls 0x097624
0b45da  subb RL4,#0x80
0b45de  movb 0xe177,RL4
0b45e2  mov r12,#0x162a
0b45e6  mov r13,#0x3e
0b45ea  calls 0x097624
0b45ee  subb RL4,#0x80
0b45f2  movb 0xe178,RL4
0b45f6  rets
*/
