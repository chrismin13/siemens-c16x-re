// tq_loss_start_temp @ 0d35e8  (22 bytes)

/* called by 0d978e at engine start: 0xE64C = map 0x92578(start ECT 0xCB57) - 0x8000 (cold friction
   add-on, -22..0 Nm) */

void tq_loss_start_temp(void)

{
  short sVar1;
  
  sVar1 = lib_map1d_u16_x8(0xa578,v_ect_start);
  v_tq_loss_start = sVar1 + -0x8000;
  return;
}


/* ---- disassembly ----
0d35e8  mov r12,#0xa578
0d35ec  movbz r13,0xcb57
0d35f0  calls 0x0a35ae
0d35f4  add r4,#0x8000
0d35f8  mov 0xe64c,r4
0d35fc  rets
*/
