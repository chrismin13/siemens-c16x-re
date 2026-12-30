// obd_slot_delete_compact @ 0b05a4  (144 bytes)

/* Archives & deletes stored DTC slot (0afeb2/0afe3a/0b087c/0b1c90), clears stored flag bit 7 in
   live status, compacts slot table 0xC3EA..C44D & decrements 0xC3D0 */

void obd_slot_delete_compact(byte param_1)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  
  if (param_1 < 10) {
    obd_slot_archive_hist(param_1);
    obd_slot_clr_sym_masks(param_1);
    obd_ff_buf_clear(param_1);
    sVar1 = *(short *)((int3)&DAT_00c3ec + (uint3)((ushort)param_1 * 10));
    uVar3 = *(ushort *)((uint3)(ushort)(sVar1 * 10) + 0x9231c);
    *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0xff7f;
    obd_simcond_clear(sVar1);
    for (uVar3 = (ushort)param_1 * 10 + 0xc3ea; uVar3 < 0xc444; uVar3 = uVar3 + 1) {
      *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(uVar3 + 10 & 0x3fff) + 0xf0000);
    }
    for (; uVar3 < 0xc44e; uVar3 = uVar3 + 1) {
      *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = 0;
    }
    cVar2 = v_obd_dtc_slot_cnt;
    if (cVar2 != '\0') {
      v_obd_dtc_slot_cnt = cVar2 + -1;
    }
  }
  return;
}


/* ---- disassembly ----
0b05a4  mov [-r0],r9
0b05a6  mov [-r0],r8
0b05a8  mov [-r0],r6
0b05aa  mov r6,r12
0b05ac  cmpb RL6,#0xa
0b05b0  jmpr cc_NC,0x0b062c
0b05b2  movbz r12,RL6
0b05b4  calls 0x0afeb2
0b05b8  movbz r12,RL6
0b05ba  calls 0x0afe3a
0b05be  movbz r12,RL6
0b05c0  calls 0x0b087c
0b05c4  movbz r4,RL6
0b05c6  mov r5,r4
0b05c8  shl r5,#0x2
0b05ca  add r5,r4
0b05cc  shl r5,#0x1
0b05ce  mov r8,[r5+#0xc3ec]
0b05d2  mov r4,r8
0b05d4  shl r4,#0x2
0b05d6  add r4,r8
0b05d8  shl r4,#0x1
0b05da  mov r5,[r4+#0x631c]
0b05de  mov r4,[r5]
0b05e0  and r4,#0xff7f
0b05e4  mov [r5],r4
0b05e6  mov r12,r8
0b05e8  calls 0x0b1c90
0b05ec  mov r9,#0xc3ea
0b05f0  movbz r4,RL6
0b05f2  mov r5,r4
0b05f4  shl r5,#0x2
0b05f6  add r5,r4
0b05f8  shl r5,#0x1
0b05fa  add r9,r5
0b05fc  jmpr cc_UC,0x0b0606
0b05fe  LAB_0b05fe: movb RL4,[r9+#0xa]
0b0602  movb [r9],RL4
0b0604  add r9,#0x1
0b0606  LAB_0b0606: mov r2,#0xc444
0b060a  cmp r9,r2
0b060c  jmpr cc_C,0x0b05fe
0b060e  jmpr cc_UC,0x0b0618
0b0610  LAB_0b0610: movb RL4,#0x0
0b0612  mov r5,r9
0b0614  add r9,#0x1
0b0616  movb [r5],RL4
0b0618  LAB_0b0618: cmp r9,#0xc44e
0b061c  jmpr cc_C,0x0b0610
0b061e  movb RL4,0xc3d0
0b0622  cmpb RL4,#0x0
0b0624  jmpr cc_EQ,0x0b062c
0b0626  subb RL4,#0x1
0b0628  movb 0xc3d0,RL4
0b062c  LAB_0b062c: mov r6,[r0+]
0b062e  mov r8,[r0+]
0b0630  mov r9,[r0+]
0b0632  rets
*/
