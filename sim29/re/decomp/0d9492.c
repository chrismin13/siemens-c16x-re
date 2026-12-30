// tq_flag_fd82_8_init @ 0d9492  (12 bytes)

/* boot init (0dd90c): copies c_tq_flag_fd82_8 (0xF22C6 != 0) into 0xFD82.8 */

undefined1 tq_flag_fd82_8_init(void)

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
0d9492  movb RL4,0x22c6
0d9496  cmpb RL4,#0x0
0d9498  bmovn 0xfd82.0x8,0xff10.0x3
0d949c  rets
*/
