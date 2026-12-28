// tq_loss_coolant @ 0d379a  (26 bytes)

/* called by 0ce88e (init) and 0d544c slot 7: 0xE64A = map 0x9256C(ECT 0xCB55, oil temp 0xCB19) -
   0x8000 (-32..0 Nm) */

void tq_loss_coolant(void)

{
  short sVar1;
  
  sVar1 = lib_map2d_u16_x8y8(0xa56c,v_ect,v_oil_temp);
  v_tq_loss_coolant = sVar1 + -0x8000;
  return;
}


/* ---- disassembly ----
0d379a  mov r12,#0xa56c
0d379e  movbz r13,0xcb55
0d37a2  movbz r14,0xcb19
0d37a6  calls 0x0a3b5c
0d37aa  add r4,#0x8000
0d37ae  mov 0xe64a,r4
0d37b2  rets
*/
