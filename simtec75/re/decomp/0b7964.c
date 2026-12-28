// obd_fault_delete_slot @ 0b7964  (104 bytes)

/* delete entry slot (named by 06) */

void obd_fault_delete_slot(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = (param_1 & 0xff) * 0x20 + 0xd1fa;
  bVar1 = *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000);
  uVar3 = (ushort)(bVar1 >> 4) * 2 - 0x262;
  *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
       *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x70000) & ~(1 << (bVar1 & 0xf));
  for (; uVar2 < 0xd31a; uVar2 = uVar2 + 1) {
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(uVar2 + 0x20 & 0x3fff) + 0x70000);
  }
  for (; uVar2 < 0xd33a; uVar2 = uVar2 + 1) {
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
  }
  v_flt_count = v_flt_count + -1;
  obd_fault_count_active();
  return;
}


/* ---- disassembly ----
0b7964  mov r13,#0xd1fa
0b7968  mov r1,r12
0b796a  movbz r14,RL1
0b796c  shl r14,#0x5
0b796e  add r13,r14
0b7970  mov r12,r13
0b7972  movb RL1,[r12]
0b7974  movbz r13,RL1
0b7976  mov r14,#0xfd9e
0b797a  mov r15,r13
0b797c  shr r15,#0x4
0b797e  shl r15,#0x1
0b7980  add r14,r15
0b7982  mov r15,[r14]
0b7984  and r13,#0xf
0b7988  mov r1,#0x1
0b798a  shl r1,r13
0b798c  cpl r1
0b798e  and r15,r1
0b7990  mov [r14],r15
0b7992  mov r1,#0xd31a
0b7996  cmp r1,r12
0b7998  jmpr cc_ULE,0x0b79aa
0b799a  LAB_0b799a: movb RL1,[r12+#0x20]
0b799e  movb [r12],RL1
0b79a0  add r12,#0x1
0b79a2  mov r1,#0xd31a
0b79a6  cmp r1,r12
0b79a8  jmpr cc_UGT,0x0b799a
0b79aa  LAB_0b79aa: mov r1,#0xd33a
0b79ae  cmp r1,r12
0b79b0  jmpr cc_ULE,0x0b79c2
0b79b2  LAB_0b79b2: mov r13,r12
0b79b4  add r12,#0x1
0b79b6  movb [r13],0xff1c
0b79ba  mov r1,#0xd33a
0b79be  cmp r1,r12
0b79c0  jmpr cc_UGT,0x0b79b2
0b79c2  LAB_0b79c2: addb 0xc81a,0xff1e
0b79c6  calls 0x0b79d4
0b79ca  rets
*/
