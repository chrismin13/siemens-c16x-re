// tq_flag_fd82_8_1s @ 0d949e  (12 bytes)

/* 1 s Q3 (task 0x42): refreshes 0xFD82.8 from c_tq_flag_fd82_8 (0xF22C6 != 0) */

undefined1 tq_flag_fd82_8_1s(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_tq_flags_b;
  uVar3 = PSW;
  uVar2 = v_tq_flags_b;
  v_tq_flags_b = uVar2 & 0xfeff | ((uVar3 & 8) >> 3 ^ 1) << 8;
  return c_tq_flag_fd82_8;
}


/* ---- disassembly ----
0d949e  movb RL4,0x22c6
0d94a2  cmpb RL4,#0x0
0d94a4  bmovn 0xfd82.0x8,0xff10.0x3
0d94a8  rets
*/
