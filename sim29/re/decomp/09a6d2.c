// sys_sched_tick @ 09a6d2  (458 bytes)

/* 5 ms scheduler dispatcher (called from sys_scheduler 09a92c): runs 5/10/100/1s slot queue
   builders (099376/0993ac/09977c/0998b0), decrements all 4 soft-timer groups, and computes 100 ms
   CPU load v_cpu_load 0xF83A & peak 0xC37E from v_idle_cnt vs 0x6304 */

void sys_sched_tick(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  byte bVar5;
  
  sys_sched_slot_5ms();
  for (bVar5 = 0; bVar5 < DAT_090786; bVar5 = bVar5 + 1) {
    sVar1 = *(short *)((uint3)((ushort)bVar5 * 2 - 0x836 & 0x3fff) + 0xf0000);
    if (sVar1 != 0) {
      sVar1 = sVar1 + -1;
      if (sVar1 == 0) {
        (&v_swtmr_5ms)[bVar5] = 0;
        sys_call_far_r4r5();
      }
      else {
        (&v_swtmr_5ms)[bVar5] = sVar1;
      }
    }
  }
  v_sched_div10 = v_sched_div10 + -1;
  if (v_sched_div10 == '\0') {
    v_sched_div10 = '\x02';
    sys_sched_slot_10ms();
    for (bVar5 = 0; bVar5 < DAT_0907f0; bVar5 = bVar5 + 1) {
      sVar1 = *(short *)((uint3)((ushort)bVar5 * 2 - 0x82e & 0x3fff) + 0xf0000);
      if (sVar1 != 0) {
        sVar1 = sVar1 + -1;
        if (sVar1 == 0) {
          (&v_swtmr_10ms)[bVar5] = 0;
          sys_call_far_r4r5();
        }
        else {
          (&v_swtmr_10ms)[bVar5] = sVar1;
        }
      }
    }
  }
  v_sched_div100 = v_sched_div100 + -1;
  if (v_sched_div100 == '\0') {
    v_sched_div100 = '\x14';
    uVar2 = DAT_00fd96;
    if ((uVar2 & 0x20) == 0) {
      uVar2 = v_crc_flags;
      if ((((uVar2 & 0x2000) != 0) && (uVar2 = v_crc_flags, (uVar2 & 0x100) != 0)) &&
         (uVar2 = v_crc_flags, (uVar2 & 8) != 0)) {
        uVar2 = DAT_00fd96;
        DAT_00fd96 = uVar2 | 0x20;
      }
    }
    else {
      uVar2 = v_idle_cnt;
      sVar1 = (short)(((uint)uVar2 << 0x10) / 0x6304);
      uVar2 = -sVar1;
      v_cpu_load = uVar2;
      uVar3 = v_cpu_load_peak;
      sVar4 = v_cpu_load_peak;
      if (-sVar4 != sVar1 && uVar3 <= uVar2) {
        v_cpu_load_peak = uVar2;
      }
    }
    v_idle_cnt = 0;
    sys_sched_slot_100ms();
    for (bVar5 = 0; bVar5 < DAT_09083e; bVar5 = bVar5 + 1) {
      sVar1 = *(short *)((uint3)((ushort)bVar5 * 2 - 0x7fa & 0x3fff) + 0xf0000);
      if (sVar1 != 0) {
        sVar1 = sVar1 + -1;
        if (sVar1 == 0) {
          (&v_swtmr_100ms)[bVar5] = 0;
          sys_call_far_r4r5();
        }
        else {
          (&v_swtmr_100ms)[bVar5] = sVar1;
        }
      }
    }
  }
  v_sched_div1s = v_sched_div1s + -1;
  if (v_sched_div1s == '\0') {
    v_sched_div1s = -0x38;
    sys_sched_slot_1s();
    for (bVar5 = 0; bVar5 < DAT_09085c; bVar5 = bVar5 + 1) {
      sVar1 = *(short *)((uint3)((ushort)bVar5 * 2 - 0x7d4 & 0x3fff) + 0xf0000);
      if (sVar1 != 0) {
        sVar1 = sVar1 + -1;
        if (sVar1 == 0) {
          (&v_swtmr_1s)[bVar5] = 0;
          sys_call_far_r4r5();
        }
        else {
          (&v_swtmr_1s)[bVar5] = sVar1;
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
09a6d2  mov [-r0],r9
09a6d4  mov [-r0],r6
09a6d6  calls 0x099376
09a6da  movb RL6,#0x0
09a6dc  jmpr cc_UC,0x09a71a
09a6de  LAB_09a6de: mov r4,#0xf7ca
09a6e2  movbz r5,RL6
09a6e4  shl r5,#0x1
09a6e6  add r4,r5
09a6e8  mov r9,[r4]
09a6ea  cmp r9,#0x0
09a6ec  jmpr cc_EQ,0x09a718
09a6ee  sub r9,#0x1
09a6f0  cmp r9,#0x0
09a6f2  jmpr cc_NE,0x09a710
09a6f4  movbz r4,RL6
09a6f6  shl r4,#0x1
09a6f8  mov [r4+#0xf7ca],r9
09a6fc  movbz r4,RL6
09a6fe  shl r4,#0x2
09a700  mov r10,r4
09a702  mov r4,[r10+#0x4776]
09a706  mov r5,[r10+#0x4778]
09a70a  calls 0x0df536
09a70e  jmpr cc_UC,0x09a718
09a710  LAB_09a710: movbz r4,RL6
09a712  shl r4,#0x1
09a714  mov [r4+#0xf7ca],r9
09a718  LAB_09a718: addb RL6,#0x1
09a71a  LAB_09a71a: cmpb RL6,0x4786
09a71e  jmpr cc_C,0x09a6de
09a720  addb 0xf42d,0xff1e
09a724  movb RL4,0xf42d
09a728  cmpb RL4,#0x0
09a72a  jmpr cc_NE,0x09a77c
09a72c  movb RL5,#0x2
09a72e  movb 0xf42d,RL5
09a732  calls 0x0993ac
09a736  movb RL6,#0x0
09a738  jmpr cc_UC,0x09a776
09a73a  LAB_09a73a: mov r4,#0xf7d2
09a73e  movbz r5,RL6
09a740  shl r5,#0x1
09a742  add r4,r5
09a744  mov r9,[r4]
09a746  cmp r9,#0x0
09a748  jmpr cc_EQ,0x09a774
09a74a  sub r9,#0x1
09a74c  cmp r9,#0x0
09a74e  jmpr cc_NE,0x09a76c
09a750  movbz r4,RL6
09a752  shl r4,#0x1
09a754  mov [r4+#0xf7d2],r9
09a758  movbz r4,RL6
09a75a  shl r4,#0x2
09a75c  mov r10,r4
09a75e  mov r4,[r10+#0x4788]
09a762  mov r5,[r10+#0x478a]
09a766  calls 0x0df536
09a76a  jmpr cc_UC,0x09a774
09a76c  LAB_09a76c: movbz r4,RL6
09a76e  shl r4,#0x1
09a770  mov [r4+#0xf7d2],r9
09a774  LAB_09a774: addb RL6,#0x1
09a776  LAB_09a776: cmpb RL6,0x47f0
09a77a  jmpr cc_C,0x09a73a
09a77c  LAB_09a77c: addb 0xf42e,0xff1e
09a780  movb RL4,0xf42e
09a784  cmpb RL4,#0x0
09a786  jmpr cc_NE,0x09a838
09a788  movb RL5,#0x14
09a78c  movb 0xf42e,RL5
09a790  jnb 0xfd96.0x5,0x09a7c4
09a794  mov r4,#0x6304
09a798  mov r10,0xf83c
09a79c  mov r11,#0x0
09a79e  mov r11,r10
09a7a0  mov r10,0xff1c
09a7a4  mov 0xfe0c,r11
09a7a8  mov 0xfe0e,r10
09a7ac  divlu r4
09a7ae  mov r4,0xfe0e
09a7b2  neg r4
09a7b4  mov 0xf83a,r4
09a7b8  cmp r4,0xc37e
09a7bc  jmpr cc_ULE,0x09a7ea
09a7be  mov 0xc37e,r4
09a7c2  jmpr cc_UC,0x09a7ea
09a7c4  LAB_09a7c4: mov r4,0xc088
09a7c8  and r4,#0x2000
09a7cc  cmp r4,#0x0
09a7ce  jmpr cc_EQ,0x09a7ea
09a7d0  mov r4,0xc088
09a7d4  and r4,#0x100
09a7d8  cmp r4,#0x0
09a7da  jmpr cc_EQ,0x09a7ea
09a7dc  mov r4,0xc088
09a7e0  and r4,#0x8
09a7e4  cmp r4,#0x0
09a7e6  jmpr cc_EQ,0x09a7ea
09a7e8  bset 0xfd96.0x5
09a7ea  LAB_09a7ea: mov 0xf83c,0xff1c
09a7ee  calls 0x09977c
09a7f2  movb RL6,#0x0
09a7f4  jmpr cc_UC,0x09a832
09a7f6  LAB_09a7f6: mov r4,#0xf806
09a7fa  movbz r5,RL6
09a7fc  shl r5,#0x1
09a7fe  add r4,r5
09a800  mov r9,[r4]
09a802  cmp r9,#0x0
09a804  jmpr cc_EQ,0x09a830
09a806  sub r9,#0x1
09a808  cmp r9,#0x0
09a80a  jmpr cc_NE,0x09a828
09a80c  movbz r4,RL6
09a80e  shl r4,#0x1
09a810  mov [r4+#0xf806],r9
09a814  movbz r4,RL6
09a816  shl r4,#0x2
09a818  mov r10,r4
09a81a  mov r4,[r10+#0x47f2]
09a81e  mov r5,[r10+#0x47f4]
09a822  calls 0x0df536
09a826  jmpr cc_UC,0x09a830
09a828  LAB_09a828: movbz r4,RL6
09a82a  shl r4,#0x1
09a82c  mov [r4+#0xf806],r9
09a830  LAB_09a830: addb RL6,#0x1
09a832  LAB_09a832: cmpb RL6,0x483e
09a836  jmpr cc_C,0x09a7f6
09a838  LAB_09a838: addb 0xf42f,0xff1e
09a83c  movb RL4,0xf42f
09a840  cmpb RL4,#0x0
09a842  jmpr cc_NE,0x09a896
09a844  movb RL5,#0xc8
09a848  movb 0xf42f,RL5
09a84c  calls 0x0998b0
09a850  movb RL6,#0x0
09a852  jmpr cc_UC,0x09a890
09a854  LAB_09a854: mov r4,#0xf82c
09a858  movbz r5,RL6
09a85a  shl r5,#0x1
09a85c  add r4,r5
09a85e  mov r9,[r4]
09a860  cmp r9,#0x0
09a862  jmpr cc_EQ,0x09a88e
09a864  sub r9,#0x1
09a866  cmp r9,#0x0
09a868  jmpr cc_NE,0x09a886
09a86a  movbz r4,RL6
09a86c  shl r4,#0x1
09a86e  mov [r4+#0xf82c],r9
09a872  movbz r4,RL6
09a874  shl r4,#0x2
09a876  mov r10,r4
09a878  mov r4,[r10+#0x4840]
09a87c  mov r5,[r10+#0x4842]
09a880  calls 0x0df536
09a884  jmpr cc_UC,0x09a88e
09a886  LAB_09a886: movbz r4,RL6
09a888  shl r4,#0x1
09a88a  mov [r4+#0xf82c],r9
09a88e  LAB_09a88e: addb RL6,#0x1
09a890  LAB_09a890: cmpb RL6,0x485c
09a894  jmpr cc_C,0x09a854
09a896  LAB_09a896: mov r6,[r0+]
09a898  mov r9,[r0+]
09a89a  rets
*/
