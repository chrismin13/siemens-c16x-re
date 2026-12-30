// obd_dtc_count_filtered @ 0af596  (122 bytes)

/* Counts matching stored DTCs into 0xF3EA using 0ae684 & 0aec1e into scratch buffer 0xE124 (used by
   Mode $01 PID $01 & Mode $03/$07) */

undefined1 obd_dtc_count_filtered(undefined2 param_1,undefined1 param_2)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  byte bVar5;
  
  DAT_00e140 = 0x1c;
  DAT_00e141 = 0;
  DAT_00cafa = 0xe124;
  DAT_00cafc = 0xe124;
  uVar4 = 0;
  for (bVar5 = 0; bVar2 = v_obd_dtc_slot_cnt, bVar5 < bVar2; bVar5 = bVar5 + 1) {
    sVar1 = (ushort)bVar5 * 10 + -0x3c16;
    obd_slot_filter_match(sVar1,param_1);
    uVar3 = PSW;
    if ((uVar3 & 0x40) != 0) {
      uVar4 = obd_slot_emit_dtcs(sVar1,0,param_2,1);
    }
  }
  bVar5 = DAT_00e141;
  v_obd_dtc_cnt_last = bVar5 >> 1;
  return uVar4;
}


/* ---- disassembly ----
0af596  mov [-r0],r13
0af598  mov [-r0],r12
0af59a  mov [-r0],r9
0af59c  mov [-r0],r7
0af59e  mov [-r0],r6
0af5a0  movb RL4,#0x1c
0af5a4  movb 0xe140,RL4
0af5a8  movb 0xe141,0xff1c
0af5ac  mov r4,#0xe124
0af5b0  mov 0xcafa,r4
0af5b4  mov r5,#0xe124
0af5b8  mov 0xcafc,r5
0af5bc  movb RL7,#0x0
0af5be  movb RL6,#0x0
0af5c0  jmpr cc_UC,0x0af5f4
0af5c2  LAB_0af5c2: mov r9,#0xc3ea
0af5c6  movbz r4,RL6
0af5c8  mov r5,r4
0af5ca  shl r5,#0x2
0af5cc  add r5,r4
0af5ce  shl r5,#0x1
0af5d0  add r9,r5
0af5d2  mov r12,r9
0af5d4  mov r13,[r0+#0x6]
0af5d8  calls 0x0ae684
0af5dc  jnb 0xff10.0x6,0x0af5f2
0af5e0  mov r12,r9
0af5e2  mov r13,#0x0
0af5e4  movb RL4,[r0+#0x8]
0af5e8  movbz r14,RL4
0af5ea  mov r15,#0x1
0af5ec  calls 0x0aec1e
0af5f0  movb RL7,RL4
0af5f2  LAB_0af5f2: addb RL6,#0x1
0af5f4  LAB_0af5f4: cmpb RL6,0xc3d0
0af5f8  jmpr cc_C,0x0af5c2
0af5fa  movbz r4,0xe141
0af5fe  shr r4,#0x1
0af600  movb 0xf3ea,RL4
0af604  movb RL4,RL7
0af606  mov r6,[r0+]
0af608  mov r7,[r0+]
0af60a  mov r9,[r0+]
0af60c  add r0,#0x4
0af60e  rets
*/
