// knk_tq_grad_trans_chk @ 0c293a  (40 bytes)

/* called from ign_tq_req_grad (0bac5c): sets 0xFDAE.9 transient knock-threshold boost when
   0xD370>>8 > 0x751B9(rpm) */

void knk_tq_grad_trans_chk(void)

{
  byte bVar1;
  
  if ((0 < (short)v_tq_req_spark_grad) &&
     (bVar1 = lib_step1d_u8_x8(0x9dba,v_rpm32), (ushort)bVar1 < v_tq_req_spark_grad >> 8)) {
    v_knk_flags = v_knk_flags | 0x200;
    return;
  }
  v_knk_flags = v_knk_flags & 0xfdff;
  return;
}


/* ---- disassembly ----
0c293a  mov r12,0xd370
0c293e  cmp r12,#0x0
0c2940  jmpr cc_SLE,0x0c295e
0c2942  mov r12,#0x9dba
0c2946  movbz r13,0xcada
0c294a  calls 0x0a3fdc
0c294e  movbz r12,RL4
0c2950  mov r13,0xd370
0c2954  shr r13,#0x8
0c2956  cmp r12,r13
0c2958  jmpr cc_NC,0x0c295e
0c295a  bset 0xfdae.0x9
0c295c  rets
0c295e  LAB_0c295e: bclr 0xfdae.0x9
0c2960  rets
*/
