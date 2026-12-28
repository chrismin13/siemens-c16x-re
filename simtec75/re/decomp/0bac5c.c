// ign_tq_req_grad @ 0bac5c  (46 bytes)

/* 0xD370 = E508 - E508 three passes ago, then knk_tq_grad_trans_chk */

void ign_tq_req_grad(void)

{
  v_tq_req_spark_grad = lib_sub_sat_s16(v_tq_req_spark,DAT_00d374);
  knk_tq_grad_trans_chk();
  DAT_00d374 = DAT_00d376;
  DAT_00d376 = DAT_00d378;
  DAT_00d378 = v_tq_req_spark;
  return;
}


/* ---- disassembly ----
0bac5c  mov r12,0xe508
0bac60  mov r13,0xd374
0bac64  calls 0x0a4e2a
0bac68  mov 0xd370,r4
0bac6c  calls 0x0c293a
0bac70  mov r12,0xd376
0bac74  mov 0xd374,r12
0bac78  mov r13,0xd378
0bac7c  mov 0xd376,r13
0bac80  mov r12,0xe508
0bac84  mov 0xd378,r12
0bac88  rets
*/
