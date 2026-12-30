// kwp_svc_2f_io_ctrl @ 0a1b56  (130 bytes)

/* KWP2000 $2F InputOutputControlByCommonIdentifier handler (0x91866[10]): scans 8-entry actuator
   table 0x917BC (DIDs 0x0011..0x16E8) & dispatches to 0a24b4 */

void kwp_svc_2f_io_ctrl(void)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  byte bVar4;
  undefined2 local_4;
  
  uVar3 = v_kwp_msg_len;
  if (uVar3 < 4) {
    v_kwp_nrc = 0x12;
  }
  else {
    sVar2 = v_kwp_buf_ptr;
    kwp_memcpy_rev((short)&local_4 + 1,sVar2 + 1,2);
    bVar4 = 0;
    v_kwp_nrc = 0xfe;
    do {
      if (*(short *)((uint3)((ushort)bVar4 * 10) + 0x917bc) == local_4) {
        v_kwp_nrc = 0xff;
        sys_call_far_r4r5(bVar4);
      }
      else {
        bVar4 = bVar4 + 1;
      }
    } while ((bVar4 < 8) && (cVar1 = v_kwp_nrc, cVar1 == -2));
    cVar1 = v_kwp_nrc;
    if (cVar1 == -2) {
      v_kwp_nrc = 0x31;
    }
  }
  return;
}


/* ---- disassembly ----
0a1b56  mov [-r0],r6
0a1b58  sub r0,#0x2
0a1b5a  mov r4,0xc0fc
0a1b5e  cmp r4,#0x4
0a1b60  jmpr cc_C,0x0a1bca
0a1b62  mov r12,#0x1
0a1b64  add r12,r0
0a1b66  mov r13,0xc0f6
0a1b6a  add r13,#0x1
0a1b6c  mov r14,#0x2
0a1b6e  calls 0x0a2960
0a1b72  movb RL6,#0x0
0a1b74  movb RL4,#0xfe
0a1b78  movb 0xc061,RL4
0a1b7c  LAB_0a1b7c: movbz r4,RL6
0a1b7e  mov r1,r4
0a1b80  shl r1,#0x2
0a1b82  add r1,r4
0a1b84  shl r1,#0x1
0a1b86  mov r4,[r1+#0x57bc]
0a1b8a  mov r5,[r0]
0a1b8c  cmp r4,r5
0a1b8e  jmpr cc_NE,0x0a1ba4
0a1b90  movb 0xc061,0xff1e
0a1b94  movbz r12,RL6
0a1b96  mov r4,[r1+#0x57c2]
0a1b9a  mov r5,[r1+#0x57c4]
0a1b9e  calls 0x0df536
0a1ba2  jmpr cc_UC,0x0a1ba6
0a1ba4  LAB_0a1ba4: addb RL6,#0x1
0a1ba6  LAB_0a1ba6: cmpb RL6,#0x8
0a1baa  jmpr cc_NC,0x0a1bb6
0a1bac  movb RL4,0xc061
0a1bb0  cmpb RL4,#0xfe
0a1bb4  jmpr cc_EQ,0x0a1b7c
0a1bb6  LAB_0a1bb6: movb RL4,0xc061
0a1bba  cmpb RL4,#0xfe
0a1bbe  jmpr cc_NE,0x0a1bd2
0a1bc0  movb RL5,#0x31
0a1bc4  movb 0xc061,RL5
0a1bc8  jmpr cc_UC,0x0a1bd2
0a1bca  LAB_0a1bca: movb RL4,#0x12
0a1bce  movb 0xc061,RL4
0a1bd2  LAB_0a1bd2: add r0,#0x2
0a1bd4  mov r6,[r0+]
0a1bd6  rets
*/
