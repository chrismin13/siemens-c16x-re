// can_isotp_send_cf @ 0993fa  (168 bytes)

/* task 0x48: send next consecutive frame 0x2n (seq F407, data ptr F40C, remaining F3F8), re-arm
   STmin timer (F5EE) or N_Bs timer (F606) */

void can_isotp_send_cf(void)

{
  ushort uVar1;
  byte bVar2;
  
  if (DAT_00f414 < DAT_00f404) {
    v_swtmr_5ms = 1;
    return;
  }
  if (v_isotp_remain < 7) {
    bVar2 = 2;
    do {
      (&DAT_00f8f3)[bVar2] = 0x55;
      bVar2 = bVar2 + 1;
    } while (bVar2 < 8);
  }
  DAT_00f8f2 = 8;
  DAT_00f8f3 = v_isotp_sn | 0x20;
  bVar2 = 1;
  do {
    if (v_isotp_remain == 0) break;
    uVar1 = v_isotp_buf_ptr & 0x3fff;
    v_isotp_buf_ptr = v_isotp_buf_ptr + 1;
    (&DAT_00f8f3)[bVar2] = *(undefined1 *)((uint3)uVar1 + 0x70000);
    v_isotp_remain = v_isotp_remain - 1;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 8);
  v_isotp_sn = v_isotp_sn + 1 & 0xf;
  DAT_00f408 = DAT_00f408 + '\x01';
  DAT_00f414 = 0;
  v_isotp_timer = 0x65;
  DAT_00f8ee = 0x2a;
  DAT_00f8f0 = *(undefined2 *)((uint3)DAT_00f44a * 0x10 + 0x93282);
  can_drv_process(0xf8ee);
  return;
}


/* ---- disassembly ----
0993fa  movbz r12,0xf404
0993fe  cmp r12,0xf414
099402  jmpa cc_UGT,0x09949a
099406  mov r12,0xf3f8
09940a  cmp r12,#0x7
09940c  jmpr cc_NC,0x099422
09940e  movb RL1,#0x2
099410  LAB_099410: movb RL2,#0x55
099414  movbz r12,RL1
099416  movb [r12+#0xf8f3],RL2
09941a  caseD_85: addb RL1,#0x1
09941c  cmpb RL1,#0x8
099420  jmpr cc_C,0x099410
099422  LAB_099422: movb RL1,#0x8
099424  movb 0xf8f2,RL1
099428  movb RL2,0xf407
09942c  bset r2.0x5
09942e  movb 0xf8f3,RL2
099432  movb RL1,#0x1
099434  mov r12,0xf3f8
099438  cmp r12,#0x0
09943a  jmpr cc_ULE,0x099460
09943c  LAB_09943c: mov r12,0xf40c
099440  movb RL2,[r12+]
099442  mov 0xf40c,r12
099446  movbz r13,RL1
099448  movb [r13+#0xf8f3],RL2
09944c  add 0xf3f8,0xff1e
099450  addb RL1,#0x1
099452  cmpb RL1,#0x8
099456  jmpr cc_NC,0x099460
099458  mov r12,0xf3f8
09945c  cmp r12,#0x0
09945e  jmpr cc_UGT,0x09943c
099460  LAB_099460: subb 0xf407,0xff1e
099464  movb RL1,#0xf
099466  andb 0xf407,RL1
09946a  subb 0xf408,0xff1e
09946e  mov 0xf414,0xff1c
099472  mov r12,#0x65
099476  mov 0xf606,r12
09947a  movb RL2,#0x2a
09947e  movb 0xf8ee,RL2
099482  movbz r13,0xf44a
099486  shl r13,#0x4
099488  mov r14,[r13+#0xb282]
09948c  mov 0xf8f0,r14
099490  mov r12,#0xf8ee
099494  calls 0x098d26
099498  rets
09949a  LAB_09949a: mov r12,#0x1
09949c  mov 0xf5ee,r12
0994a0  rets
*/
