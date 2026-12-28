// diag_send_resp_3b_ae @ 0b20e6  (170 bytes)

/* Answers on CAN 0x490 for the requests that come on 0x488 (Car Pass and immobiliser work). Takes
   the lowest set bit 0 to 8 of R12 and looks up table 0x90C22 (value, kind): kind 0 = 7B + value
   (done), kind 1 = 7F 3B + error, kind 2 = 7F AE + error. Sends 8 bytes as message 0x12, then
   clears the request word D150 and sets C790 = 0xFF. Called by 0b149e, 0b1ed6, 0b1f80, 0b2190 */

void diag_send_resp_3b_ae(ushort param_1)

{
  undefined1 uVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = 0;
  do {
    uVar3 = param_1 & 1 << uVar4;
    if (uVar3 != 0) break;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 9);
  uVar1 = *(undefined1 *)((uint3)(uVar4 << 1) + 0x90c22);
  cVar2 = *(char *)((uint3)(uVar4 << 1) + 0x90c23);
  if (cVar2 == '\0') {
    v_can_tx_buf = 2;
    DAT_00d125 = 0x7b;
    DAT_00d126 = uVar1;
  }
  else if (cVar2 == '\x01') {
    v_can_tx_buf = 3;
    DAT_00d125 = 0x7f;
    DAT_00d126 = 0x3b;
    DAT_00d127 = uVar1;
  }
  else if (cVar2 == '\x02') {
    v_can_tx_buf = 0x7f;
    DAT_00d125 = 0xae;
    DAT_00d126 = uVar1;
  }
  DAT_00d120 = 0x18;
  DAT_00d123 = DAT_093397;
  DAT_00d122 = 0x12;
  can_api_request(0xd120,uVar3);
  v_diag_resp_req = 0;
  DAT_00c790 = 0xff;
  return;
}


/* ---- disassembly ----
0b20e6  mov r13,#0x0
0b20e8  LAB_0b20e8: mov r14,#0x1
0b20ea  shl r14,r13
0b20ec  mov r15,r12
0b20ee  and r15,r14
0b20f0  jmpr cc_NE,0x0b20fa
0b20f2  add r13,#0x1
0b20f4  cmp r13,#0x9
0b20f8  jmpr cc_C,0x0b20e8
0b20fa  LAB_0b20fa: mov r14,r13
0b20fc  shl r14,#0x1
0b20fe  movb RL1,[r14+#0x8c22]
0b2102  movbz r12,RL1
0b2104  movb RL1,[r14+#0x8c23]
0b2108  movbz r13,RL1
0b210a  jmpr cc_EQ,0x0b2116
0b210c  cmp r13,#0x1
0b210e  jmpr cc_EQ,0x0b2126
0b2110  cmp r13,#0x2
0b2112  jmpr cc_EQ,0x0b214a
0b2114  jmpr cc_UC,0x0b2166
0b2116  LAB_0b2116: movb RL1,#0x2
0b2118  movb 0xd124,RL1
0b211c  movb RL2,#0x7b
0b2120  movb 0xd125,RL2
0b2124  jmpr cc_UC,0x0b215a
0b2126  LAB_0b2126: movb RL1,#0x3
0b2128  movb 0xd124,RL1
0b212c  movb RL2,#0x7f
0b2130  movb 0xd125,RL2
0b2134  movb RL3,#0x3b
0b2138  movb 0xd126,RL3
0b213c  mov r4,r12
0b213e  movb 0xd127,RL4
0b2142  movb RL5,#0x4
0b2144  movb 0xd123,RL5
0b2148  jmpr cc_UC,0x0b2166
0b214a  LAB_0b214a: movb RL1,#0x7f
0b214e  movb 0xd124,RL1
0b2152  movb RL2,#0xae
0b2156  movb 0xd125,RL2
0b215a  LAB_0b215a: mov r1,r12
0b215c  movb 0xd126,RL1
0b2160  movb RL2,#0x3
0b2162  movb 0xd123,RL2
0b2166  LAB_0b2166: movb RL1,#0x18
0b216a  movb 0xd120,RL1
0b216e  movb RL2,0xb397
0b2172  movb 0xd123,RL2
0b2176  movb RL3,#0x12
0b217a  movb 0xd122,RL3
0b217e  mov r12,#0xd120
0b2182  calls 0x0981f2
0b2186  mov 0xd150,0xff1c
0b218a  movb 0xc790,0xff1e
0b218e  rets
*/
