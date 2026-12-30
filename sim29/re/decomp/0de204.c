// sys_evt07_crk_rev_phase @ 0de204  (162 bytes)

/* OS event 7 (0x90756): per-rev phase event; queues Q1 tasks 0x1B & 0x1C (plus 0x07 CCP if dev mode
   & 0xF1C11==2) */

void sys_evt07_crk_rev_phase(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x1b;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x1c;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  uVar2 = DAT_00fd96;
  if ((((byte)((ushort)uVar2 >> 8) & 2) == 2) && (DAT_0f1c11 == '\x02')) {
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
0de204  movb RL4,#0x1b
0de208  movbz r5,0xf431
0de20c  movb [r5+#0xf436],RL4
0de210  movb RL4,0xf431
0de214  addb RL4,#0x1
0de216  andb RL4,#0x1f
0de21a  movb 0xf431,RL4
0de21e  cmpb RL4,0xf430
0de222  jmpr cc_NE,0x0de234
0de224  bset 0xfd96.0x6
0de226  movb RL5,0xf430
0de22a  addb RL5,#0x1
0de22c  andb RL5,#0x1f
0de230  movb 0xf430,RL5
0de234  LAB_0de234: movb RL4,#0x1c
0de238  movbz r5,0xf431
0de23c  movb [r5+#0xf436],RL4
0de240  movb RL4,0xf431
0de244  addb RL4,#0x1
0de246  andb RL4,#0x1f
0de24a  movb 0xf431,RL4
0de24e  cmpb RL4,0xf430
0de252  jmpr cc_NE,0x0de264
0de254  bset 0xfd96.0x6
0de256  movb RL5,0xf430
0de25a  addb RL5,#0x1
0de25c  andb RL5,#0x1f
0de260  movb 0xf430,RL5
0de264  LAB_0de264: movb RL4,#0x0
0de266  bmov r4.0x0,0xfd96.0x9
0de26a  cmpb RL4,#0x1
0de26c  jmpr cc_NE,0x0de2a4
0de26e  movb RL4,0x1c11
0de272  cmpb RL4,#0x2
0de274  jmpr cc_NE,0x0de2a4
0de276  movb RL5,#0x7
0de278  movbz r4,0xf431
0de27c  movb [r4+#0xf436],RL5
0de280  movb RL4,0xf431
0de284  addb RL4,#0x1
0de286  andb RL4,#0x1f
0de28a  movb 0xf431,RL4
0de28e  cmpb RL4,0xf430
0de292  jmpr cc_NE,0x0de2a4
0de294  bset 0xfd96.0x6
0de296  movb RL3,0xf430
0de29a  addb RL3,#0x1
0de29c  andb RL3,#0x1f
0de2a0  movb 0xf430,RL3
0de2a4  LAB_0de2a4: rets
*/
