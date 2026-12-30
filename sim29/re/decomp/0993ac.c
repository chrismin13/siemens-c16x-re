// sys_sched_slot_10ms @ 0993ac  (976 bytes)

/* 10 ms scheduler slot (called by 09a6d2): services WDT (WDTCON=0xEA01, SRVWDT), sets 0xFD92.6,
   queues Q1 (0x16,0x17,0x0D..0x15) & Q2 (0x2D..0x31,0x2C,0x3A); if cal-RAM dev mode (0xFD96.9 &&
   0xF4F7==3) queues Q1 0x25 & calls CCP DAQ 0a4a26 */

void sys_sched_slot_10ms(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  WDTCON = 0xea01;
  __service_watchdog();
  uVar2 = DAT_00fd92;
  DAT_00fd92 = uVar2 | 0x40;
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x16;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x17;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0xd;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0xe;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0xf;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x10;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x11;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x12;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x13;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x14;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x15;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x2d;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x2e;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x2f;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x30;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x31;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x2c;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x3a;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  if ((DAT_00f4f7 == '\x03') && (uVar1 = DAT_00fd96, ((byte)((ushort)uVar1 >> 8) & 2) == 2)) {
    *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x25;
    DAT_00f431 = DAT_00f431 + 1 & 0x1f;
    if (DAT_00f431 == v_sched_q1_head) {
      uVar2 = DAT_00fd96;
      DAT_00fd96 = uVar2 | 0x40;
      v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
    }
    uVar2 = v_crk_sync_flags;
    if (((uVar2 & 0x400) == 0) || (uVar2 = v_crk_sync_flags, (uVar2 & 0x80) != 0)) {
      uVar2 = (ushort)(byte)(DAT_0fffee + 1) % 4;
      DAT_0fffee = (char)uVar2;
      ccp_daq_list_send(uVar2);
    }
  }
  return;
}


/* ---- disassembly ----
0993ac  mov 0xffae,#0xea01
0993b0  srvwdt
0993b4  bset 0xfd92.0x6
0993b6  movb RL4,#0x16
0993ba  movbz r5,0xf431
0993be  movb [r5+#0xf436],RL4
0993c2  movb RL4,0xf431
0993c6  addb RL4,#0x1
0993c8  andb RL4,#0x1f
0993cc  movb 0xf431,RL4
0993d0  cmpb RL4,0xf430
0993d4  jmpr cc_NE,0x0993e6
0993d6  bset 0xfd96.0x6
0993d8  movb RL5,0xf430
0993dc  addb RL5,#0x1
0993de  andb RL5,#0x1f
0993e2  movb 0xf430,RL5
0993e6  LAB_0993e6: movb RL4,#0x17
0993ea  movbz r5,0xf431
0993ee  movb [r5+#0xf436],RL4
0993f2  movb RL4,0xf431
0993f6  addb RL4,#0x1
0993f8  andb RL4,#0x1f
0993fc  movb 0xf431,RL4
099400  cmpb RL4,0xf430
099404  jmpr cc_NE,0x099416
099406  bset 0xfd96.0x6
099408  movb RL5,0xf430
09940c  addb RL5,#0x1
09940e  andb RL5,#0x1f
099412  movb 0xf430,RL5
099416  LAB_099416: movb RL4,#0xd
099418  movbz r5,0xf431
09941c  movb [r5+#0xf436],RL4
099420  movb RL4,0xf431
099424  addb RL4,#0x1
099426  andb RL4,#0x1f
09942a  movb 0xf431,RL4
09942e  cmpb RL4,0xf430
099432  jmpr cc_NE,0x099444
099434  bset 0xfd96.0x6
099436  movb RL5,0xf430
09943a  addb RL5,#0x1
09943c  andb RL5,#0x1f
099440  movb 0xf430,RL5
099444  LAB_099444: movb RL4,#0xe
099446  movbz r5,0xf431
09944a  movb [r5+#0xf436],RL4
09944e  movb RL4,0xf431
099452  addb RL4,#0x1
099454  andb RL4,#0x1f
099458  movb 0xf431,RL4
09945c  cmpb RL4,0xf430
099460  jmpr cc_NE,0x099472
099462  bset 0xfd96.0x6
099464  movb RL5,0xf430
099468  addb RL5,#0x1
09946a  andb RL5,#0x1f
09946e  movb 0xf430,RL5
099472  LAB_099472: movb RL4,#0xf
099474  movbz r5,0xf431
099478  movb [r5+#0xf436],RL4
09947c  movb RL4,0xf431
099480  addb RL4,#0x1
099482  andb RL4,#0x1f
099486  movb 0xf431,RL4
09948a  cmpb RL4,0xf430
09948e  jmpr cc_NE,0x0994a0
099490  bset 0xfd96.0x6
099492  movb RL5,0xf430
099496  addb RL5,#0x1
099498  andb RL5,#0x1f
09949c  movb 0xf430,RL5
0994a0  LAB_0994a0: movb RL4,#0x10
0994a4  movbz r5,0xf431
0994a8  movb [r5+#0xf436],RL4
0994ac  movb RL4,0xf431
0994b0  addb RL4,#0x1
0994b2  andb RL4,#0x1f
0994b6  movb 0xf431,RL4
0994ba  cmpb RL4,0xf430
0994be  jmpr cc_NE,0x0994d0
0994c0  bset 0xfd96.0x6
0994c2  movb RL5,0xf430
0994c6  addb RL5,#0x1
0994c8  andb RL5,#0x1f
0994cc  movb 0xf430,RL5
0994d0  LAB_0994d0: movb RL4,#0x11
0994d4  movbz r5,0xf431
0994d8  movb [r5+#0xf436],RL4
0994dc  movb RL4,0xf431
0994e0  addb RL4,#0x1
0994e2  andb RL4,#0x1f
0994e6  movb 0xf431,RL4
0994ea  cmpb RL4,0xf430
0994ee  jmpr cc_NE,0x099500
0994f0  bset 0xfd96.0x6
0994f2  movb RL5,0xf430
0994f6  addb RL5,#0x1
0994f8  andb RL5,#0x1f
0994fc  movb 0xf430,RL5
099500  LAB_099500: movb RL4,#0x12
099504  movbz r5,0xf431
099508  movb [r5+#0xf436],RL4
09950c  movb RL4,0xf431
099510  addb RL4,#0x1
099512  andb RL4,#0x1f
099516  movb 0xf431,RL4
09951a  cmpb RL4,0xf430
09951e  jmpr cc_NE,0x099530
099520  bset 0xfd96.0x6
099522  movb RL5,0xf430
099526  addb RL5,#0x1
099528  andb RL5,#0x1f
09952c  movb 0xf430,RL5
099530  LAB_099530: movb RL4,#0x13
099534  movbz r5,0xf431
099538  movb [r5+#0xf436],RL4
09953c  movb RL4,0xf431
099540  addb RL4,#0x1
099542  andb RL4,#0x1f
099546  movb 0xf431,RL4
09954a  cmpb RL4,0xf430
09954e  jmpr cc_NE,0x099560
099550  bset 0xfd96.0x6
099552  movb RL5,0xf430
099556  addb RL5,#0x1
099558  andb RL5,#0x1f
09955c  movb 0xf430,RL5
099560  LAB_099560: movb RL4,#0x14
099564  movbz r5,0xf431
099568  movb [r5+#0xf436],RL4
09956c  movb RL4,0xf431
099570  addb RL4,#0x1
099572  andb RL4,#0x1f
099576  movb 0xf431,RL4
09957a  cmpb RL4,0xf430
09957e  jmpr cc_NE,0x099590
099580  bset 0xfd96.0x6
099582  movb RL5,0xf430
099586  addb RL5,#0x1
099588  andb RL5,#0x1f
09958c  movb 0xf430,RL5
099590  LAB_099590: movb RL4,#0x15
099594  movbz r5,0xf431
099598  movb [r5+#0xf436],RL4
09959c  movb RL4,0xf431
0995a0  addb RL4,#0x1
0995a2  andb RL4,#0x1f
0995a6  movb 0xf431,RL4
0995aa  cmpb RL4,0xf430
0995ae  jmpr cc_NE,0x0995c0
0995b0  bset 0xfd96.0x6
0995b2  movb RL5,0xf430
0995b6  addb RL5,#0x1
0995b8  andb RL5,#0x1f
0995bc  movb 0xf430,RL5
0995c0  LAB_0995c0: movb RL4,#0x2d
0995c4  movbz r5,0xf433
0995c8  movb [r5+#0xf456],RL4
0995cc  movb RL4,0xf433
0995d0  addb RL4,#0x1
0995d2  andb RL4,#0x7f
0995d6  movb 0xf433,RL4
0995da  cmpb RL4,0xf432
0995de  jmpr cc_NE,0x0995f0
0995e0  bset 0xfd96.0x7
0995e2  movb RL5,0xf432
0995e6  addb RL5,#0x1
0995e8  andb RL5,#0x7f
0995ec  movb 0xf432,RL5
0995f0  LAB_0995f0: movb RL4,#0x2e
0995f4  movbz r5,0xf433
0995f8  movb [r5+#0xf456],RL4
0995fc  movb RL4,0xf433
099600  addb RL4,#0x1
099602  andb RL4,#0x7f
099606  movb 0xf433,RL4
09960a  cmpb RL4,0xf432
09960e  jmpr cc_NE,0x099620
099610  bset 0xfd96.0x7
099612  movb RL5,0xf432
099616  addb RL5,#0x1
099618  andb RL5,#0x7f
09961c  movb 0xf432,RL5
099620  LAB_099620: movb RL4,#0x2f
099624  movbz r5,0xf433
099628  movb [r5+#0xf456],RL4
09962c  movb RL4,0xf433
099630  addb RL4,#0x1
099632  andb RL4,#0x7f
099636  movb 0xf433,RL4
09963a  cmpb RL4,0xf432
09963e  jmpr cc_NE,0x099650
099640  bset 0xfd96.0x7
099642  movb RL5,0xf432
099646  addb RL5,#0x1
099648  andb RL5,#0x7f
09964c  movb 0xf432,RL5
099650  LAB_099650: movb RL4,#0x30
099654  movbz r5,0xf433
099658  movb [r5+#0xf456],RL4
09965c  movb RL4,0xf433
099660  addb RL4,#0x1
099662  andb RL4,#0x7f
099666  movb 0xf433,RL4
09966a  cmpb RL4,0xf432
09966e  jmpr cc_NE,0x099680
099670  bset 0xfd96.0x7
099672  movb RL5,0xf432
099676  addb RL5,#0x1
099678  andb RL5,#0x7f
09967c  movb 0xf432,RL5
099680  LAB_099680: movb RL4,#0x31
099684  movbz r5,0xf433
099688  movb [r5+#0xf456],RL4
09968c  movb RL4,0xf433
099690  addb RL4,#0x1
099692  andb RL4,#0x7f
099696  movb 0xf433,RL4
09969a  cmpb RL4,0xf432
09969e  jmpr cc_NE,0x0996b0
0996a0  bset 0xfd96.0x7
0996a2  movb RL5,0xf432
0996a6  addb RL5,#0x1
0996a8  andb RL5,#0x7f
0996ac  movb 0xf432,RL5
0996b0  LAB_0996b0: movb RL4,#0x2c
0996b4  movbz r5,0xf433
0996b8  movb [r5+#0xf456],RL4
0996bc  movb RL4,0xf433
0996c0  addb RL4,#0x1
0996c2  andb RL4,#0x7f
0996c6  movb 0xf433,RL4
0996ca  cmpb RL4,0xf432
0996ce  jmpr cc_NE,0x0996e0
0996d0  bset 0xfd96.0x7
0996d2  movb RL5,0xf432
0996d6  addb RL5,#0x1
0996d8  andb RL5,#0x7f
0996dc  movb 0xf432,RL5
0996e0  LAB_0996e0: movb RL4,#0x3a
0996e4  movbz r5,0xf433
0996e8  movb [r5+#0xf456],RL4
0996ec  movb RL4,0xf433
0996f0  addb RL4,#0x1
0996f2  andb RL4,#0x7f
0996f6  movb 0xf433,RL4
0996fa  cmpb RL4,0xf432
0996fe  jmpr cc_NE,0x099710
099700  bset 0xfd96.0x7
099702  movb RL5,0xf432
099706  addb RL5,#0x1
099708  andb RL5,#0x7f
09970c  movb 0xf432,RL5
099710  LAB_099710: movb RL4,0xf4f7
099714  cmpb RL4,#0x3
099716  jmpr cc_NE,0x09977a
099718  movb RL5,#0x0
09971a  bmov r5.0x0,0xfd96.0x9
09971e  cmpb RL5,#0x1
099720  jmpr cc_NE,0x09977a
099722  movb RL5,#0x25
099726  movbz r4,0xf431
09972a  movb [r4+#0xf436],RL5
09972e  movb RL4,0xf431
099732  addb RL4,#0x1
099734  andb RL4,#0x1f
099738  movb 0xf431,RL4
09973c  cmpb RL4,0xf430
099740  jmpr cc_NE,0x099752
099742  bset 0xfd96.0x6
099744  movb RL3,0xf430
099748  addb RL3,#0x1
09974a  andb RL3,#0x1f
09974e  movb 0xf430,RL3
099752  LAB_099752: jnb 0xfdd4.0xa,0x09975a
099756  jnb 0xfdd4.0x7,0x09977a
09975a  LAB_09975a: subb 0xbfee,0xff1e
09975e  movb RL4,0xbfee
099762  movbz r4,RL4
099764  mov r5,#0x4
099766  mov 0xfe0e,r4
09976a  divu r5
09976c  mov r4,0xfe0c
099770  movb 0xbfee,RL4
099774  movbz r12,RL4
099776  calls 0x0a4a26
09977a  LAB_09977a: rets
*/
