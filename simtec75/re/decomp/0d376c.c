// tq_loss_start_decay @ 0d376c  (46 bytes)

/* called by 0ce80c (100 ms Q3): while 0xE64C != 0 and FD C2.13, moves negative 0xE64C toward 0 by
   map 0x92580(start ECT 0xCB57) - 0x8000 (-0.22..-2.0 Nm/call) */

void tq_loss_start_decay(void)

{
  short sVar1;
  
  if ((v_tq_loss_start != 0) && ((v_eng_flags2 & 0x2000) != 0)) {
    sVar1 = lib_map1d_u16_x8(0xa580,v_ect_start);
    if (sVar1 + -0x8000 < v_tq_loss_start) {
      v_tq_loss_start = 0;
      return;
    }
    v_tq_loss_start = v_tq_loss_start - (sVar1 + -0x8000);
  }
  return;
}


/* ---- disassembly ----
0d376c  mov r12,0xe64c
0d3770  jmpr cc_EQ,0x0d3798
0d3772  jnb 0xfdc2.0xd,0x0d3798
0d3776  mov r12,#0xa580
0d377a  movbz r13,0xcb57
0d377e  calls 0x0a35ae
0d3782  add r4,#0x8000
0d3786  mov r12,r4
0d3788  cmp r12,0xe64c
0d378c  jmpr cc_SGE,0x0d3794
0d378e  mov 0xe64c,0xff1c
0d3792  rets
0d3794  LAB_0d3794: sub 0xe64c,r12
0d3798  LAB_0d3798: rets
*/
