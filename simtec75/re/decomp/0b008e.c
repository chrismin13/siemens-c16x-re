// can_tx_sched @ 0b008e  (206 bytes)

/* per-message countdown 0xC759[7]; at 0 reload period from msg table 0x93274+16*idx, call builder
   from 0x90BDE, transmit (code 0x18); <=3 frames per pass */

void can_tx_sched(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    if (6 < DAT_00d12c) break;
    if (*(char *)((uint3)(DAT_00d12e & 0x3fff) + 0x70000) == '\0') {
      DAT_00c760 = *(byte *)((uint3)DAT_00d12c + 0x90bfa);
      DAT_00d130 = (ushort)DAT_00c760 * 0x10 + -0x4d8c;
      *(undefined1 *)((uint3)(DAT_00d12e & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)((ushort)DAT_00c760 * 0x10 + 0xb276 & 0x3fff) + 0x70000);
      DAT_00d120 = 0x18;
      DAT_00d123 = *(undefined1 *)((uint3)(DAT_00d130 + 3U & 0x3fff) + 0x70000);
      DAT_00d122 = DAT_00c760;
      sys_call_far_r4r5();
      can_api_request(0xd120);
    }
    *(char *)((uint3)(DAT_00d12e & 0x3fff) + 0x70000) =
         *(char *)((uint3)(DAT_00d12e & 0x3fff) + 0x70000) + -1;
    DAT_00d12c = DAT_00d12c + 1;
    DAT_00d12e = DAT_00d12e + 1;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 3);
  if (DAT_00d12c < 7) {
    (&v_sched_q2)[v_sched_q2_wr] = 0x61;
    v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
    if (v_sched_q2_wr == v_sched_q2_rd) {
      v_sys_flags = v_sys_flags | 0x800;
      v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
    }
  }
  return;
}


/* ---- disassembly ----
0b008e  mov [-r0],r8
0b0090  mov r8,#0x0
0b0092  mov r12,0xd12c
0b0096  cmp r12,#0x7
0b0098  jmpa cc_NC,0x0b0120
0b009c  LAB_0b009c: mov r12,0xd12e
0b00a0  movb RL1,[r12]
0b00a2  jmpr cc_NE,0x0b00fa
0b00a4  mov r13,0xd12c
0b00a8  movb RL1,[r13+#0x8bfa]
0b00ac  movb 0xc760,RL1
0b00b0  mov r14,#0xb274
0b00b4  movbz r15,RL1
0b00b6  shl r15,#0x4
0b00b8  add r14,r15
0b00ba  mov 0xd130,r14
0b00be  movb RL2,[r14+#0x2]
0b00c2  movb [r12],RL2
0b00c4  movb RL1,#0x18
0b00c8  movb 0xd120,RL1
0b00cc  mov r12,0xd130
0b00d0  movb RL2,[r12+#0x3]
0b00d4  movb 0xd123,RL2
0b00d8  movb RL3,0xc760
0b00dc  movb 0xd122,RL3
0b00e0  mov r13,0xd12c
0b00e4  shl r13,#0x2
0b00e6  mov r4,[r13+#0x8bde]
0b00ea  mov r5,[r13+#0x8be0]
0b00ee  calls 0x0bfff8
0b00f2  mov r12,#0xd120
0b00f6  calls 0x0981f2
0b00fa  LAB_0b00fa: mov r12,0xd12e
0b00fe  movb RL1,[r12]
0b0100  subb RL1,#0x1
0b0102  movb [r12],RL1
0b0104  sub 0xd12c,0xff1e
0b0108  mov r12,0xd12e
0b010c  add r12,#0x1
0b010e  mov 0xd12e,r12
0b0112  add r8,#0x1
0b0114  cmp r8,#0x3
0b0116  jmpr cc_NC,0x0b0120
0b0118  mov r13,0xd12c
0b011c  cmp r13,#0x7
0b011e  jmpr cc_C,0x0b009c
0b0120  LAB_0b0120: mov r8,0xd12c
0b0124  cmp r8,#0x7
0b0126  jmpr cc_NC,0x0b0158
0b0128  movb RL1,#0x61
0b012c  movbz r12,0xce10
0b0130  movb [r12+#0xce53],RL1
0b0134  movb RL2,0xce10
0b0138  addb RL2,#0x1
0b013a  andb RL2,#0x3f
0b013e  movb 0xce10,RL2
0b0142  cmpb RL2,0xce0f
0b0146  jmpr cc_NE,0x0b0158
0b0148  bset 0xfd96.0xb
0b014a  movb RL3,0xce0f
0b014e  addb RL3,#0x1
0b0150  andb RL3,#0x3f
0b0154  movb 0xce0f,RL3
0b0158  LAB_0b0158: mov r8,[r0+]
0b015a  rets
*/
