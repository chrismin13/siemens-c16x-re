// diag_dpid_tx @ 0ad75c  (130 bytes)

/* task 0x4B: send next 8-byte frame of ring 0xD0D3[4][8] as CAN object 0x14 (id 0x5E8, len from
   0x933B7) via can_api_request */

void diag_dpid_tx(void)

{
  ushort uVar1;
  
  if (DAT_00d0d1 != 4) {
    if ((DAT_00d0d0 == 4) && (DAT_00d0d0 = 0, DAT_00d0d1 == 0)) {
      DAT_00fd2a = DAT_00fd2a | 1;
    }
    if ((DAT_00d0d1 <= DAT_00d0d0) && ((DAT_00fd2a & 1) == 0)) {
      DAT_00d0d0 = 4;
      return;
    }
    uVar1 = 0;
    do {
      (&v_can_tx_buf)[uVar1] = (&v_dpid_ring)[uVar1 + (ushort)DAT_00d0d0 * 8];
      uVar1 = uVar1 + 1;
    } while (uVar1 < 8);
    DAT_00d120 = 0x18;
    DAT_00d122 = 0x14;
    DAT_00d123 = DAT_0933b7;
    can_api_request(0xd120);
    DAT_00d0d0 = DAT_00d0d0 + 1;
    if (DAT_00d0d0 == 4) {
      DAT_00d0d0 = 0;
      DAT_00fd2a = DAT_00fd2a & 0xfffe;
    }
  }
  return;
}


/* ---- disassembly ----
0ad75c  movb RL1,0xd0d1
0ad760  cmpb RL1,#0x4
0ad762  jmpa cc_EQ,0x0ad7dc
0ad766  movb RL2,0xd0d0
0ad76a  cmpb RL2,#0x4
0ad76c  jmpr cc_NE,0x0ad77a
0ad76e  movb 0xd0d0,0xff1c
0ad772  cmpb RL1,0xd0d0
0ad776  jmpr cc_UGT,0x0ad77a
0ad778  bset 0xfd2a.0x0
0ad77a  LAB_0ad77a: cmpb RL1,0xd0d0
0ad77e  jmpr cc_UGT,0x0ad784
0ad780  jnb 0xfd2a.0x0,0x0ad7ce
0ad784  LAB_0ad784: mov r12,#0x0
0ad786  LAB_0ad786: movbz r13,0xd0d0
0ad78a  shl r13,#0x3
0ad78c  mov r14,r12
0ad78e  add r14,r13
0ad790  movb RL1,[r14+#0xd0d3]
0ad794  movb [r12+#0xd124],RL1
0ad798  add r12,#0x1
0ad79a  cmp r12,#0x8
0ad79e  jmpr cc_C,0x0ad786
0ad7a0  movb RL1,#0x18
0ad7a4  movb 0xd120,RL1
0ad7a8  movb RL2,#0x14
0ad7ac  movb 0xd122,RL2
0ad7b0  movb RL3,0xb3b7
0ad7b4  movb 0xd123,RL3
0ad7b8  mov r12,#0xd120
0ad7bc  calls 0x0981f2
0ad7c0  subb 0xd0d0,0xff1e
0ad7c4  movb RL1,0xd0d0
0ad7c8  cmpb RL1,#0x4
0ad7ca  jmpr cc_NE,0x0ad7dc
0ad7cc  jmpr cc_UC,0x0ad7d6
0ad7ce  LAB_0ad7ce: movb RL1,#0x4
0ad7d0  movb 0xd0d0,RL1
0ad7d4  rets
0ad7d6  LAB_0ad7d6: movb 0xd0d0,0xff1c
0ad7da  bclr 0xfd2a.0x0
0ad7dc  LAB_0ad7dc: rets
*/
