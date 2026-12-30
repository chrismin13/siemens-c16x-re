// sys_sched_slot_100ms @ 09977c  (308 bytes)

/* 100 ms scheduler slot (called by 09a6d2): queues Q2 (0x26,0x27,0x32,0x3B) & Q3 (0x51); if cal-RAM
   dev mode queues Q2 0x24 (100 ms CCP DAQ) */

void sys_sched_slot_100ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x26;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x27;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x32;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x3b;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x51;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  uVar2 = DAT_00fd96;
  if ((((byte)((ushort)uVar2 >> 8) & 2) == 2) && (DAT_00f4f7 == '\x03')) {
    *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x24;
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
09977c  movb RL4,#0x26
099780  movbz r5,0xf433
099784  movb [r5+#0xf456],RL4
099788  movb RL4,0xf433
09978c  addb RL4,#0x1
09978e  andb RL4,#0x7f
099792  movb 0xf433,RL4
099796  cmpb RL4,0xf432
09979a  jmpr cc_NE,0x0997ac
09979c  bset 0xfd96.0x7
09979e  movb RL5,0xf432
0997a2  addb RL5,#0x1
0997a4  andb RL5,#0x7f
0997a8  movb 0xf432,RL5
0997ac  LAB_0997ac: movb RL4,#0x27
0997b0  movbz r5,0xf433
0997b4  movb [r5+#0xf456],RL4
0997b8  movb RL4,0xf433
0997bc  addb RL4,#0x1
0997be  andb RL4,#0x7f
0997c2  movb 0xf433,RL4
0997c6  cmpb RL4,0xf432
0997ca  jmpr cc_NE,0x0997dc
0997cc  bset 0xfd96.0x7
0997ce  movb RL5,0xf432
0997d2  addb RL5,#0x1
0997d4  andb RL5,#0x7f
0997d8  movb 0xf432,RL5
0997dc  LAB_0997dc: movb RL4,#0x32
0997e0  movbz r5,0xf433
0997e4  movb [r5+#0xf456],RL4
0997e8  movb RL4,0xf433
0997ec  addb RL4,#0x1
0997ee  andb RL4,#0x7f
0997f2  movb 0xf433,RL4
0997f6  cmpb RL4,0xf432
0997fa  jmpr cc_NE,0x09980c
0997fc  bset 0xfd96.0x7
0997fe  movb RL5,0xf432
099802  addb RL5,#0x1
099804  andb RL5,#0x7f
099808  movb 0xf432,RL5
09980c  LAB_09980c: movb RL4,#0x3b
099810  movbz r5,0xf433
099814  movb [r5+#0xf456],RL4
099818  movb RL4,0xf433
09981c  addb RL4,#0x1
09981e  andb RL4,#0x7f
099822  movb 0xf433,RL4
099826  cmpb RL4,0xf432
09982a  jmpr cc_NE,0x09983c
09982c  bset 0xfd96.0x7
09982e  movb RL5,0xf432
099832  addb RL5,#0x1
099834  andb RL5,#0x7f
099838  movb 0xf432,RL5
09983c  LAB_09983c: movb RL4,#0x51
099840  movbz r5,0xf435
099844  movb [r5+#0xf4d6],RL4
099848  movb RL4,0xf435
09984c  addb RL4,#0x1
09984e  andb RL4,#0x1f
099852  movb 0xf435,RL4
099856  cmpb RL4,0xf434
09985a  jmpr cc_NE,0x09986c
09985c  bset 0xfd96.0x8
09985e  movb RL5,0xf434
099862  addb RL5,#0x1
099864  andb RL5,#0x1f
099868  movb 0xf434,RL5
09986c  LAB_09986c: movb RL4,#0x0
09986e  bmov r4.0x0,0xfd96.0x9
099872  cmpb RL4,#0x1
099874  jmpr cc_NE,0x0998ae
099876  movb RL4,0xf4f7
09987a  cmpb RL4,#0x3
09987c  jmpr cc_NE,0x0998ae
09987e  movb RL5,#0x24
099882  movbz r4,0xf433
099886  movb [r4+#0xf456],RL5
09988a  movb RL4,0xf433
09988e  addb RL4,#0x1
099890  andb RL4,#0x7f
099894  movb 0xf433,RL4
099898  cmpb RL4,0xf432
09989c  jmpr cc_NE,0x0998ae
09989e  bset 0xfd96.0x7
0998a0  movb RL3,0xf432
0998a4  addb RL3,#0x1
0998a6  andb RL3,#0x7f
0998aa  movb 0xf432,RL3
0998ae  LAB_0998ae: rets
*/
