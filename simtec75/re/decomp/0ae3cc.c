// obd_svc_07 @ 0ae3cc  (146 bytes)

/* SAE J1979 Mode $07 pending DTCs: lists stored faults with (symptom_flags & 0x09)==0x09 and
   v_flt_id_flags & 0x04 (verified) */

void obd_svc_07(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  ushort uVar5;
  ushort uVar6;
  
  if (v_diag_len == 1) {
    uVar6 = v_diag_req_ptr + 1;
    uVar5 = 0;
    bVar4 = 0;
    if (v_flt_count != 0) {
      do {
        uVar2 = uVar5 << 5;
        bVar1 = (&v_flt_tab)[uVar2];
        uVar3 = obd_fault_symptom_flags(bVar1);
        if (((uVar3 & 9) == 9) && (((&v_flt_id_flags)[bVar1] & 4) != 0)) {
          uVar3 = uVar6 + 1;
          *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0x70000) = (&DAT_00d206)[uVar2];
          uVar6 = uVar6 + 2;
          *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = (&DAT_00d205)[uVar2];
          bVar4 = bVar4 + 1;
        }
        uVar5 = uVar5 + 1;
      } while (uVar5 < v_flt_count);
    }
    *(byte *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000) = bVar4;
    v_diag_nrc = 0;
    v_diag_len = (ushort)bVar4 * 2 + 2;
  }
  else {
    v_diag_nrc = 0x12;
  }
  return;
}


/* ---- disassembly ----
0ae3cc  mov [-r0],r7
0ae3ce  mov [-r0],r6
0ae3d0  mov r12,0xf428
0ae3d4  cmp r12,#0x1
0ae3d6  jmpa cc_NE,0x0ae450
0ae3da  mov r13,0xf422
0ae3de  add r13,#0x1
0ae3e0  mov r12,#0x0
0ae3e2  movb RL6,#0x0
0ae3e4  movbz r14,0xc81a
0ae3e8  cmp r14,#0x0
0ae3ea  jmpr cc_ULE,0x0ae43a
0ae3ec  LAB_0ae3ec: mov r14,r12
0ae3ee  shl r14,#0x5
0ae3f0  movb RL7,[r14+#0xd1fa]
0ae3f4  mov [-r0],r13
0ae3f6  mov [-r0],r12
0ae3f8  mov [-r0],r14
0ae3fa  movbz r12,RL7
0ae3fc  calls 0x0b74aa
0ae400  and r4,#0x9
0ae404  mov r14,[r0+]
0ae406  mov r12,[r0+]
0ae408  mov r13,[r0+]
0ae40a  cmp r4,#0x9
0ae40e  jmpr cc_NE,0x0ae430
0ae410  movbz r7,RL7
0ae412  movb RL1,[r7+#0xc81d]
0ae416  jnb r1.0x2,0x0ae430
0ae41a  movb RL7,[r14+#0xd206]
0ae41e  mov r15,r13
0ae420  add r13,#0x1
0ae422  movb [r15],RL7
0ae424  movb RL7,[r14+#0xd205]
0ae428  mov r14,r13
0ae42a  add r13,#0x1
0ae42c  movb [r14],RL7
0ae42e  addb RL6,#0x1
0ae430  LAB_0ae430: add r12,#0x1
0ae432  movbz r7,0xc81a
0ae436  cmp r12,r7
0ae438  jmpr cc_C,0x0ae3ec
0ae43a  LAB_0ae43a: mov r7,0xf422
0ae43e  movb [r7],RL6
0ae440  movb 0xf435,0xff1c
0ae444  movbz r6,RL6
0ae446  shl r6,#0x1
0ae448  add r6,#0x2
0ae44a  mov 0xf428,r6
0ae44e  jmpr cc_UC,0x0ae458
0ae450  LAB_0ae450: movb RL6,#0x12
0ae454  movb 0xf435,RL6
0ae458  LAB_0ae458: mov r6,[r0+]
0ae45a  mov r7,[r0+]
0ae45c  rets
*/
