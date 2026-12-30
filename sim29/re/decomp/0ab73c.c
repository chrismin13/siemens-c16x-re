// io_odrv_diag_task @ 0ab73c  (120 bytes)

/* Task 0x46 (Q2 event 1 / Q3 10 ms timer 3): iterates 11-entry output-driver diag callback table
   0x91EDA (6 B/entry, counters 0xE0F9..E103) via sys_call_far_r4r5 */

void io_odrv_diag_task(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  char cVar4;
  
  uVar1 = v_mon_flags_fd2c;
  if ((uVar1 & 0x4000) != 0) {
    v_io_odrv_diag_idx = 0;
    uVar1 = v_mon_flags_fd2c;
    v_mon_flags_fd2c = uVar1 & 0xbfff;
  }
  do {
    bVar3 = v_io_odrv_diag_idx;
    if (10 < bVar3) break;
    bVar3 = v_io_odrv_diag_idx;
    sVar2 = (ushort)bVar3 * 6;
    bVar3 = v_io_odrv_diag_idx;
    uVar1 = bVar3 + 0xe0f9;
    *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + '\x01';
    if (*(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) ==
        *(char *)((uint3)(sVar2 + 0x5edbU & 0x3fff) + 0xf0000)) {
      sys_call_far_r4r5();
      *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
    }
    cVar4 = v_io_odrv_diag_idx;
    v_io_odrv_diag_idx = cVar4 + '\x01';
  } while (*(char *)((uint3)(sVar2 + 0x5edaU & 0x3fff) + 0xf0000) ==
           *(char *)((uint3)(sVar2 + 0x5ee0U & 0x3fff) + 0xf0000));
  bVar3 = v_io_odrv_diag_idx;
  if (10 < bVar3) {
    DAT_00f7d8 = 0;
  }
  return;
}


/* ---- disassembly ----
0ab73c  mov [-r0],r9
0ab73e  mov [-r0],r8
0ab740  jnb 0xfd2c.0xe,0x0ab796
0ab744  movb 0xe0f8,0xff1c
0ab748  bclr 0xfd2c.0xe
0ab74a  jmpr cc_UC,0x0ab796
0ab74c  LAB_0ab74c: mov r9,#0x5eda
0ab750  movbz r4,0xe0f8
0ab754  mov r5,r4
0ab756  shl r5,#0x2
0ab758  sub r5,r4
0ab75a  shl r5,#0x1
0ab75c  add r9,r5
0ab75e  mov r8,#0xe0f9
0ab762  movbz r4,0xe0f8
0ab766  add r8,r4
0ab768  movb RL4,[r8]
0ab76a  addb RL4,#0x1
0ab76c  movb [r8],RL4
0ab76e  movb RL4,[r9+#0x1]
0ab772  movb RL5,[r8]
0ab774  cmpb RL5,RL4
0ab776  jmpr cc_NE,0x0ab788
0ab778  mov r4,[r9+#0x2]
0ab77c  mov r5,[r9+#0x4]
0ab780  calls 0x0df536
0ab784  movb RL4,#0x0
0ab786  movb [r8],RL4
0ab788  LAB_0ab788: subb 0xe0f8,0xff1e
0ab78c  movb RL4,[r9+#0x6]
0ab790  movb RL5,[r9]
0ab792  cmpb RL5,RL4
0ab794  jmpr cc_NE,0x0ab7a0
0ab796  LAB_0ab796: movb RL4,0xe0f8
0ab79a  cmpb RL4,#0xb
0ab79e  jmpr cc_C,0x0ab74c
0ab7a0  LAB_0ab7a0: movb RL4,0xe0f8
0ab7a4  cmpb RL4,#0xb
0ab7a8  jmpr cc_C,0x0ab7ae
0ab7aa  mov 0xf7d8,0xff1c
0ab7ae  LAB_0ab7ae: mov r8,[r0+]
0ab7b0  mov r9,[r0+]
0ab7b2  rets
*/
