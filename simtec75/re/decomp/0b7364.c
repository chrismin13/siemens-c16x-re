// obd_fault_aging @ 0b7364  (174 bytes)

/* Once per trip when the engine stops with the ignition off (0d985e): fades old faults. For each
   slot refreshes the lamp bit; if a warm-up was done (FDC6.10) and the fault was tested and not
   seen on this trip, counts +9 down by 1 (start value 702cc or 702cd = 40) and at 0 deletes the
   slot and its state */

void obd_fault_aging(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  byte bVar5;
  char cVar6;
  
  if ((v_flt_count != 0) && (bVar5 = 0, v_flt_count != 0)) {
    do {
      uVar4 = (ushort)bVar5 * 0x20;
      bVar2 = (&v_flt_tab)[uVar4];
      bVar1 = *(byte *)((uint3)(uVar4 + 0xd1fe & 0x3fff) + 0x70000);
      v_flt_status_tmp = (ushort)bVar1;
      bVar3 = (&v_flt_id_state)[(uint3)bVar2 * 2];
      if ((((bVar1 & 2) == 0) || (cVar6 = obd_fault_mil_cond(bVar5), cVar6 == '\0')) &&
         ((bVar3 & 8) == 0)) {
        v_flt_status_tmp = v_flt_status_tmp & 0xff7f;
      }
      else {
        v_flt_status_tmp = v_flt_status_tmp | 0x80;
      }
      *(undefined1 *)((uint3)(uVar4 + 0xd1fe & 0x3fff) + 0x70000) = (undefined1)v_flt_status_tmp;
      if (((((v_app_flags & 0x400) == 0) || ((v_flt_status_tmp & 2) != 0)) || ((bVar3 & 0x20) == 0))
         || ((bVar3 & 0x10) != 0)) {
LAB_0b7402:
        bVar5 = bVar5 + 1;
      }
      else {
        uVar4 = uVar4 + 0xd203;
        cVar6 = *(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) + -1;
        *(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) = cVar6;
        if ((cVar6 != '\0') || ((bVar3 & 3) != 0)) {
          if (*(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) == '\0') {
            *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 1;
          }
          goto LAB_0b7402;
        }
        obd_flt_slot_deleted_cb(bVar2);
        obd_fault_delete_slot(bVar5);
      }
    } while (bVar5 < v_flt_count);
  }
  return;
}


/* ---- disassembly ----
0b7364  mov [-r0],r8
0b7366  mov [-r0],r7
0b7368  mov [-r0],r6
0b736a  movb RL1,0xc81a
0b736e  cmpb RL1,#0x0
0b7370  jmpa cc_ULE,0x0b740a
0b7374  movb RL1,#0x0
0b7376  movb RL2,#0x0
0b7378  cmpb RL2,0xc81a
0b737c  jmpa cc_NC,0x0b740a
0b7380  LAB_0b7380: movbz r8,RL1
0b7382  shl r8,#0x5
0b7384  movb RL6,[r8+#0xd1fa]
0b7388  mov r12,#0xd1fe
0b738c  add r12,r8
0b738e  movb RL7,[r12]
0b7390  movbz r7,RL7
0b7392  mov 0xfd9c,r7
0b7396  movbz r13,RL6
0b7398  shl r13,#0x1
0b739a  movb RL7,[r13+#0xe24e]
0b739e  jnb 0xfd9c.0x1,0x0b73b4
0b73a2  mov [-r0],r1
0b73a4  mov [-r0],r12
0b73a6  movbz r12,RL1
0b73a8  calls 0x0b7720
0b73ac  mov r12,[r0+]
0b73ae  mov r1,[r0+]
0b73b0  cmpb RL4,#0x0
0b73b2  jmpr cc_NE,0x0b73b8
0b73b4  LAB_0b73b4: jnb r7.0x3,0x0b73bc
0b73b8  LAB_0b73b8: bset 0xfd9c.0x7
0b73ba  jmpr cc_UC,0x0b73be
0b73bc  LAB_0b73bc: bclr 0xfd9c.0x7
0b73be  LAB_0b73be: movb [r12],0xfd9c
0b73c2  jnb 0xfdc6.0xa,0x0b7402
0b73c6  jb 0xfd9c.0x1,0x0b7402
0b73ca  jnb r7.0x5,0x0b7402
0b73ce  jb r7.0x4,0x0b7402
0b73d2  mov r12,#0xd203
0b73d6  add r12,r8
0b73d8  movb RL2,[r12]
0b73da  subb RL2,#0x1
0b73dc  movb [r12],RL2
0b73de  cmpb RL2,#0x0
0b73e0  jmpr cc_NE,0x0b73fa
0b73e2  andb RL7,#0x3
0b73e4  jmpr cc_NE,0x0b73fa
0b73e6  mov r8,r1
0b73e8  movbz r12,RL6
0b73ea  calls 0x0c9268
0b73ee  mov r1,r8
0b73f0  movbz r12,RL1
0b73f2  calls 0x0b7964
0b73f6  mov r1,r8
0b73f8  jmpr cc_UC,0x0b7404
0b73fa  LAB_0b73fa: movb RL6,[r12]
0b73fc  jmpr cc_NE,0x0b7402
0b73fe  movb RL6,#0x1
0b7400  movb [r12],RL6
0b7402  LAB_0b7402: addb RL1,#0x1
0b7404  LAB_0b7404: cmpb RL1,0xc81a
0b7408  jmpr cc_C,0x0b7380
0b740a  LAB_0b740a: mov r6,[r0+]
0b740c  mov r7,[r0+]
0b740e  mov r8,[r0+]
0b7410  rets
*/
