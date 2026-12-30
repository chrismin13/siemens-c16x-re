// ign_coil_fault_decay @ 0e6340  (74 bytes)

/* Saturating-subtracts R12 from 2-coil fault counters 0xC28B and 0xC28D; sets/clears 0xFDCE.0 and
   0xFDCE.1 against threshold 0x80 */

void ign_coil_fault_decay(byte param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  
  bVar1 = DAT_00c28b;
  bVar2 = DAT_00c28b;
  if (param_1 == bVar2 || param_1 < bVar1) {
    cVar3 = DAT_00c28b;
    DAT_00c28b = cVar3 - param_1;
  }
  else {
    DAT_00c28b = 0;
  }
  bVar1 = DAT_00c28b;
  if (bVar1 < 0x80) {
    uVar4 = v_ign_coil_diag_cut;
    v_ign_coil_diag_cut = uVar4 & 0xfffe;
  }
  else {
    uVar4 = v_ign_coil_diag_cut;
    v_ign_coil_diag_cut = uVar4 | 1;
  }
  bVar1 = DAT_00c28d;
  bVar2 = DAT_00c28d;
  if (param_1 == bVar2 || param_1 < bVar1) {
    cVar3 = DAT_00c28d;
    DAT_00c28d = cVar3 - param_1;
  }
  else {
    DAT_00c28d = 0;
  }
  bVar1 = DAT_00c28d;
  if (bVar1 < 0x80) {
    uVar4 = v_ign_coil_diag_cut;
    v_ign_coil_diag_cut = uVar4 & 0xfffd;
    return;
  }
  uVar4 = v_ign_coil_diag_cut;
  v_ign_coil_diag_cut = uVar4 | 2;
  return;
}


/* ---- disassembly ----
0e6340  mov r4,r12
0e6342  cmpb RL4,0xc28b
0e6346  jmpr cc_UGT,0x0e6350
0e6348  mov r4,r12
0e634a  subb 0xc28b,RL4
0e634e  jmpr cc_UC,0x0e6354
0e6350  LAB_0e6350: movb 0xc28b,0xff1c
0e6354  LAB_0e6354: movb RL4,0xc28b
0e6358  cmpb RL4,#0x80
0e635c  jmpr cc_C,0x0e6362
0e635e  bset 0xfdce.0x0
0e6360  jmpr cc_UC,0x0e6364
0e6362  LAB_0e6362: bclr 0xfdce.0x0
0e6364  LAB_0e6364: mov r4,r12
0e6366  cmpb RL4,0xc28d
0e636a  jmpr cc_UGT,0x0e6374
0e636c  mov r4,r12
0e636e  subb 0xc28d,RL4
0e6372  jmpr cc_UC,0x0e6378
0e6374  LAB_0e6374: movb 0xc28d,0xff1c
0e6378  LAB_0e6378: movb RL4,0xc28d
0e637c  cmpb RL4,#0x80
0e6380  jmpr cc_C,0x0e6386
0e6382  bset 0xfdce.0x1
0e6384  rets
0e6386  LAB_0e6386: bclr 0xfdce.0x1
0e6388  rets
*/
