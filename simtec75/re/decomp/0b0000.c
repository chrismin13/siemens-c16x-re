// can_api_request_cont @ 0b0000  (82 bytes)

/* Second part of can_api_request: codes 0x0E to 0x12 through table 0x90C02. 0x0E fetches a received
   message and calls its handler, 0x0F, 0x11 and 0x12 only call the handler, 0x10 runs 0ad5b6
   (handler table 0x93278, 16 bytes per message) */

short switchD_0b41ba::can_api_request_cont(ushort param_1)

{
  undefined2 in_r4;
  byte bVar1;
  byte extraout_RH4;
  byte extraout_RH4_00;
  byte extraout_RH4_01;
  
  bVar1 = (byte)((ushort)in_r4 >> 8);
  switch(*(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000)) {
  case 0xe:
    DAT_00d120 = 0x16;
    DAT_00d122 = *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
    can_api_request(0xd120);
  case 0x11:
    sys_call_far_r4r5();
    bVar1 = extraout_RH4_00;
    break;
  case 0xf:
  case 0x12:
    sys_call_far_r4r5();
    bVar1 = extraout_RH4_01;
    break;
  case 0x10:
    diag_stub_ret();
    bVar1 = extraout_RH4;
  }
  return (ushort)bVar1 << 8;
}


/* ---- disassembly ----
0b0000  movb RL1,[r12]
0b0002  caseD_ee: subb RL1,#0xe
0b0006  cmpb RL1,#0x4
0b0008  caseD_a2: jmpr cc_UGT,0x0b0062
0b000a  caseD_d1: movbz r13,RL1
0b000c  caseD_a0: shl r13,#0x1
0b000e  add r13,#0x8c02
0b0012  mov r13,[r13]
0b0014  switchD: jmpi cc_UC,[r13]
0b0016  caseD_10: calls 0x0ad5b6
0b001a  jmpr cc_UC,0x0b0062
0b001c  caseD_1d: movb RL1,#0x16
0b0020  movb 0xd120,RL1
0b0024  movb RL2,[r12+#0x2]
0b0028  movb 0xd122,RL2
0b002c  mov [-r0],r12
0b002e  mov r12,#0xd120
0b0032  calls 0x0981f2
0b0036  mov r12,[r0+]
0b0038  caseD_11: movb RL1,[r12+#0x2]
0b003c  movbz r12,RL1
0b003e  shl r12,#0x4
0b0040  mov r4,[r12+#0xb278]
0b0044  mov r5,[r12+#0xb27a]
0b0048  calls 0x0bfff8
0b004c  jmpr cc_UC,0x0b0062
0b0062  default: movb RL4,#0x0
0b0064  rets
*/
