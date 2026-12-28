// obd_flt_slot_deleted_cb @ 0c9268  (122 bytes)

/* called by 0b7364 when a fault is deleted: clears v_flt_id_state[id], clears freeze frame (0c96e2)
   if it owned it, clears any similar-conditions records via 0c9772 */

void obd_flt_slot_deleted_cb(ushort param_1)

{
  short sVar1;
  byte bVar2;
  
  (&v_flt_id_state)[param_1 << 1] = 0;
  if (DAT_00e1e2 == param_1) {
    obd_freeze_frame_clear();
  }
  bVar2 = obd_simcond_slot(param_1);
  if (bVar2 < 6) {
    if (bVar2 < 4) {
      sVar1 = (ushort)bVar2 * 6;
      obd_simcond_clear_rec(sVar1 + -0x1e06);
      obd_simcond_clear_rec(sVar1 + -0x1dee);
      obd_simcond_clear_rec(sVar1 + -0x1dd6);
    }
    else {
      obd_simcond_clear_rec((ushort)(byte)(bVar2 - 4) * 6 + -0x1dbe);
    }
  }
  return;
}


/* ---- disassembly ----
0c9268  mov [-r0],r6
0c926a  sub r0,#0x2
0c926c  movb RL1,#0x0
0c926e  mov r13,r12
0c9270  shl r13,#0x1
0c9272  movb [r13+#0xe24e],RL1
0c9276  movbz r6,0xe1e2
0c927a  cmp r6,r12
0c927c  jmpr cc_NE,0x0c9286
0c927e  mov r6,r12
0c9280  calla cc_UC,0x0c96e2
0c9284  mov r12,r6
0c9286  LAB_0c9286: calls 0x0c8e24
0c928a  movb RL6,RL4
0c928c  movbz r12,RL6
0c928e  cmp r12,#0x6
0c9290  jmpr cc_SGE,0x0c92dc
0c9292  cmpb RL6,#0x4
0c9294  jmpr cc_C,0x0c92ae
0c9296  subb RL6,#0x4
0c9298  mov r12,#0xe242
0c929c  movbz r6,RL6
0c929e  mov r13,r6
0c92a0  shl r13,#0x2
0c92a2  sub r13,r6
0c92a4  shl r13,#0x1
0c92a6  add r12,r13
0c92a8  calla cc_UC,0x0c9772
0c92ac  jmpr cc_UC,0x0c92dc
0c92ae  LAB_0c92ae: mov r12,#0xe1fa
0c92b2  movbz r6,RL6
0c92b4  mov r13,r6
0c92b6  shl r13,#0x2
0c92b8  sub r13,r6
0c92ba  shl r13,#0x1
0c92bc  mov [r0],r13
0c92be  add r12,r13
0c92c0  calla cc_UC,0x0c9772
0c92c4  mov r12,#0xe212
0c92c8  mov r6,[r0]
0c92ca  add r12,r6
0c92cc  calla cc_UC,0x0c9772
0c92d0  mov r12,#0xe22a
0c92d4  mov r6,[r0]
0c92d6  add r12,r6
0c92d8  calla cc_UC,0x0c9772
0c92dc  LAB_0c92dc: add r0,#0x2
0c92de  mov r6,[r0+]
0c92e0  rets
*/
