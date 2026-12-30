// obd_isotp_task @ 0bf366  (376 bytes)

/* Task 0x40 (Q2): OBD-II ISO-TP service processor on CAN1 0x7E8 (API idx 0x19); sends 7F xx 78
   ResponsePending every 4.0s while 0xE1EB!=0 */

void obd_isotp_task(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  short sVar4;
  ushort uVar5;
  char cVar6;
  byte bVar7;
  byte bVar8;
  byte local_4 [2];
  
  cVar6 = v_obd_pend_flag;
  if (cVar6 == '\0') {
    uVar3 = v_kwp_msg_len._0_1_;
    DAT_00e1f8 = uVar3;
    for (bVar8 = 0; bVar7 = DAT_00e1f8, bVar8 < bVar7; bVar8 = bVar8 + 1) {
      sVar1 = v_kwp_rx_ptr_sav;
      (&v_obd_req_copy)[bVar8] = *(undefined1 *)((uint3)(sVar1 + (ushort)bVar8 & 0x3fff) + 0xf0000);
    }
    DAT_00e1f9 = 0;
    sVar1 = DAT_00c0fa;
    sVar4 = v_kwp_msg_len;
    obd_resp_maxlen_set(sVar1 - sVar4);
    uVar2 = v_kwp_rx_ptr_sav;
    uVar3 = v_kwp_msg_len._0_1_;
    obd_service_dispatch(uVar2,uVar3,0xc0f6,local_4);
    v_obd_pend_tmr = 400;
  }
  else {
    for (bVar8 = 0; bVar7 = DAT_00e1f8, bVar8 < bVar7; bVar8 = bVar8 + 1) {
      (&v_kwp_tx_buf)[bVar8] = (&v_obd_req_copy)[bVar8];
    }
    bVar8 = DAT_00e1f8;
    v_kwp_msg_len = (ushort)bVar8;
    v_kwp_buf_ptr = 0xc170;
    v_kwp_rx_ptr_sav = 0xc170;
    obd_service_dispatch(0xc170,(ushort)bVar8,0xc0f6,local_4);
  }
  cVar6 = v_obd_pend_flag;
  if (cVar6 == '\0') {
    v_obd_pend_tmr = 0;
    if (local_4[0] == 0) {
      v_isotp_state = 0;
      v_kwp_buf_ptr = 0xc170;
      v_kwp_rx_ptr_sav = 0xc170;
    }
    else {
      uVar2 = v_kwp_buf_ptr;
      v_kwp_rx_ptr_sav = uVar2;
      v_kwp_msg_len = (ushort)local_4[0];
      v_isotp_state = 3;
      DAT_00c934 = 0x15;
      DAT_00c936 = 0x19;
      can_api_request(0xc934);
    }
    v_obd_isotp_busy = 0;
  }
  else {
    uVar5 = v_obd_pend_tmr;
    if (uVar5 < 400) {
      v_obd_pend_tmr = uVar5 + 1;
      DAT_00f804 = 1;
    }
    else {
      v_kwp_buf_ptr = 0xc172;
      v_kwp_rx_ptr_sav = 0xc172;
      DAT_00c172 = 0x7f;
      uVar3 = v_obd_req_copy;
      DAT_00c173 = uVar3;
      DAT_00c174 = 0x78;
      v_kwp_msg_len = 3;
      v_isotp_state = 3;
      DAT_00c934 = 0x15;
      DAT_00c936 = 0x19;
      can_api_request(0xc934);
      DAT_00f804 = 1;
      v_obd_pend_tmr = 0;
    }
    v_obd_isotp_busy = 1;
  }
  cVar6 = DAT_00e1f9;
  if (cVar6 == '\0') {
    uVar5 = v_kwp_flags;
    v_kwp_flags = uVar5 | 0x800;
  }
  else {
    uVar5 = v_kwp_flags;
    v_kwp_flags = uVar5 & 0xf7ff;
    DAT_00e1f9 = 0;
  }
  return;
}


/* ---- disassembly ----
0bf366  mov [-r0],r6
0bf368  sub r0,#0x2
0bf36a  movb RL4,0xe1eb
0bf36e  cmpb RL4,#0x0
0bf370  jmpr cc_EQ,0x0bf3ae
0bf372  movb RL6,#0x0
0bf374  jmpr cc_UC,0x0bf384
0bf376  LAB_0bf376: movbz r4,RL6
0bf378  movb RL5,[r4+#0xe1f0]
0bf37c  movbz r4,RL6
0bf37e  movb [r4+#0xc170],RL5
0bf382  addb RL6,#0x1
0bf384  LAB_0bf384: cmpb RL6,0xe1f8
0bf388  jmpr cc_C,0x0bf376
0bf38a  movbz r4,0xe1f8
0bf38e  mov 0xc0fc,r4
0bf392  mov r5,#0xc170
0bf396  mov 0xc0f6,r5
0bf39a  mov 0xc0f4,r5
0bf39e  mov r12,r5
0bf3a0  movbz r13,RL4
0bf3a2  mov r14,#0xc0f6
0bf3a6  mov r15,r0
0bf3a8  calls 0x0bf9c4
0bf3ac  jmpr cc_UC,0x0bf3fe
0bf3ae  LAB_0bf3ae: movb RL4,0xc0fc
0bf3b2  movb 0xe1f8,RL4
0bf3b6  movb RL6,#0x0
0bf3b8  jmpr cc_UC,0x0bf3cc
0bf3ba  LAB_0bf3ba: mov r4,0xc0f4
0bf3be  movbz r5,RL6
0bf3c0  add r4,r5
0bf3c2  movb RL5,[r4]
0bf3c4  movbz r4,RL6
0bf3c6  movb [r4+#0xe1f0],RL5
0bf3ca  addb RL6,#0x1
0bf3cc  LAB_0bf3cc: cmpb RL6,0xe1f8
0bf3d0  jmpr cc_C,0x0bf3ba
0bf3d2  movb 0xe1f9,0xff1c
0bf3d6  mov r12,0xc0fa
0bf3da  sub r12,0xc0fc
0bf3de  calls 0x0bf9be
0bf3e2  mov r12,0xc0f4
0bf3e6  movb RL4,0xc0fc
0bf3ea  movbz r13,RL4
0bf3ec  mov r14,#0xc0f6
0bf3f0  mov r15,r0
0bf3f2  calls 0x0bf9c4
0bf3f6  mov r4,#0x190
0bf3fa  mov 0xcdf2,r4
0bf3fe  LAB_0bf3fe: movb RL4,0xe1eb
0bf402  cmpb RL4,#0x0
0bf404  jmpr cc_EQ,0x0bf478
0bf406  mov r4,0xcdf2
0bf40a  cmp r4,#0x190
0bf40e  jmpr cc_NC,0x0bf41e
0bf410  add r4,#0x1
0bf412  mov 0xcdf2,r4
0bf416  mov r5,#0x1
0bf418  mov 0xf804,r5
0bf41c  jmpr cc_UC,0x0bf470
0bf41e  LAB_0bf41e: mov r4,#0xc172
0bf422  mov 0xc0f6,r4
0bf426  mov 0xc0f4,r4
0bf42a  movb RL4,#0x7f
0bf42e  movb 0xc172,RL4
0bf432  movb RL5,0xe1f0
0bf436  movb 0xc173,RL5
0bf43a  movb RL3,#0x78
0bf43e  movb 0xc174,RL3
0bf442  mov r4,#0x3
0bf444  mov 0xc0fc,r4
0bf448  mov r5,#0x3
0bf44a  mov 0xc102,r5
0bf44e  movb RL4,#0x15
0bf452  movb 0xc934,RL4
0bf456  movb RL5,#0x19
0bf45a  movb 0xc936,RL5
0bf45e  mov r12,#0xc934
0bf462  calls 0x0e4200
0bf466  mov r4,#0x1
0bf468  mov 0xf804,r4
0bf46c  mov 0xcdf2,0xff1c
0bf470  LAB_0bf470: movb RL4,#0x1
0bf472  movb 0xe1ed,RL4
0bf476  jmpr cc_UC,0x0bf4c6
0bf478  LAB_0bf478: mov 0xcdf2,0xff1c
0bf47c  movb RL4,[r0]
0bf47e  cmpb RL4,#0x0
0bf480  jmpr cc_EQ,0x0bf4b2
0bf482  mov r4,0xc0f6
0bf486  mov 0xc0f4,r4
0bf48a  movb RL4,[r0]
0bf48c  movbz r4,RL4
0bf48e  mov 0xc0fc,r4
0bf492  mov r5,#0x3
0bf494  mov 0xc102,r5
0bf498  movb RL4,#0x15
0bf49c  movb 0xc934,RL4
0bf4a0  movb RL5,#0x19
0bf4a4  movb 0xc936,RL5
0bf4a8  mov r12,#0xc934
0bf4ac  calls 0x0e4200
0bf4b0  jmpr cc_UC,0x0bf4c2
0bf4b2  LAB_0bf4b2: mov 0xc102,0xff1c
0bf4b6  mov r4,#0xc170
0bf4ba  mov 0xc0f6,r4
0bf4be  mov 0xc0f4,r4
0bf4c2  LAB_0bf4c2: movb 0xe1ed,0xff1c
0bf4c6  LAB_0bf4c6: movb RL4,0xe1f9
0bf4ca  cmpb RL4,#0x0
0bf4cc  jmpr cc_EQ,0x0bf4d6
0bf4ce  bclr 0xfd06.0xb
0bf4d0  movb 0xe1f9,0xff1c
0bf4d4  jmpr cc_UC,0x0bf4d8
0bf4d6  LAB_0bf4d6: bset 0xfd06.0xb
0bf4d8  LAB_0bf4d8: add r0,#0x2
0bf4da  mov r6,[r0+]
0bf4dc  rets
*/
