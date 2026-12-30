// tq_start_ect_init @ 0d9398  (18 bytes)

/* crank-start hook (0ddd88): v_tq_start_ect_val (0xE4D4) = map1d 0x93B52(ECT 0xE30E) */

void tq_start_ect_init(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  
  uVar1 = v_ect;
  uVar2 = lib_map1d_u16_x8(0x7b52,uVar1);
  DAT_00e4d4 = uVar2;
  return;
}


/* ---- disassembly ----
0d9398  mov r12,#0x7b52
0d939c  movbz r13,0xe30e
0d93a0  calls 0x09808a
0d93a4  mov 0xe4d4,r4
0d93a8  rets
*/
