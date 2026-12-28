// obd_fault_heal @ 0b7548  (132 bytes)

/* fault id passed: if entry debounce counter != 0, clears active bit 0x02 (and MIL 0x80 unless id
   flag 8), counter = 0; deletes entry if never confirmed (0x10 clear) (verified) */

void obd_fault_heal(byte param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  
  bVar5 = obd_fault_find_slot(param_1);
  if (bVar5 < v_flt_count) {
    uVar2 = (ushort)bVar5 * 0x20 + 0xd1fe;
    bVar1 = *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000);
    v_flt_status_tmp = (ushort)bVar1;
    uVar3 = (ushort)bVar5 * 0x20 + 0xd200;
    if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != '\0') {
      if (((bVar1 & 2) == 0) && ((bVar1 & 0x10) == 0)) {
        obd_fault_delete_slot(bVar5);
      }
      else {
        if ((bVar1 & 2) != 0) {
          DAT_00fd46 = DAT_00fd46 | 0x1000;
          uVar4 = v_flt_status_tmp & 0xfffd;
          if (((&v_flt_id_state)[(uint3)param_1 * 2] & 8) == 0) {
            uVar4 = v_flt_status_tmp & 0xff7d;
          }
          v_flt_status_tmp = uVar4;
          v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
        }
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = 0;
        *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
             (byte)v_flt_status_tmp & 0xda | (&v_flt_id_flags)[param_1] & 0x25;
      }
    }
    obd_fault_count_active();
  }
  else {
    v_flt_status_tmp = 0;
  }
  return;
}


/* ---- disassembly ----
0b7548  mov [-r0],r7
0b754a  mov [-r0],r6
0b754c  mov r7,r12
0b754e  movbz r12,RL7
0b7550  calls 0x0b7412
0b7554  movb RL6,RL4
0b7556  cmpb RL6,0xc81a
0b755a  jmpr cc_NC,0x0b75c2
0b755c  mov r12,#0xd1fa
0b7560  movbz r13,RL6
0b7562  shl r13,#0x5
0b7564  add r12,r13
0b7566  mov r13,r12
0b7568  add r13,#0x4
0b756a  movb RL1,[r13]
0b756c  movbz r14,RL1
0b756e  mov 0xfd9c,r14
0b7572  mov r14,r12
0b7574  add r14,#0x6
0b7576  movb RL1,[r14]
0b7578  jmpr cc_EQ,0x0b75bc
0b757a  jb 0xfd9c.0x1,0x0b7582
0b757e  jnb 0xfd9c.0x4,0x0b75b6
0b7582  LAB_0b7582: jnb 0xfd9c.0x1,0x0b759a
0b7586  bset 0xfd46.0xc
0b7588  bclr 0xfd9c.0x1
0b758a  movbz r6,RL7
0b758c  shl r6,#0x1
0b758e  movb RL1,[r6+#0xe24e]
0b7592  jb r1.0x3,0x0b7598
0b7596  bclr 0xfd9c.0x7
0b7598  LAB_0b7598: bset 0xfd44.0x7
0b759a  LAB_0b759a: movb RL6,#0x0
0b759c  movb [r14],RL6
0b759e  movbz r7,RL7
0b75a0  movb RL1,[r7+#0xc81d]
0b75a4  and r1,#0x25
0b75a8  mov r7,0xfd9c
0b75ac  and r7,#0xda
0b75b0  or r7,r1
0b75b2  movb [r13],RL7
0b75b4  jmpr cc_UC,0x0b75bc
0b75b6  LAB_0b75b6: movbz r12,RL6
0b75b8  calls 0x0b7964
0b75bc  LAB_0b75bc: calls 0x0b79d4
0b75c0  jmpr cc_UC,0x0b75c6
0b75c2  LAB_0b75c2: mov 0xfd9c,0xff1c
0b75c6  LAB_0b75c6: mov r6,[r0+]
0b75c8  mov r7,[r0+]
0b75ca  rets
*/
