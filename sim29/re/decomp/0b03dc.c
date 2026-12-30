// obd_dtc_clear_id_or_all @ 0b03dc  (262 bytes)

/* Clears all 10 DTC slots + all 127 fault statuses + freeze frames + simcond + counters when
   arg==0xFFFF, or clears single fault ID & its slot */

void obd_dtc_clear_id_or_all(short param_1)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  
  if (param_1 == -1) {
    for (uVar4 = 0; bVar1 = v_obd_dtc_slot_cnt, uVar4 < bVar1; uVar4 = uVar4 + 1) {
      obd_slot_archive_hist(uVar4 & 0xff);
    }
    for (uVar4 = 0; bVar1 = v_obd_dtc_slot_cnt, uVar4 < bVar1; uVar4 = uVar4 + 1) {
      obd_slot_clr_sym_masks(uVar4 & 0xff);
    }
    for (uVar4 = 0xc3ea; uVar4 < 0xc44e; uVar4 = uVar4 + 1) {
      *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
    }
    v_obd_dtc_slot_cnt = 0;
    uVar4 = 0;
    do {
      uVar5 = 0;
      uVar3 = *(ushort *)((uint3)(uVar4 * 10) + 0x9231c);
      do {
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = 0;
        uVar5 = uVar5 + 1;
        uVar3 = uVar3 + 1;
      } while (uVar5 < 4);
      sys_call_far_r4r5();
      uVar4 = uVar4 + 1;
    } while (uVar4 < 0x7f);
    obd_dtc_trip_arm_all();
    obd_ff_buf_clear(0xff);
    obd_counters_reset_all();
    obd_simcond_clear(0xffff);
    obd_clr_extra_hooks();
  }
  else {
    uVar4 = *(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231c);
    *(undefined1 *)((uint3)(uVar4 + 3 & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(uVar4 + 2 & 0x3fff) + 0xf0000) = 0;
    *(ushort *)((uint3)(uVar4 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar4 & 0x3fff) + 0xf0000) & 0xfeff;
    *(ushort *)((uint3)(uVar4 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar4 & 0x3fff) + 0xf0000) & 0xffdf;
    *(ushort *)((uint3)(uVar4 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar4 & 0x3fff) + 0xf0000) & 0xfdff;
    sys_call_far_r4r5();
    bVar2 = obd_slot_find_by_id(param_1);
    bVar1 = v_obd_dtc_slot_cnt;
    if (bVar2 < bVar1) {
      obd_slot_delete_compact(bVar2,bVar2);
    }
  }
  return;
}


/* ---- disassembly ----
0b03dc  mov [-r0],r12
0b03de  mov [-r0],r9
0b03e0  mov [-r0],r8
0b03e2  mov [-r0],r7
0b03e4  mov [-r0],r6
0b03e6  sub r0,#0x2
0b03e8  cmp r12,#0xffff
0b03ec  jmpr cc_NE,0x0b0480
0b03ee  mov r9,#0x0
0b03f0  jmpr cc_UC,0x0b03fc
0b03f2  LAB_0b03f2: mov r4,r9
0b03f4  movbz r12,RL4
0b03f6  calls 0x0afeb2
0b03fa  add r9,#0x1
0b03fc  LAB_0b03fc: movbz r4,0xc3d0
0b0400  cmp r9,r4
0b0402  jmpr cc_C,0x0b03f2
0b0404  mov r9,#0x0
0b0406  jmpr cc_UC,0x0b0412
0b0408  LAB_0b0408: mov r4,r9
0b040a  movbz r12,RL4
0b040c  calls 0x0afe3a
0b0410  add r9,#0x1
0b0412  LAB_0b0412: movbz r4,0xc3d0
0b0416  cmp r9,r4
0b0418  jmpr cc_C,0x0b0408
0b041a  mov r8,#0xc3ea
0b041e  jmpr cc_UC,0x0b0426
0b0420  LAB_0b0420: movb RL4,#0x0
0b0422  movb [r8],RL4
0b0424  add r8,#0x1
0b0426  LAB_0b0426: cmp r8,#0xc44e
0b042a  jmpr cc_C,0x0b0420
0b042c  movb 0xc3d0,0xff1c
0b0430  mov r6,#0x0
0b0432  LAB_0b0432: mov r1,r6
0b0434  shl r1,#0x2
0b0436  add r1,r6
0b0438  shl r1,#0x1
0b043a  mov r8,[r1+#0x631c]
0b043e  mov r9,#0x0
0b0440  LAB_0b0440: movb RL4,#0x0
0b0442  mov r5,r8
0b0444  add r8,#0x1
0b0446  movb [r5],RL4
0b0448  add r9,#0x1
0b044a  cmp r9,#0x4
0b044c  jmpr cc_C,0x0b0440
0b044e  mov r4,[r1+#0x6316]
0b0452  mov r5,[r1+#0x6318]
0b0456  calls 0x0df536
0b045a  add r6,#0x1
0b045c  cmp r6,#0x7f
0b0460  jmpr cc_C,0x0b0432
0b0462  calls 0x0b1794
0b0466  mov r12,#0xff
0b046a  calls 0x0b087c
0b046e  calls 0x0b2048
0b0472  mov r12,#0xffff
0b0476  calls 0x0b1c90
0b047a  calls 0x0b1228
0b047e  jmpr cc_UC,0x0b04d4
0b0480  LAB_0b0480: mov r4,[r0+#0xa]
0b0484  mov r1,r4
0b0486  shl r1,#0x2
0b0488  add r1,r4
0b048a  shl r1,#0x1
0b048c  mov r7,[r1+#0x631c]
0b0490  movb RL4,#0x0
0b0492  movb [r7+#0x3],RL4
0b0496  movb [r7+#0x2],RL4
0b049a  mov r4,[r7]
0b049c  and r4,#0xfeff
0b04a0  mov [r7],r4
0b04a2  mov r4,[r7]
0b04a4  and r4,#0xffdf
0b04a8  mov [r7],r4
0b04aa  mov r4,[r7]
0b04ac  and r4,#0xfdff
0b04b0  mov [r7],r4
0b04b2  mov r4,[r1+#0x6316]
0b04b6  mov r5,[r1+#0x6318]
0b04ba  calls 0x0df536
0b04be  mov r12,[r0+#0xa]
0b04c2  calls 0x0b04e2
0b04c6  movb [r0],RL4
0b04c8  cmpb RL4,0xc3d0
0b04cc  jmpr cc_NC,0x0b04d4
0b04ce  movbz r12,RL4
0b04d0  calls 0x0b05a4
0b04d4  LAB_0b04d4: add r0,#0x2
0b04d6  mov r6,[r0+]
0b04d8  mov r7,[r0+]
0b04da  mov r8,[r0+]
0b04dc  mov r9,[r0+]
0b04de  add r0,#0x2
0b04e0  rets
*/
