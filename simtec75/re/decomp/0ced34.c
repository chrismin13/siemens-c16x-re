// cat_amb_temp_ofs_calc @ 0ced34  (38 bytes)

/* exhaust temp model ambient offset 0xE46A = map 0x71E24(0xCB44) - 0x4000 */

void cat_amb_temp_ofs_calc(void)

{
  short sVar1;
  
  lib_axis_set_a_u8(0xbac,0x1c,v_amb_temp);
  sVar1 = lib_split1d_u16((short)&m_cat_amb_temp_ofs,0x1c);
  v_cat_amb_temp_ofs = sVar1 + -0x4000;
  return;
}


/* ---- disassembly ----
0ced34  mov r12,#0xbac
0ced38  mov r13,#0x1c
0ced3c  movbz r14,0xcb44
0ced40  calls 0x0a3002
0ced44  mov r12,#0x1e24
0ced48  mov r13,#0x1c
0ced4c  calls 0x0a31a0
0ced50  sub r4,#0x4000
0ced54  mov 0xe46a,r4
0ced58  rets
*/
