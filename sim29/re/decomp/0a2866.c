// kwp_selftest_stop_10ms @ 0a2866  (154 bytes)

/* Task 0x4D (Q3 via 0a2834) KWP $32 routine-stop completion task: polls 0ad4be(2, arg), clears
   0xFD06.7, sends $72 positive response (status 0x63) or NRC 0x22 via 0a2b54 */

void kwp_selftest_stop_10ms(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  bVar1 = v_kwp_rid_idx;
  cVar3 = diag_io_seq_test_svc(2,*(undefined1 *)((uint3)((ushort)bVar1 * 0xe) + 0x9131d));
  if (cVar3 == '\x02') {
    uVar2 = v_kwp_flags;
    v_kwp_flags = uVar2 & 0xff7f;
    v_kwp_pend_cb_off = 0;
    v_kwp_pend_cb_seg = 0;
    v_kwp_rid_result = 2;
    v_kwp_tx_buf = 0x72;
    bVar1 = v_kwp_rid_idx;
    DAT_00c171 = *(undefined1 *)((uint3)((ushort)bVar1 * 0xe) + 0x9131c);
    DAT_00c172 = 99;
    v_kwp_tx_len = 3;
    uVar2 = v_kwp_flags;
    v_kwp_flags = uVar2 | 0x20;
    v_kwp_nrc = 0xff;
    v_isotp_state = 3;
    kwp_resp_send();
  }
  else {
    uVar2 = v_kwp_flags;
    v_kwp_flags = uVar2 & 0xff7f;
    v_kwp_pend_cb_off = 0;
    v_kwp_pend_cb_seg = 0;
    v_kwp_nrc = 0x22;
    v_kwp_rid_result = 1;
    v_isotp_state = 3;
    kwp_resp_send();
  }
  return;
}


/* ---- disassembly ----
0a2866  mov [-r0],r6
0a2868  mov r12,#0x2
0a286a  movbz r4,0xc940
0a286e  mov r5,r4
0a2870  shl r5,#0x3
0a2872  sub r5,r4
0a2874  shl r5,#0x1
0a2876  movb RL4,[r5+#0x531d]
0a287a  movbz r13,RL4
0a287c  calls 0x0ad4be
0a2880  movb RL6,RL4
0a2882  cmpb RL6,#0x2
0a2884  jmpr cc_NE,0x0a28d6
0a2886  bclr 0xfd06.0x7
0a2888  mov r4,#0x0
0a288a  mov r5,#0x0
0a288c  mov 0xc10a,r4
0a2890  mov 0xc10c,r5
0a2894  movb RL4,#0x2
0a2896  movb 0xc945,RL4
0a289a  movb RL5,#0x72
0a289e  movb 0xc170,RL5
0a28a2  movbz r4,0xc940
0a28a6  mov r5,r4
0a28a8  shl r5,#0x3
0a28aa  sub r5,r4
0a28ac  shl r5,#0x1
0a28ae  movb RL4,[r5+#0x531c]
0a28b2  movb 0xc171,RL4
0a28b6  movb RL5,#0x63
0a28ba  movb 0xc172,RL5
0a28be  mov r4,#0x3
0a28c0  mov 0xc10e,r4
0a28c4  bset 0xfd06.0x5
0a28c6  movb 0xc061,0xff1e
0a28ca  mov r5,#0x3
0a28cc  mov 0xc102,r5
0a28d0  calls 0x0a2b54
0a28d4  jmpr cc_UC,0x0a28fc
0a28d6  LAB_0a28d6: bclr 0xfd06.0x7
0a28d8  mov r4,#0x0
0a28da  mov r5,#0x0
0a28dc  mov 0xc10a,r4
0a28e0  mov 0xc10c,r5
0a28e4  movb RL4,#0x22
0a28e8  movb 0xc061,RL4
0a28ec  movb RL5,#0x1
0a28ee  movb 0xc945,RL5
0a28f2  mov r4,#0x3
0a28f4  mov 0xc102,r4
0a28f8  calls 0x0a2b54
0a28fc  LAB_0a28fc: mov r6,[r0+]
0a28fe  rets
*/
