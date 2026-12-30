// sys_scheduler @ 09a92c  (244 bytes)

/* Main cooperative non-preemptive OS loop (entered from sys_main 0e9882, never returns): 5 ms tick
   0xFD96.4 -> pending events 0xFD00 (PRIOR + 0x90736) -> Q1 (32 B) -> Q2 (128 B) -> Q3 (32 B) ->
   idle bg CRC 0999a4 + v_idle_cnt++ (S75 096668) */

void sys_scheduler(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  
  do {
    uVar2 = DAT_00fd96;
    if ((uVar2 & 0x10) != 0) {
      uVar2 = DAT_00fd96;
      DAT_00fd96 = uVar2 & 0xffef;
      sys_afterrun_timeout_tick();
      sys_sched_tick();
    }
    while (sVar1 = v_os_event_pend, sVar1 != 0) {
      sVar3 = 0;
      if (sVar1 != 0) {
        sVar3 = LZCOUNT(sVar1);
      }
      uVar2 = v_os_event_pend;
      v_os_event_pend = uVar2 & *(ushort *)((uint3)(ushort)(sVar3 << 1) + 0x909f4);
      sys_call_far_r4r5();
    }
    if (v_sched_q1_head == DAT_00f431) {
      if (v_sched_q2_head == DAT_00f433) {
        if (v_sched_q3_head == DAT_00f435) {
          sys_bg_crc_task();
          sVar1 = v_idle_cnt;
          v_idle_cnt = sVar1 + 1;
        }
        else {
          v_sched_cur_task = *(undefined1 *)((uint3)(v_sched_q3_head - 0xb2a & 0x3fff) + 0xf0000);
          v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
          sys_call_far_r4r5();
        }
      }
      else {
        v_sched_cur_task = *(undefined1 *)((uint3)(v_sched_q2_head - 0xbaa & 0x3fff) + 0xf0000);
        v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
        sys_call_far_r4r5();
      }
    }
    else {
      v_sched_cur_task = *(undefined1 *)((uint3)(v_sched_q1_head - 0xbca & 0x3fff) + 0xf0000);
      v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
      sys_call_far_r4r5();
    }
  } while( true );
}


/* ---- disassembly ----
09a92c  mov [-r0],r9
09a92e  mov [-r0],r6
09a930  LAB_09a930: jnb 0xfd96.0x4,0x09a964
09a934  bclr 0xfd96.0x4
09a936  calls 0x09a65e
09a93a  calls 0x09a6d2
09a93e  jmpr cc_UC,0x09a964
09a940  LAB_09a940: prior r4,r9
09a942  mov r9,r4
09a944  mov r1,r9
09a946  movbz r4,RL1
09a948  shl r4,#0x1
09a94a  mov r5,[r4+#0x49f4]
09a94e  and 0xfd00,r5
09a952  movbz r4,RL1
09a954  shl r4,#0x2
09a956  mov r10,r4
09a958  mov r4,[r10+#0x4736]
09a95c  mov r5,[r10+#0x4738]
09a960  calls 0x0df536
09a964  LAB_09a964: mov r4,0xfd00
09a968  mov r9,r4
09a96a  cmp r4,#0x0
09a96c  jmpr cc_NE,0x09a940
09a96e  movb RL6,0xf430
09a972  cmpb RL6,0xf431
09a976  jmpr cc_EQ,0x09a9a6
09a978  movb RL4,#0x1
09a97a  addb RL4,RL6
09a97c  andb RL4,#0x1f
09a980  movb 0xf430,RL4
09a984  mov r1,#0xf436
09a988  movbz r4,RL6
09a98a  add r1,r4
09a98c  movb 0xe7d5,[r1]
09a990  movb RL4,[r1]
09a992  movbz r4,RL4
09a994  shl r4,#0x2
09a996  mov r10,r4
09a998  mov r4,[r10+#0x485e]
09a99c  mov r5,[r10+#0x4860]
09a9a0  calls 0x0df536
09a9a4  jmpr cc_UC,0x09a930
09a9a6  LAB_09a9a6: movb RL6,0xf432
09a9aa  cmpb RL6,0xf433
09a9ae  jmpr cc_EQ,0x09a9de
09a9b0  movb RL4,#0x1
09a9b2  addb RL4,RL6
09a9b4  andb RL4,#0x7f
09a9b8  movb 0xf432,RL4
09a9bc  mov r1,#0xf456
09a9c0  movbz r4,RL6
09a9c2  add r1,r4
09a9c4  movb 0xe7d5,[r1]
09a9c8  movb RL4,[r1]
09a9ca  movbz r4,RL4
09a9cc  shl r4,#0x2
09a9ce  mov r10,r4
09a9d0  mov r4,[r10+#0x485e]
09a9d4  mov r5,[r10+#0x4860]
09a9d8  calls 0x0df536
09a9dc  jmpr cc_UC,0x09a930
09a9de  LAB_09a9de: movb RL6,0xf434
09a9e2  cmpb RL6,0xf435
09a9e6  jmpr cc_EQ,0x09aa16
09a9e8  movb RL4,#0x1
09a9ea  addb RL4,RL6
09a9ec  andb RL4,#0x1f
09a9f0  movb 0xf434,RL4
09a9f4  mov r1,#0xf4d6
09a9f8  movbz r4,RL6
09a9fa  add r1,r4
09a9fc  movb 0xe7d5,[r1]
09aa00  movb RL4,[r1]
09aa02  movbz r4,RL4
09aa04  shl r4,#0x2
09aa06  mov r10,r4
09aa08  mov r4,[r10+#0x485e]
09aa0c  mov r5,[r10+#0x4860]
09aa10  calls 0x0df536
09aa14  jmpr cc_UC,0x09a930
09aa16  LAB_09aa16: calls 0x0999a4
09aa1a  sub 0xf83c,0xff1e
09aa1e  jmpr cc_UC,0x09a930
*/
