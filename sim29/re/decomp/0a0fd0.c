// can1_app_event_cb @ 0a0fd0  (182 bytes)

/* CAN1 upper-layer event router (called by can_api_request 0e4200): handles events 0x0A (RX read +
   app cb), 0x0B/0x0D/0x0E (app far cb via 0df536), 0x0C (stop KWP S3 timer 0a2c8e) */

short can1_app_event_cb(ushort param_1)

{
  undefined2 in_r4;
  byte bVar1;
  byte extraout_RH4;
  byte extraout_RH4_00;
  byte extraout_RH4_01;
  byte extraout_RH4_02;
  byte extraout_RH4_03;
  
  bVar1 = (byte)((ushort)in_r4 >> 8);
  switch(*(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000)) {
  case 10:
    DAT_00c934 = 0x12;
    DAT_00c936 = *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
    can_api_request(0xc934);
    sys_call_far_r4r5();
    bVar1 = extraout_RH4_02;
    break;
  case 0xb:
    sys_call_far_r4r5();
    bVar1 = extraout_RH4_03;
    break;
  case 0xc:
    kwp_s3_timer_stop();
    bVar1 = extraout_RH4_00;
    break;
  case 0xd:
    sys_call_far_r4r5();
    bVar1 = extraout_RH4_01;
    break;
  case 0xe:
    sys_call_far_r4r5();
    bVar1 = extraout_RH4;
  }
  return (ushort)bVar1 << 8;
}


/* ---- disassembly ----
0a0fd0  mov [-r0],r9
0a0fd2  mov [-r0],r6
0a0fd4  mov r9,r12
0a0fd6  movb RL4,[r9]
0a0fd8  subb RL4,#0xa
0a0fdc  cmpb RL4,#0x4
0a0fde  jmpr cc_UGT,0x0a107e
0a0fe0  movbz r4,RL4
0a0fe2  shl r4,#0x1
0a0fe4  add r4,#0x5308
0a0fe8  mov r4,[r4]
0a0fea  switchD: jmpi cc_UC,[r4]
0a0fec  caseD_e: movb RL4,[r9+#0x2]
0a0ff0  movbz r4,RL4
0a0ff2  mov r5,r4
0a0ff4  shl r5,#0x3
0a0ff6  add r5,r4
0a0ff8  shl r5,#0x1
0a0ffa  mov r10,r5
0a0ffc  mov r4,[r10+#0x44d0]
0a1000  mov r5,[r10+#0x44d2]
0a1004  calls 0x0df536
0a1008  jmpr cc_UC,0x0a107e
0a100a  caseD_c: calls 0x0a2c8e
0a100e  jmpr cc_UC,0x0a107e
0a1010  caseD_d: movb RL4,[r9+#0x2]
0a1014  movbz r4,RL4
0a1016  mov r5,r4
0a1018  shl r5,#0x3
0a101a  add r5,r4
0a101c  shl r5,#0x1
0a101e  mov r10,r5
0a1020  mov r4,[r10+#0x44cc]
0a1024  mov r5,[r10+#0x44ce]
0a1028  calls 0x0df536
0a102c  jmpr cc_UC,0x0a107e
0a102e  caseD_a: movb RL4,#0x12
0a1032  movb 0xc934,RL4
0a1036  mov r6,r9
0a1038  add r6,#0x2
0a103a  movb 0xc936,[r6]
0a103e  mov r12,#0xc934
0a1042  calls 0x0e4200
0a1046  movb RL4,[r6]
0a1048  movbz r4,RL4
0a104a  mov r5,r4
0a104c  shl r5,#0x3
0a104e  add r5,r4
0a1050  shl r5,#0x1
0a1052  mov r10,r5
0a1054  mov r4,[r10+#0x44cc]
0a1058  mov r5,[r10+#0x44ce]
0a105c  calls 0x0df536
0a1060  jmpr cc_UC,0x0a107e
0a1062  caseD_b: movb RL4,[r9+#0x2]
0a1066  movbz r4,RL4
0a1068  mov r5,r4
0a106a  shl r5,#0x3
0a106c  add r5,r4
0a106e  shl r5,#0x1
0a1070  mov r10,r5
0a1072  mov r4,[r10+#0x44d0]
0a1076  mov r5,[r10+#0x44d2]
0a107a  calls 0x0df536
0a107e  default: movb RL4,#0x0
0a1080  mov r6,[r0+]
0a1082  mov r9,[r0+]
0a1084  rets
*/
