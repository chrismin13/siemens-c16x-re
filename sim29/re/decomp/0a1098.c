// can1_tx_sched_task @ 0a1098  (212 bytes)

/* Task 0x34 (Q2 self-requeueing) CAN1 periodic TX dispatcher: processes up to 4 of 11 periodic TX
   frames (list 0x912FC -> desc 0x904C6+18*idx) per invocation, packs via far cb & calls
   can_api_request cmd 0x14 */

void can1_tx_sched_task(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  for (; (uVar1 < 4 && (v_can1_tx_sched_idx < 0xb)); v_can1_tx_sched_idx = v_can1_tx_sched_idx + 1)
  {
    if (*(char *)((uint3)(v_can1_tx_cnt_ptr & 0x3fff) + 0xf0000) == '\0') {
      DAT_00f3d8 = *(byte *)((uint3)v_can1_tx_sched_idx + 0x912fc);
      DAT_00f5da = (ushort)DAT_00f3d8 * 0x12 + 0x44c6;
      *(undefined1 *)((uint3)(v_can1_tx_cnt_ptr & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)((ushort)DAT_00f3d8 * 0x12 + 0x44ca & 0x3fff) + 0xf0000);
      DAT_00c934 = 0x14;
      DAT_00c937 = *(undefined1 *)((uint3)(DAT_00f5da + 5U & 0x3fff) + 0xf0000);
      DAT_00c936 = DAT_00f3d8;
      sys_call_far_r4r5();
      can_api_request(0xc934);
    }
    *(char *)((uint3)(v_can1_tx_cnt_ptr & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(v_can1_tx_cnt_ptr & 0x3fff) + 0xf0000) + -1;
    v_can1_tx_cnt_ptr = v_can1_tx_cnt_ptr + 1;
    uVar1 = uVar1 + 1;
  }
  if (v_can1_tx_sched_idx < 0xb) {
    *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x34;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == v_sched_q2_head) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x80;
      v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
    }
  }
  return;
}


/* ---- disassembly ----
0a1098  mov [-r0],r9
0a109a  mov r9,#0x0
0a109c  jmpr cc_UC,0x0a1120
0a109e  LAB_0a109e: mov r4,0xf5de
0a10a2  movb RL5,[r4]
0a10a4  cmpb RL5,#0x0
0a10a6  jmpr cc_NE,0x0a110c
0a10a8  mov r5,0xf5dc
0a10ac  movb RL4,[r5+#0x52fc]
0a10b0  movb 0xf3d8,RL4
0a10b4  mov r4,#0x44c6
0a10b8  movbz r2,0xf3d8
0a10bc  mov r3,r2
0a10be  shl r3,#0x3
0a10c0  add r3,r2
0a10c2  shl r3,#0x1
0a10c4  add r4,r3
0a10c6  mov 0xf5da,r4
0a10ca  movb RL5,[r4+#0x4]
0a10ce  mov r2,0xf5de
0a10d2  movb [r2],RL5
0a10d4  movb RL4,#0x14
0a10d8  movb 0xc934,RL4
0a10dc  mov r4,0xf5da
0a10e0  movb RL5,[r4+#0x5]
0a10e4  movb 0xc937,RL5
0a10e8  movb RL4,0xf3d8
0a10ec  movb 0xc936,RL4
0a10f0  mov r4,0xf5dc
0a10f4  shl r4,#0x2
0a10f6  mov r10,r4
0a10f8  mov r4,[r10+#0x52d0]
0a10fc  mov r5,[r10+#0x52d2]
0a1100  calls 0x0df536
0a1104  mov r12,#0xc934
0a1108  calls 0x0e4200
0a110c  LAB_0a110c: mov r4,0xf5de
0a1110  movb RL5,[r4]
0a1112  subb RL5,#0x1
0a1114  movb [r4],RL5
0a1116  sub 0xf5dc,0xff1e
0a111a  sub 0xf5de,0xff1e
0a111e  add r9,#0x1
0a1120  LAB_0a1120: cmp r9,#0x4
0a1122  jmpr cc_NC,0x0a112e
0a1124  mov r4,0xf5dc
0a1128  cmp r4,#0xb
0a112c  jmpr cc_C,0x0a109e
0a112e  LAB_0a112e: mov r4,0xf5dc
0a1132  cmp r4,#0xb
0a1136  jmpr cc_NC,0x0a1168
0a1138  movb RL4,#0x34
0a113c  movbz r5,0xf433
0a1140  movb [r5+#0xf456],RL4
0a1144  movb RL4,0xf433
0a1148  addb RL4,#0x1
0a114a  andb RL4,#0x7f
0a114e  movb 0xf433,RL4
0a1152  cmpb RL4,0xf432
0a1156  jmpr cc_NE,0x0a1168
0a1158  bset 0xfd96.0x7
0a115a  movb RL5,0xf432
0a115e  addb RL5,#0x1
0a1160  andb RL5,#0x7f
0a1164  movb 0xf432,RL5
0a1168  LAB_0a1168: mov r9,[r0+]
0a116a  rets
*/
