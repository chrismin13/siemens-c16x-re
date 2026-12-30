// sys_evt14_crk_segment @ 0ddf38  (250 bytes)

/* OS event 14 (0x9073A): 180 CA crank segment event; queues Q1 tasks 0x08, 0x09, 0x0A, 0x0B (plus
   0x07 CCP if dev mode & 0xF1C11==0) */

void sys_evt14_crk_segment(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 8;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 9;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 10;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0xb;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  uVar2 = DAT_00fd96;
  if ((((byte)((ushort)uVar2 >> 8) & 2) == 2) && (DAT_0f1c11 == '\0')) {
    *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 7;
    DAT_00f431 = DAT_00f431 + 1 & 0x1f;
    if (DAT_00f431 == v_sched_q1_head) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x40;
      v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
    }
  }
  return;
}


/* ---- disassembly ----
0ddf38  movb RL4,#0x8
0ddf3a  movbz r5,0xf431
0ddf3e  movb [r5+#0xf436],RL4
0ddf42  movb RL4,0xf431
0ddf46  addb RL4,#0x1
0ddf48  andb RL4,#0x1f
0ddf4c  movb 0xf431,RL4
0ddf50  cmpb RL4,0xf430
0ddf54  jmpr cc_NE,0x0ddf66
0ddf56  bset 0xfd96.0x6
0ddf58  movb RL5,0xf430
0ddf5c  addb RL5,#0x1
0ddf5e  andb RL5,#0x1f
0ddf62  movb 0xf430,RL5
0ddf66  LAB_0ddf66: movb RL4,#0x9
0ddf68  movbz r5,0xf431
0ddf6c  movb [r5+#0xf436],RL4
0ddf70  movb RL4,0xf431
0ddf74  addb RL4,#0x1
0ddf76  andb RL4,#0x1f
0ddf7a  movb 0xf431,RL4
0ddf7e  cmpb RL4,0xf430
0ddf82  jmpr cc_NE,0x0ddf94
0ddf84  bset 0xfd96.0x6
0ddf86  movb RL5,0xf430
0ddf8a  addb RL5,#0x1
0ddf8c  andb RL5,#0x1f
0ddf90  movb 0xf430,RL5
0ddf94  LAB_0ddf94: movb RL4,#0xa
0ddf96  movbz r5,0xf431
0ddf9a  movb [r5+#0xf436],RL4
0ddf9e  movb RL4,0xf431
0ddfa2  addb RL4,#0x1
0ddfa4  andb RL4,#0x1f
0ddfa8  movb 0xf431,RL4
0ddfac  cmpb RL4,0xf430
0ddfb0  jmpr cc_NE,0x0ddfc2
0ddfb2  bset 0xfd96.0x6
0ddfb4  movb RL5,0xf430
0ddfb8  addb RL5,#0x1
0ddfba  andb RL5,#0x1f
0ddfbe  movb 0xf430,RL5
0ddfc2  LAB_0ddfc2: movb RL4,#0xb
0ddfc4  movbz r5,0xf431
0ddfc8  movb [r5+#0xf436],RL4
0ddfcc  movb RL4,0xf431
0ddfd0  addb RL4,#0x1
0ddfd2  andb RL4,#0x1f
0ddfd6  movb 0xf431,RL4
0ddfda  cmpb RL4,0xf430
0ddfde  jmpr cc_NE,0x0ddff0
0ddfe0  bset 0xfd96.0x6
0ddfe2  movb RL5,0xf430
0ddfe6  addb RL5,#0x1
0ddfe8  andb RL5,#0x1f
0ddfec  movb 0xf430,RL5
0ddff0  LAB_0ddff0: movb RL4,#0x0
0ddff2  bmov r4.0x0,0xfd96.0x9
0ddff6  cmpb RL4,#0x1
0ddff8  jmpr cc_NE,0x0de030
0ddffa  movb RL4,0x1c11
0ddffe  cmpb RL4,#0x0
0de000  jmpr cc_NE,0x0de030
0de002  movb RL5,#0x7
0de004  movbz r4,0xf431
0de008  movb [r4+#0xf436],RL5
0de00c  movb RL4,0xf431
0de010  addb RL4,#0x1
0de012  andb RL4,#0x1f
0de016  movb 0xf431,RL4
0de01a  cmpb RL4,0xf430
0de01e  jmpr cc_NE,0x0de030
0de020  bset 0xfd96.0x6
0de022  movb RL3,0xf430
0de026  addb RL3,#0x1
0de028  andb RL3,#0x1f
0de02c  movb 0xf430,RL3
0de030  LAB_0de030: rets
*/
