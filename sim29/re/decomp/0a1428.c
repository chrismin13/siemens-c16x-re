// kwp_svc_18_read_dtcs @ 0a1428  (176 bytes)

/* KWP2000 $18 ReadDiagnosticTroubleCodesByStatus handler (0x91866[4]): accepts status=0x00 &
   group=0xFF00, packs DTC list via 0a2f36 into $58 response at 0xC170 */

void kwp_svc_18_read_dtcs(void)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  undefined1 local_8 [2];
  undefined2 local_6;
  
  sVar1 = v_kwp_buf_ptr;
  if (*(char *)((uint3)(sVar1 + 1U & 0x3fff) + 0xf0000) == '\0') {
    kwp_memcpy_rev((short)&local_6 + 1,sVar1 + 2,2);
    if (local_6 == -0x100) {
      cVar3 = kwp_dtc_list_pack(0x86,local_8,0xc172);
      if (cVar3 == '\x01') {
        DAT_00c171 = 0;
        uVar2 = v_kwp_flags;
        v_kwp_flags = uVar2 | 0x20;
        v_kwp_tx_buf = 0x58;
        v_kwp_tx_len = 2;
      }
      else if (cVar3 == '\0') {
        DAT_00c171 = 0;
        uVar2 = v_kwp_flags;
        v_kwp_flags = uVar2 | 0x20;
        v_kwp_tx_buf = 0x58;
        v_kwp_tx_len = 2;
      }
      else {
        v_kwp_nrc = 0x31;
      }
    }
    else {
      v_kwp_nrc = 0x31;
    }
  }
  else {
    v_kwp_nrc = 0x12;
  }
  return;
}


/* ---- disassembly ----
0a1428  mov [-r0],r9
0a142a  mov [-r0],r6
0a142c  sub r0,#0x4
0a142e  movb RL4,#0x0
0a1430  movb [r0],RL4
0a1432  mov r9,#0xc172
0a1436  mov r4,0xc0f6
0a143a  movb RL5,[r4+#0x1]
0a143e  cmpb RL5,#0x0
0a1440  jmpr cc_NE,0x0a14c8
0a1442  mov r12,#0x3
0a1444  add r12,r0
0a1446  mov r13,r4
0a1448  add r13,#0x2
0a144a  mov r14,#0x2
0a144c  calls 0x0a2960
0a1450  mov r4,[r0+#0x2]
0a1454  cmp r4,#0xff00
0a1458  jmpr cc_NE,0x0a14be
0a145a  mov r12,#0x86
0a145e  mov r13,r0
0a1460  mov r14,r9
0a1462  calls 0x0a2f36
0a1466  movb RL6,RL4
0a1468  cmpb RL6,#0x1
0a146a  jmpr cc_NE,0x0a149a
0a146c  movb RL4,[r0]
0a146e  movbz r4,RL4
0a1470  mov r5,#0x3
0a1472  mov 0xfe0e,r4
0a1476  divu r5
0a1478  mov r4,0xfe0e
0a147c  movb 0xc171,RL4
0a1480  bset 0xfd06.0x5
0a1482  movb RL5,#0x58
0a1486  movb 0xc170,RL5
0a148a  movbz r5,RL4
0a148c  mov r2,r5
0a148e  shl r2,#0x2
0a1490  sub r2,r5
0a1492  add r2,#0x2
0a1494  mov 0xc10e,r2
0a1498  jmpr cc_UC,0x0a14d0
0a149a  LAB_0a149a: cmpb RL6,#0x0
0a149c  jmpr cc_NE,0x0a14b4
0a149e  movb 0xc171,0xff1c
0a14a2  bset 0xfd06.0x5
0a14a4  movb RL4,#0x58
0a14a8  movb 0xc170,RL4
0a14ac  mov r4,#0x2
0a14ae  mov 0xc10e,r4
0a14b2  jmpr cc_UC,0x0a14d0
0a14b4  LAB_0a14b4: movb RL4,#0x31
0a14b8  movb 0xc061,RL4
0a14bc  jmpr cc_UC,0x0a14d0
0a14be  LAB_0a14be: movb RL4,#0x31
0a14c2  movb 0xc061,RL4
0a14c6  jmpr cc_UC,0x0a14d0
0a14c8  LAB_0a14c8: movb RL4,#0x12
0a14cc  movb 0xc061,RL4
0a14d0  LAB_0a14d0: add r0,#0x4
0a14d2  mov r6,[r0+]
0a14d4  mov r9,[r0+]
0a14d6  rets
*/
