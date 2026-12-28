// obd_fault_count_active @ 0b79d4  (40 bytes)

/* 0xC81C = number of entries with status bit 0x02 (named by 06) */

void obd_fault_count_active(void)

{
  byte bVar1;
  
  v_flt_active_count = '\0';
  bVar1 = 0;
  if (v_flt_count != 0) {
    do {
      if (((&DAT_00d1fe)[(uint3)bVar1 * 0x20] & 2) != 0) {
        v_flt_active_count = v_flt_active_count + '\x01';
      }
      bVar1 = bVar1 + 1;
    } while (bVar1 < v_flt_count);
  }
  return;
}


/* ---- disassembly ----
0b79d4  movb RL1,#0x0
0b79d6  movb RL2,#0x0
0b79d8  movb RL3,#0x0
0b79da  cmpb RL3,0xc81a
0b79de  jmpr cc_NC,0x0b79f6
0b79e0  LAB_0b79e0: movbz r12,RL2
0b79e2  shl r12,#0x5
0b79e4  movb RL3,[r12+#0xd1fe]
0b79e8  jnb r3.0x1,0x0b79ee
0b79ec  addb RL1,#0x1
0b79ee  LAB_0b79ee: addb RL2,#0x1
0b79f0  cmpb RL2,0xc81a
0b79f4  jmpr cc_C,0x0b79e0
0b79f6  LAB_0b79f6: movb 0xc81c,RL1
0b79fa  rets
*/
