// ign_start_adv @ 0aa2d6  (52 bytes)

/* While cranking (FDBE.1): spark angle 0xC1BE from revs and coolant, map 0x76D7C; Easytronic cars
   (FDC4.7) use 0x76D4C. CORRECTS the old note: FDC4.7 is the gearbox type, not the clutch */

void ign_start_adv(void)

{
  if ((v_eng_flags & 2) != 0) {
    if ((v_start_gear_flags & 0x80) == 0) {
      v_ign_start = lib_map2d_u8_x16y8(0x8970,v_rpm,v_ect);
      return;
    }
    v_ign_start = lib_map2d_u8_x16y8(0x8964,v_rpm,v_ect);
  }
  return;
}


/* ---- disassembly ----
0aa2d6  jnb 0xfdbe.0x1,0x0aa308
0aa2da  jb 0xfdc4.0x7,0x0aa2f4
0aa2de  mov r12,#0x8970
0aa2e2  mov r13,0xe15a
0aa2e6  movbz r14,0xcb55
0aa2ea  calls 0x0a390e
0aa2ee  movb 0xc1be,RL4
0aa2f2  rets
0aa2f4  LAB_0aa2f4: mov r12,#0x8964
0aa2f8  mov r13,0xe15a
0aa2fc  movbz r14,0xcb55
0aa300  calls 0x0a390e
0aa304  movb 0xc1be,RL4
0aa308  LAB_0aa308: rets
*/
