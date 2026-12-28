// diag_svc_1a @ 0ad830  (438 bytes)

/* $1A: DID table 0x912D8 (len 2), 1A 3F xx (0b7f98), 1A 3A pid16 -> PID switch 0cc570 (4-byte
   reply) */

void diag_svc_1a(void)

{
  short sVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  byte bVar5;
  byte bVar6;
  ushort uVar7;
  undefined2 local_4;
  
  v_diag_nrc = 0x12;
  if (v_diag_len != 2) {
    if (v_diag_len == 3) {
      if (*(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000) != '?') {
        v_diag_nrc = 0x12;
        return;
      }
      if ((DAT_00fd02 & 0x10) != 0) {
        v_diag_nrc = 0x12;
        return;
      }
      uVar7 = diag_svc_1a_3f(*(undefined1 *)((uint3)(v_diag_req_ptr + 1 & 0x3fff) + 0x70000),
                             v_diag_req_ptr + 2);
      if ((uVar7 & 0xff) != 0) {
        v_diag_len = (uVar7 & 0xff) + 3;
        v_diag_nrc = 0;
        return;
      }
      v_diag_len = 0;
    }
    else {
      if (v_diag_len != 4) {
        v_diag_nrc = 0x12;
        return;
      }
      if (*(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000) != ':') {
        v_diag_nrc = 0x12;
        return;
      }
      if ((DAT_00fd02 & 0x10) != 0) {
        v_diag_nrc = 0x12;
        return;
      }
      uVar4 = *(undefined1 *)((uint3)(v_diag_req_ptr + 1 & 0x3fff) + 0x70000);
      uVar2 = *(undefined1 *)((uint3)(v_diag_req_ptr + 2 & 0x3fff) + 0x70000);
      local_4 = CONCAT11(uVar4,uVar2);
      uVar7 = v_diag_req_ptr & 0x3fff;
      v_diag_req_ptr = v_diag_req_ptr + 1;
      *(undefined1 *)((uint3)uVar7 + 0x70000) = uVar4;
      uVar7 = v_diag_req_ptr & 0x3fff;
      v_diag_req_ptr = v_diag_req_ptr + 1;
      *(undefined1 *)((uint3)uVar7 + 0x70000) = uVar2;
      bVar6 = diag_pid_read(local_4,v_diag_req_ptr,0xf7,0);
      if ((bVar6 != 0xfe) && (bVar6 < 5)) {
        bVar5 = 4;
        do {
          bVar5 = bVar5 - 1;
          if (bVar5 < (byte)(4 - bVar6)) {
            uVar4 = 0;
          }
          else {
            uVar4 = *(undefined1 *)
                     ((uint3)((v_diag_req_ptr + bVar5) - (ushort)(byte)(4 - bVar6) & 0x3fff) +
                     0x70000);
          }
          *(undefined1 *)((uint3)(v_diag_req_ptr + bVar5 & 0x3fff) + 0x70000) = uVar4;
        } while (bVar5 != 0);
        v_diag_req_ptr = DAT_00f424;
        v_diag_len = 7;
        v_diag_nrc = 0;
        return;
      }
    }
    v_diag_nrc = 0x31;
    return;
  }
  v_diag_nrc = 0x31;
  bVar6 = 0;
  do {
    uVar7 = (ushort)bVar6 * 0xc;
    if (*(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000) == *(char *)((uint3)uVar7 + 0x912d8))
    {
      bVar6 = *(byte *)((uint3)uVar7 + 0x912d9);
      if (((DAT_00fd02 & 0x10) != 0) && (5 < bVar6)) goto LAB_0ad9d4;
      v_diag_req_ptr = v_diag_req_ptr + 1;
      if (*(char *)((uint3)uVar7 + 0x912da) == '\x01') {
        sys_call_far_r4r5();
      }
      else {
        sVar1 = *(short *)((uint3)uVar7 + 0x912dc);
        uVar7 = *(ushort *)((uint3)uVar7 + 0x912de);
        bVar5 = 0;
        if (bVar6 != 0) {
          do {
            uVar3 = v_diag_req_ptr & 0x3fff;
            v_diag_req_ptr = v_diag_req_ptr + 1;
            *(undefined1 *)((uint3)uVar3 + 0x70000) =
                 *(undefined1 *)((uint3)(sVar1 + (ushort)bVar5) + (uint3)uVar7 * 0x4000);
            bVar5 = bVar5 + 1;
          } while (bVar5 < bVar6);
        }
      }
      v_diag_len = bVar6 + 2;
      v_diag_req_ptr = DAT_00f424;
      v_diag_nrc = 0;
      bVar6 = 0xff;
    }
    else if (*(char *)((uint3)uVar7 + 0x912d8) == -1) {
LAB_0ad9d4:
      bVar6 = 0xff;
    }
    else {
      bVar6 = bVar6 + 1;
    }
    if (bVar6 == 0xff) {
      return;
    }
  } while( true );
}


/* ---- disassembly ----
0ad830  mov [-r0],r6
0ad832  sub r0,#0x2
0ad834  movb RL1,#0x12
0ad838  movb 0xf435,RL1
0ad83c  mov r12,0xf428
0ad840  cmp r12,#0x2
0ad842  jmpr cc_EQ,0x0ad854
0ad844  cmp r12,#0x3
0ad846  jmpa cc_EQ,0x0ad900
0ad84a  cmp r12,#0x4
0ad84c  jmpa cc_EQ,0x0ad936
0ad850  jmpa cc_UC,0x0ad9e0
0ad854  LAB_0ad854: movb RL6,#0x31
0ad858  movb 0xf435,RL6
0ad85c  movb RL3,#0x0
0ad85e  LAB_0ad85e: movbz r6,RL3
0ad860  mov r14,r6
0ad862  shl r14,#0x2
0ad864  sub r14,r6
0ad866  shl r14,#0x2
0ad868  movb RL2,[r14+#0x92d8]
0ad86c  mov r6,0xf422
0ad870  movb RL1,[r6]
0ad872  cmpb RL1,RL2
0ad874  jmpa cc_NE,0x0ad8f2
0ad878  movb RL6,[r14+#0x92d9]
0ad87c  jnb 0xfd02.0x4,0x0ad886
0ad880  cmpb RL6,#0x5
0ad882  jmpa cc_UGT,0x0ad9d4
0ad886  LAB_0ad886: mov r12,0xf422
0ad88a  add r12,#0x1
0ad88c  mov 0xf422,r12
0ad890  movb RL1,[r14+#0x92da]
0ad894  cmpb RL1,#0x1
0ad896  jmpr cc_EQ,0x0ad8ca
0ad898  mov r12,[r14+#0x92dc]
0ad89c  mov r13,[r14+#0x92de]
0ad8a0  movb RL2,#0x0
0ad8a2  cmpb RL6,#0x0
0ad8a4  jmpr cc_ULE,0x0ad8d6
0ad8a6  LAB_0ad8a6: movbz r14,RL2
0ad8a8  mov r15,r12
0ad8aa  mov r1,r13
0ad8ac  add r15,r14
0ad8ae  extp r1, #0x1
0ad8b0  movb RL1,[r15]
0ad8b2  mov r14,0xf422
0ad8b6  mov r15,0xf422
0ad8ba  add r15,#0x1
0ad8bc  mov 0xf422,r15
0ad8c0  movb [r14],RL1
0ad8c2  addb RL2,#0x1
0ad8c4  cmpb RL2,RL6
0ad8c6  jmpr cc_C,0x0ad8a6
0ad8c8  jmpr cc_UC,0x0ad8d6
0ad8ca  LAB_0ad8ca: mov r4,[r14+#0x92e0]
0ad8ce  mov r5,[r14+#0x92e2]
0ad8d2  calls 0x0bfff8
0ad8d6  LAB_0ad8d6: movbz r6,RL6
0ad8d8  add r6,#0x2
0ad8da  mov 0xf428,r6
0ad8de  mov r12,0xf424
0ad8e2  mov 0xf422,r12
0ad8e6  movb 0xf435,0xff1c
0ad8ea  movb RL3,#0xff
0ad8ee  jmpa cc_UC,0x0ad9d8
0ad8f2  LAB_0ad8f2: cmpb RL2,#0xff
0ad8f6  jmpa cc_EQ,0x0ad9d4
0ad8fa  addb RL3,#0x1
0ad8fc  jmpa cc_UC,0x0ad9d8
0ad900  LAB_0ad900: mov r6,0xf422
0ad904  movb RL1,[r6]
0ad906  cmpb RL1,#0x3f
0ad90a  jmpa cc_NE,0x0ad9e0
0ad90e  jb 0xfd02.0x4,0x0ad9e0
0ad912  movb RL1,[r6+#0x1]
0ad916  movbz r12,RL1
0ad918  mov r13,r6
0ad91a  add r13,#0x2
0ad91c  calls 0x0b7f98
0ad920  movbz r6,RL4
0ad922  mov 0xf428,r6
0ad926  cmp r6,#0x0
0ad928  jmpa cc_EQ,0x0ad9ca
0ad92c  mov r12,#0x3
0ad92e  add 0xf428,r12
0ad932  jmpa cc_UC,0x0ad9c4
0ad936  LAB_0ad936: mov r6,0xf422
0ad93a  movb RL1,[r6]
0ad93c  cmpb RL1,#0x3a
0ad940  jmpa cc_NE,0x0ad9e0
0ad944  jb 0xfd02.0x4,0x0ad9e0
0ad948  mov r12,r6
0ad94a  add r12,#0x1
0ad94c  movb RL1,[r12]
0ad94e  movb [r0+#0x1],RL1
0ad952  movb RL2,[r6+#0x2]
0ad956  movb [r0],RL2
0ad958  mov 0xf422,r12
0ad95c  movb [r6],RL1
0ad95e  mov r6,0xf422
0ad962  mov r12,0xf422
0ad966  add r12,#0x1
0ad968  mov 0xf422,r12
0ad96c  movb [r6],[r0]
0ad96e  mov r12,[r0]
0ad970  mov r13,0xf422
0ad974  mov r14,#0xf7
0ad978  mov r15,#0x0
0ad97a  calls 0x0cc570
0ad97e  movb RL6,RL4
0ad980  cmpb RL6,#0xfe
0ad984  jmpr cc_EQ,0x0ad9ca
0ad986  cmpb RL6,#0x5
0ad988  jmpr cc_NC,0x0ad9ca
0ad98a  movb RL2,#0x4
0ad98c  subb RL2,RL6
0ad98e  movb RL3,#0x4
0ad990  LAB_0ad990: subb RL3,#0x1
0ad992  cmpb RL3,RL2
0ad994  jmpr cc_C,0x0ad9a6
0ad996  mov r6,0xf422
0ad99a  movbz r12,RL3
0ad99c  add r6,r12
0ad99e  movbz r12,RL2
0ad9a0  sub r6,r12
0ad9a2  movb RL1,[r6]
0ad9a4  jmpr cc_UC,0x0ad9a8
0ad9a6  LAB_0ad9a6: movb RL1,#0x0
0ad9a8  LAB_0ad9a8: mov r6,0xf422
0ad9ac  movbz r12,RL3
0ad9ae  add r6,r12
0ad9b0  movb [r6],RL1
0ad9b2  cmpb RL3,#0x0
0ad9b4  jmpr cc_UGT,0x0ad990
0ad9b6  mov r6,#0x7
0ad9b8  mov 0xf428,r6
0ad9bc  mov r12,0xf424
0ad9c0  mov 0xf422,r12
0ad9c4  LAB_0ad9c4: movb 0xf435,0xff1c
0ad9c8  jmpr cc_UC,0x0ad9e0
0ad9ca  LAB_0ad9ca: movb RL6,#0x31
0ad9ce  movb 0xf435,RL6
0ad9d2  jmpr cc_UC,0x0ad9e0
0ad9d4  LAB_0ad9d4: movb RL3,#0xff
0ad9d8  LAB_0ad9d8: cmpb RL3,#0xff
0ad9dc  jmpa cc_NE,0x0ad85e
0ad9e0  LAB_0ad9e0: add r0,#0x2
0ad9e2  mov r6,[r0+]
0ad9e4  rets
*/
