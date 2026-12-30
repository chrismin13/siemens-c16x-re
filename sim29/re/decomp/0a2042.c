// kwp_svc_b1_ford_cmd @ 0a2042  (268 bytes)

/* KWP2000 $B1 Ford vendor Write/Command handler (0x91866[20]): scans 9-entry table 0x9180C (0x00B2,
   0x000B, 0x0101, 0x019C/D, 0xF004/10, 0xC905, 0x8012) & returns $F1 */

void kwp_svc_b1_ford_cmd(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  byte bVar6;
  ushort uVar7;
  undefined2 local_a;
  
  sVar3 = v_kwp_buf_ptr;
  kwp_memcpy_rev((short)&local_a + 1,sVar3 + 1,2);
  bVar6 = 0;
  uVar7 = 0x580c;
  v_kwp_nrc = 0xfe;
  uVar5 = v_kwp_msg_len;
  if (uVar5 < 3) {
    v_kwp_nrc = 0x12;
  }
  else {
    do {
      if (*(short *)((uint3)(uVar7 & 0x3fff) + 0xf0000) == local_a) {
        sVar3 = v_kwp_msg_len;
        if (*(byte *)((uint3)(uVar7 + 2 & 0x3fff) + 0xf0000) + 3 == sVar3) {
          uVar5 = v_kwp_session_mask;
          if ((*(byte *)((uint3)(uVar7 + 3 & 0x3fff) + 0xf0000) & uVar5) == 0) {
            v_kwp_nrc = 0x22;
          }
          else {
            bVar1 = v_kwp_sec_mask;
            if ((*(byte *)((uint3)(uVar7 + 4 & 0x3fff) + 0xf0000) & bVar1) == 0) {
              v_kwp_nrc = 0x33;
            }
            else {
              uVar4 = v_kwp_buf_ptr;
              sVar3 = v_kwp_buf_ptr;
              v_kwp_buf_ptr = sVar3 + 3;
              sys_call_far_r4r5();
              v_kwp_buf_ptr = uVar4;
              cVar2 = v_kwp_nrc;
              if (cVar2 == '\0') {
                v_kwp_tx_buf = 0xf1;
                sVar3 = v_kwp_buf_ptr;
                DAT_00c171 = *(undefined1 *)((uint3)(sVar3 + 1U & 0x3fff) + 0xf0000);
                DAT_00c172 = *(undefined1 *)((uint3)(sVar3 + 2U & 0x3fff) + 0xf0000);
                v_kwp_tx_len = 3;
                v_kwp_nrc = 0xff;
                uVar5 = v_kwp_flags;
                v_kwp_flags = uVar5 | 0x20;
              }
            }
          }
        }
        else {
          v_kwp_nrc = 0x12;
        }
      }
      else {
        bVar6 = bVar6 + 1;
        uVar7 = uVar7 + 10;
      }
    } while ((bVar6 < 9) && (cVar2 = v_kwp_nrc, cVar2 == -2));
    cVar2 = v_kwp_nrc;
    if (cVar2 == -2) {
      v_kwp_nrc = 0x31;
    }
  }
  return;
}


/* ---- disassembly ----
0a2042  mov [-r0],r9
0a2044  mov [-r0],r8
0a2046  mov [-r0],r6
0a2048  sub r0,#0x4
0a204a  mov r12,#0x1
0a204c  add r12,r0
0a204e  mov r13,0xc0f6
0a2052  add r13,#0x1
0a2054  mov r14,#0x2
0a2056  calls 0x0a2960
0a205a  movb RL6,#0x0
0a205c  mov r9,#0x580c
0a2060  movb RL4,#0xfe
0a2064  movb 0xc061,RL4
0a2068  mov r4,0xc0fc
0a206c  cmp r4,#0x3
0a206e  jmpr cc_C,0x0a213c
0a2070  LAB_0a2070: mov r4,[r0]
0a2072  mov r5,[r9]
0a2074  cmp r5,r4
0a2076  jmpr cc_NE,0x0a2112
0a2078  movb RL4,[r9+#0x2]
0a207c  movbz r4,RL4
0a207e  add r4,#0x3
0a2080  cmp r4,0xc0fc
0a2084  jmpr cc_NE,0x0a2108
0a2086  movb RL4,[r9+#0x3]
0a208a  movbz r4,RL4
0a208c  and r4,0xc108
0a2090  cmp r4,#0x0
0a2092  jmpr cc_EQ,0x0a20fe
0a2094  movb RL4,[r9+#0x4]
0a2098  movbz r4,RL4
0a209a  movbz r5,0xc05c
0a209e  and r4,r5
0a20a0  cmp r4,#0x0
0a20a2  jmpr cc_EQ,0x0a20f4
0a20a4  mov r8,0xc0f6
0a20a8  mov r4,0xc0f6
0a20ac  add r4,#0x3
0a20ae  mov 0xc0f6,r4
0a20b2  mov r4,[r9+#0x6]
0a20b6  mov r5,[r9+#0x8]
0a20ba  calls 0x0df536
0a20be  mov 0xc0f6,r8
0a20c2  movb RL4,0xc061
0a20c6  cmpb RL4,#0x0
0a20c8  jmpr cc_NE,0x0a2118
0a20ca  movb RL5,#0xf1
0a20ce  movb 0xc170,RL5
0a20d2  mov r4,0xc0f6
0a20d6  movb RL3,[r4+#0x1]
0a20da  movb 0xc171,RL3
0a20de  movb RL2,[r4+#0x2]
0a20e2  movb 0xc172,RL2
0a20e6  mov r5,#0x3
0a20e8  mov 0xc10e,r5
0a20ec  movb 0xc061,0xff1e
0a20f0  bset 0xfd06.0x5
0a20f2  jmpr cc_UC,0x0a2118
0a20f4  LAB_0a20f4: movb RL4,#0x33
0a20f8  movb 0xc061,RL4
0a20fc  jmpr cc_UC,0x0a2118
0a20fe  LAB_0a20fe: movb RL4,#0x22
0a2102  movb 0xc061,RL4
0a2106  jmpr cc_UC,0x0a2118
0a2108  LAB_0a2108: movb RL4,#0x12
0a210c  movb 0xc061,RL4
0a2110  jmpr cc_UC,0x0a2118
0a2112  LAB_0a2112: addb RL6,#0x1
0a2114  add r9,#0xa
0a2118  LAB_0a2118: cmpb RL6,#0x9
0a211c  jmpr cc_NC,0x0a2128
0a211e  movb RL4,0xc061
0a2122  cmpb RL4,#0xfe
0a2126  jmpr cc_EQ,0x0a2070
0a2128  LAB_0a2128: movb RL4,0xc061
0a212c  cmpb RL4,#0xfe
0a2130  jmpr cc_NE,0x0a2144
0a2132  movb RL5,#0x31
0a2136  movb 0xc061,RL5
0a213a  jmpr cc_UC,0x0a2144
0a213c  LAB_0a213c: movb RL4,#0x12
0a2140  movb 0xc061,RL4
0a2144  LAB_0a2144: add r0,#0x4
0a2146  mov r6,[r0+]
0a2148  mov r8,[r0+]
0a214a  mov r9,[r0+]
0a214c  rets
*/
