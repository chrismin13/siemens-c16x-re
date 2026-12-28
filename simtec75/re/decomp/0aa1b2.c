// ign_coolant_ofs @ 0aa1b2  (22 bytes)

/* Every 500 ms: 0xC1BA = map 0x7665C(coolant) - 128, a shift of the most retard allowed. All 0 in
   this calibration */

void ign_coolant_ofs(void)

{
  char cVar1;
  
  cVar1 = lib_map1d_u8_x8(0x8944,v_ect);
  v_ign_cool_ofs = cVar1 + -0x80;
  return;
}


/* ---- disassembly ----
0aa1b2  mov r12,#0x8944
0aa1b6  movbz r13,0xcb55
0aa1ba  calls 0x0a349a
0aa1be  subb RL4,#0x80
0aa1c2  movb 0xc1ba,RL4
0aa1c6  rets
*/
