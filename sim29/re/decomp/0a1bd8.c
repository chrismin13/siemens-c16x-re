// kwp_svc_31_start_routine @ 0a1bd8  (196 bytes)

/* KWP2000 $31 StartRoutineByLocalIdentifier handler (0x91866[11]): scans 4-entry routine table
   0x9131C (RIDs 0xFA, 0xFB, 0xFC, 0x02), checks session/sec & launches far start handler */

void kwp_svc_31_start_routine(void)

{
  char cVar1;
  ushort uVar2;
  byte bVar3;
  char cVar4;
  short sVar5;
  ushort uVar6;
  byte bVar7;
  
  sVar5 = v_kwp_buf_ptr;
  cVar1 = *(char *)((uint3)(sVar5 + 1U & 0x3fff) + 0xf0000);
  bVar7 = 0;
  v_kwp_nrc = 0x31;
  if (*(char *)((uint3)(sVar5 + 2U & 0x3fff) + 0xf0000) == '\0') {
    do {
      uVar2 = (ushort)bVar7 * 0xe;
      if (cVar1 == *(char *)((uint3)uVar2 + 0x9131c)) {
        uVar6 = v_kwp_session_mask;
        if ((*(ushort *)((uint3)uVar2 + 0x9131e) & uVar6) == 0) {
          v_kwp_nrc = 0x22;
        }
        else {
          bVar3 = v_kwp_sec_mask;
          if ((*(byte *)((uint3)uVar2 + 0x91320) & bVar3) == 0) {
            v_kwp_nrc = 0x33;
          }
          else {
            v_kwp_nrc = 0xff;
            if ((cVar1 != -6) && (cVar1 != -5)) {
              v_kwp_last_rid = cVar1;
              v_kwp_rid_result = 0xff;
            }
            v_kwp_pend_sid = 0x32;
            v_kwp_pend_sub = cVar1;
            v_kwp_pend_cb_off = 0x1c9c;
            v_kwp_pend_cb_seg = 10;
            v_kwp_rid_idx = bVar7;
            sys_call_far_r4r5();
          }
        }
      }
      else {
        bVar7 = bVar7 + 1;
      }
    } while ((bVar7 < 4) && (cVar4 = v_kwp_nrc, cVar4 == '1'));
  }
  return;
}


/* ---- disassembly ----
0a1bd8  mov [-r0],r8
0a1bda  mov [-r0],r7
0a1bdc  mov [-r0],r6
0a1bde  mov r4,0xc0f6
0a1be2  movb RL7,[r4+#0x1]
0a1be6  movb RL5,[r4+#0x2]
0a1bea  mov r8,r5
0a1bec  movb RL6,#0x0
0a1bee  movb RL4,#0x31
0a1bf2  movb 0xc061,RL4
0a1bf6  mov r5,r8
0a1bf8  cmpb RL5,#0x0
0a1bfa  jmpr cc_NE,0x0a1c94
0a1bfc  LAB_0a1bfc: movbz r4,RL6
0a1bfe  mov r1,r4
0a1c00  shl r1,#0x3
0a1c02  sub r1,r4
0a1c04  shl r1,#0x1
0a1c06  movb RL4,[r1+#0x531c]
0a1c0a  cmpb RL7,RL4
0a1c0c  jmpr cc_NE,0x0a1c84
0a1c0e  mov r4,[r1+#0x531e]
0a1c12  and r4,0xc108
0a1c16  cmp r4,#0x0
0a1c18  jmpr cc_EQ,0x0a1c7a
0a1c1a  movb RL4,[r1+#0x5320]
0a1c1e  movbz r4,RL4
0a1c20  movbz r5,0xc05c
0a1c24  and r4,r5
0a1c26  cmp r4,#0x0
0a1c28  jmpr cc_EQ,0x0a1c70
0a1c2a  movb 0xc061,0xff1e
0a1c2e  cmpb RL7,#0xfa
0a1c32  jmpr cc_EQ,0x0a1c42
0a1c34  cmpb RL7,#0xfb
0a1c38  jmpr cc_EQ,0x0a1c42
0a1c3a  movb 0xc944,RL7
0a1c3e  movb 0xc945,0xff1e
0a1c42  LAB_0a1c42: movb RL4,#0x32
0a1c46  movb 0xc05e,RL4
0a1c4a  movb 0xc05f,RL7
0a1c4e  mov r4,#0x1c9c
0a1c52  mov r5,#0xa
0a1c56  mov 0xc10a,r4
0a1c5a  mov 0xc10c,r5
0a1c5e  movb 0xc940,RL6
0a1c62  mov r4,[r1+#0x5322]
0a1c66  mov r5,[r1+#0x5324]
0a1c6a  calls 0x0df536
0a1c6e  jmpr cc_UC,0x0a1c86
0a1c70  LAB_0a1c70: movb RL4,#0x33
0a1c74  movb 0xc061,RL4
0a1c78  jmpr cc_UC,0x0a1c86
0a1c7a  LAB_0a1c7a: movb RL4,#0x22
0a1c7e  movb 0xc061,RL4
0a1c82  jmpr cc_UC,0x0a1c86
0a1c84  LAB_0a1c84: addb RL6,#0x1
0a1c86  LAB_0a1c86: cmpb RL6,#0x4
0a1c88  jmpr cc_NC,0x0a1c94
0a1c8a  movb RL4,0xc061
0a1c8e  cmpb RL4,#0x31
0a1c92  jmpr cc_EQ,0x0a1bfc
0a1c94  LAB_0a1c94: mov r6,[r0+]
0a1c96  mov r7,[r0+]
0a1c98  mov r8,[r0+]
0a1c9a  rets
*/
