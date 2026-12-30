// ign_coolant_ofs @ 0b33ee  (22 bytes)

/* 1 s task 0x42 (0d2aac): coolant offset for max retard limit 0xE15F = map(0x92D14, ECT) - 0x80
   (exact match S75 0aa1b2) */

void ign_coolant_ofs(void)

{
  undefined1 uVar1;
  char cVar2;
  
  uVar1 = v_ect;
  cVar2 = lib_map1d_u8_x8(0x6d14,uVar1);
  v_ign_coolant_ofs = cVar2 + -0x80;
  return;
}


/* ---- disassembly ----
0b33ee  mov r12,#0x6d14
0b33f2  movbz r13,0xe30e
0b33f6  calls 0x0979ca
0b33fa  subb RL4,#0x80
0b33fe  movb 0xe15f,RL4
0b3402  rets
*/
