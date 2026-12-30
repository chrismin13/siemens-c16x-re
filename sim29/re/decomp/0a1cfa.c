// kwp_svc_33_routine_res @ 0a1cfa  (296 bytes)

/* KWP2000 $33 RequestRoutineResultsByLocalIdentifier handler (0x91866[13]): returns completion
   status & on-demand KOEO/KOER DTC results via 0a351e ($73 response) */

void kwp_svc_33_routine_res(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  undefined1 uVar5;
  char cVar6;
  byte bVar7;
  byte local_a [2];
  
  sVar3 = v_kwp_buf_ptr;
  cVar1 = *(char *)((uint3)(sVar3 + 1U & 0x3fff) + 0xf0000);
  bVar7 = 0;
  v_kwp_nrc = 0x31;
  do {
    if (cVar1 == *(char *)((ushort)bVar7 * 0xe + 0x531c)) {
      uVar4 = v_kwp_session_mask;
      if ((*(ushort *)((uint3)((ushort)bVar7 * 0xe) + 0x9131e) & uVar4) == 0) {
        v_kwp_nrc = 0x22;
      }
      else {
        bVar2 = v_kwp_sec_mask;
        if ((*(byte *)((uint3)((ushort)bVar7 * 0xe) + 0x91320) & bVar2) == 0) {
          v_kwp_nrc = 0x33;
        }
        else {
          cVar6 = v_kwp_last_rid;
          if ((*(char *)((uint3)((ushort)bVar7 * 0xe) + 0x9131c) == cVar6) &&
             (cVar6 = v_kwp_rid_result, cVar6 != -1)) {
            cVar6 = kwp_selftest_dtc_pack(0x86,local_a,0xc173);
            if ((cVar6 == '\x01') || (cVar6 == '\0')) {
              v_kwp_nrc = 0xff;
              v_kwp_tx_len = local_a[0] + 3;
              v_kwp_tx_buf = 0x73;
              DAT_00c171 = *(undefined1 *)((uint3)((ushort)bVar7 * 0xe) + 0x9131c);
              uVar5 = v_kwp_rid_result;
              DAT_00c172 = uVar5;
              uVar4 = v_kwp_flags;
              v_kwp_flags = uVar4 | 0x20;
              v_kwp_rid_result = 0xff;
            }
            else {
              v_kwp_nrc = 0x22;
            }
          }
          else {
            uVar4 = v_kwp_flags;
            if ((uVar4 & 0x80) == 0) {
              v_kwp_nrc = 0x22;
            }
            else {
              v_kwp_nrc = 0x21;
            }
          }
        }
      }
    }
    else {
      bVar7 = bVar7 + 1;
    }
  } while ((bVar7 < 4) && (cVar6 = v_kwp_nrc, cVar6 == '1'));
  return;
}


/* ---- disassembly ----
0a1cfa  mov [-r0],r9
0a1cfc  mov [-r0],r8
0a1cfe  mov [-r0],r7
0a1d00  mov [-r0],r6
0a1d02  sub r0,#0x2
0a1d04  mov r9,#0xc173
0a1d08  mov r4,0xc0f6
0a1d0c  movb RL5,[r4+#0x1]
0a1d10  mov r8,r5
0a1d12  movb RL6,#0x0
0a1d14  movb RL4,#0x31
0a1d18  movb 0xc061,RL4
0a1d1c  LAB_0a1d1c: mov r2,#0x531c
0a1d20  movbz r4,RL6
0a1d22  mov r5,r4
0a1d24  shl r5,#0x3
0a1d26  sub r5,r4
0a1d28  shl r5,#0x1
0a1d2a  add r2,r5
0a1d2c  mov r4,r8
0a1d2e  cmpb RL4,[r2]
0a1d30  jmpr cc_NE,0x0a1e04
0a1d32  movbz r4,RL6
0a1d34  mov r5,r4
0a1d36  shl r5,#0x3
0a1d38  sub r5,r4
0a1d3a  shl r5,#0x1
0a1d3c  mov r4,[r5+#0x531e]
0a1d40  and r4,0xc108
0a1d44  cmp r4,#0x0
0a1d46  jmpr cc_EQ,0x0a1dfa
0a1d48  movbz r4,RL6
0a1d4a  mov r5,r4
0a1d4c  shl r5,#0x3
0a1d4e  sub r5,r4
0a1d50  shl r5,#0x1
0a1d52  movb RL4,[r5+#0x5320]
0a1d56  movbz r4,RL4
0a1d58  movbz r5,0xc05c
0a1d5c  and r4,r5
0a1d5e  cmp r4,#0x0
0a1d60  jmpr cc_EQ,0x0a1df0
0a1d62  movbz r4,RL6
0a1d64  mov r5,r4
0a1d66  shl r5,#0x3
0a1d68  sub r5,r4
0a1d6a  shl r5,#0x1
0a1d6c  movb RL4,[r5+#0x531c]
0a1d70  cmpb RL4,0xc944
0a1d74  jmpr cc_NE,0x0a1dd8
0a1d76  movb RL4,0xc945
0a1d7a  cmpb RL4,#0xff
0a1d7e  jmpr cc_EQ,0x0a1dd8
0a1d80  mov r12,#0x86
0a1d84  mov r13,r0
0a1d86  mov r14,r9
0a1d88  calls 0x0a351e
0a1d8c  movb RL7,RL4
0a1d8e  cmpb RL7,#0x1
0a1d90  jmpr cc_EQ,0x0a1d96
0a1d92  cmpb RL7,#0x0
0a1d94  jmpr cc_NE,0x0a1dce
0a1d96  LAB_0a1d96: movb 0xc061,0xff1e
0a1d9a  movb RL4,[r0]
0a1d9c  movbz r4,RL4
0a1d9e  add r4,#0x3
0a1da0  mov 0xc10e,r4
0a1da4  movb RL4,#0x73
0a1da8  movb 0xc170,RL4
0a1dac  movbz r4,RL6
0a1dae  mov r5,r4
0a1db0  shl r5,#0x3
0a1db2  sub r5,r4
0a1db4  shl r5,#0x1
0a1db6  movb RL4,[r5+#0x531c]
0a1dba  movb 0xc171,RL4
0a1dbe  movb RL5,0xc945
0a1dc2  movb 0xc172,RL5
0a1dc6  bset 0xfd06.0x5
0a1dc8  movb 0xc945,0xff1e
0a1dcc  jmpr cc_UC,0x0a1e06
0a1dce  LAB_0a1dce: movb RL4,#0x22
0a1dd2  movb 0xc061,RL4
0a1dd6  jmpr cc_UC,0x0a1e06
0a1dd8  LAB_0a1dd8: jnb 0xfd06.0x7,0x0a1de6
0a1ddc  movb RL4,#0x21
0a1de0  movb 0xc061,RL4
0a1de4  jmpr cc_UC,0x0a1e06
0a1de6  LAB_0a1de6: movb RL4,#0x22
0a1dea  movb 0xc061,RL4
0a1dee  jmpr cc_UC,0x0a1e06
0a1df0  LAB_0a1df0: movb RL4,#0x33
0a1df4  movb 0xc061,RL4
0a1df8  jmpr cc_UC,0x0a1e06
0a1dfa  LAB_0a1dfa: movb RL4,#0x22
0a1dfe  movb 0xc061,RL4
0a1e02  jmpr cc_UC,0x0a1e06
0a1e04  LAB_0a1e04: addb RL6,#0x1
0a1e06  LAB_0a1e06: cmpb RL6,#0x4
0a1e08  jmpr cc_NC,0x0a1e16
0a1e0a  movb RL4,0xc061
0a1e0e  cmpb RL4,#0x31
0a1e12  jmpa cc_EQ,0x0a1d1c
0a1e16  LAB_0a1e16: add r0,#0x2
0a1e18  mov r6,[r0+]
0a1e1a  mov r7,[r0+]
0a1e1c  mov r8,[r0+]
0a1e1e  mov r9,[r0+]
0a1e20  rets
*/
