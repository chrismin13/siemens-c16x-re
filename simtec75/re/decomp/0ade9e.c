// diag_svc_ae @ 0ade9e  (476 bytes)

/* $AE device control: CPID table 0x91796 (10-byte {cpid, mask, bit, ?, len, cond, far fn}),
   handlers 0x0B908A..0x0B9A6C */

void diag_svc_ae(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  v_diag_nrc = '\0';
  DAT_00c737 = *(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000);
  DAT_00c738 = *(byte *)((uint3)(v_diag_req_ptr + 1 & 0x3fff) + 0x70000);
  DAT_00c736 = *(undefined1 *)((uint3)(v_diag_req_ptr + 2 & 0x3fff) + 0x70000);
  DAT_00c73a = *(undefined1 *)((uint3)(v_diag_req_ptr + 3 & 0x3fff) + 0x70000);
  DAT_00c73b = *(undefined1 *)((uint3)(v_diag_req_ptr + 4 & 0x3fff) + 0x70000);
  DAT_00c73c = *(undefined1 *)((uint3)(v_diag_req_ptr + 5 & 0x3fff) + 0x70000);
  DAT_00c73d = *(undefined1 *)((uint3)(v_diag_req_ptr + 6 & 0x3fff) + 0x70000);
  DAT_00c73e = *(undefined1 *)((uint3)(v_diag_req_ptr + 7 & 0x3fff) + 0x70000);
  DAT_00d0f6 = 0;
  DAT_00d0f8 = 0;
  uVar4 = 0;
  uVar5 = 0;
  DAT_00c73f = 0;
  bVar2 = 0;
  cVar1 = cRam091796;
  while (cVar1 != DAT_00c737) {
    if (*(char *)((uint3)((ushort)bVar2 * 10) + 0x91796) == -1) {
      v_diag_nrc = '1';
    }
    else {
      bVar2 = bVar2 + 1;
    }
    if (v_diag_nrc != '\0') break;
    cVar1 = *(char *)((uint3)((ushort)bVar2 * 10) + 0x91796);
  }
  uVar3 = (ushort)bVar2 * 10 + 0x9797;
  if ((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) == DAT_00c738) ||
     (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) == -1)) {
    DAT_00c739 = bVar2;
    uVar5 = lib_bitset_u32(0,0,*(undefined1 *)((uint3)((ushort)bVar2 * 10) + 0x91798));
  }
  else {
    if ((v_diag_nrc == '\0') &&
       (uVar5 = 0, *(char *)((uint3)((ushort)bVar2 * 10) + 0x91796) == DAT_00c737)) {
      do {
        DAT_00d0f8 = (undefined2)((uint)uVar4 >> 0x10);
        DAT_00d0f6 = (undefined2)uVar4;
        uVar3 = (ushort)bVar2 * 10 + 0x9797;
        DAT_00c73f = DAT_00c73f | *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000);
        if ((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & DAT_00c738) != 0) {
          uVar4 = lib_bitset_u32(DAT_00d0f6,DAT_00d0f8,
                                 *(undefined1 *)((uint3)((ushort)bVar2 * 10) + 0x91798));
          DAT_00c739 = bVar2;
        }
        bVar2 = bVar2 + 1;
        uVar5 = uVar4;
      } while ((v_diag_nrc == '\0') &&
              (*(char *)((uint3)((ushort)bVar2 * 10) + 0x91796) == DAT_00c737));
    }
    if (((~DAT_00c73f & DAT_00c738) != 0) ||
       ((DAT_00c738 == 0 && (*(char *)((uint3)((ushort)bVar2 * 10) + 0x91797) != -1)))) {
      v_diag_nrc = '1';
      uVar5 = 0;
    }
  }
  DAT_00d0f8 = (undefined2)((uint)uVar5 >> 0x10);
  DAT_00d0f6 = (undefined2)uVar5;
  if (v_diag_nrc == '\0') {
    if (*(byte *)((uint3)((ushort)DAT_00c739 * 10) + 0x9179a) == v_diag_len) {
      uVar3 = *(byte *)((uint3)((ushort)DAT_00c739 * 10) + 0x9179b) & v_eng_flags;
      if (uVar3 == 0) {
        DAT_00d0ce = 0;
        DAT_00d0cf = 3;
        diag_devctl_abort_e3();
        uVar5 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      }
      else {
        if ((DAT_00fd02 & 0x400) == 0) {
          DAT_00fd02 = DAT_00fd02 | 0x400;
          DAT_00f604 = DAT_00f42e;
          uVar3 = DAT_00f42e;
        }
        sys_call_far_r4r5(uVar3);
        uVar5 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      }
    }
    else {
      v_diag_nrc = '\x12';
    }
  }
  DAT_00d0f8 = (undefined2)((uint)uVar5 >> 0x10);
  DAT_00d0f6 = (undefined2)uVar5;
  return;
}


/* ---- disassembly ----
0ade9e  mov [-r0],r6
0adea0  mov r12,0xf422
0adea4  movb 0xf435,0xff1c
0adea8  movb RL1,[r12+]
0adeaa  movb 0xc737,RL1
0adeae  movb RL2,[r12+]
0adeb0  movb 0xc738,RL2
0adeb4  movb RL3,[r12+]
0adeb6  movb 0xc736,RL3
0adeba  movb RL4,[r12+]
0adebc  movb 0xc73a,RL4
0adec0  movb RL5,[r12+]
0adec2  movb 0xc73b,RL5
0adec6  movb RL6,[r12+]
0adec8  movb 0xc73c,RL6
0adecc  movb 0xc73d,[r12]
0aded0  movb RL6,[r12+#0x1]
0aded4  movb 0xc73e,RL6
0aded8  mov 0xd0f6,0xff1c
0adedc  mov 0xd0f8,0xff1c
0adee0  movb 0xc73f,0xff1c
0adee4  movb RL6,#0x0
0adee6  movb RL1,0x9796
0adeea  cmpb RL1,0xc737
0adeee  jmpr cc_EQ,0x0adf2a
0adef0  LAB_0adef0: movbz r12,RL6
0adef2  mov r13,r12
0adef4  shl r13,#0x2
0adef6  add r13,r12
0adef8  shl r13,#0x1
0adefa  movb RL1,[r13+#0x9796]
0adefe  cmpb RL1,#0xff
0adf02  jmpr cc_NE,0x0adf0e
0adf04  movb RL1,#0x31
0adf08  movb 0xf435,RL1
0adf0c  jmpr cc_UC,0x0adf10
0adf0e  LAB_0adf0e: addb RL6,#0x1
0adf10  LAB_0adf10: movb RL1,0xf435
0adf14  jmpr cc_NE,0x0adf2a
0adf16  movbz r12,RL6
0adf18  mov r13,r12
0adf1a  shl r13,#0x2
0adf1c  add r13,r12
0adf1e  shl r13,#0x1
0adf20  movb RL2,[r13+#0x9796]
0adf24  cmpb RL2,0xc737
0adf28  jmpr cc_NE,0x0adef0
0adf2a  LAB_0adf2a: mov r12,#0x9797
0adf2e  movbz r13,RL6
0adf30  mov r14,r13
0adf32  shl r13,#0x2
0adf34  add r13,r14
0adf36  shl r13,#0x1
0adf38  add r12,r13
0adf3a  movb RL1,[r12]
0adf3c  cmpb RL1,0xc738
0adf40  jmpa cc_EQ,0x0adff4
0adf44  movb RL1,[r12]
0adf46  cmpb RL1,#0xff
0adf4a  jmpa cc_EQ,0x0adff4
0adf4e  movb RL1,0xf435
0adf52  jmpr cc_NE,0x0adfbc
0adf54  movb RL2,[r13+#0x9796]
0adf58  cmpb RL2,0xc737
0adf5c  jmpr cc_NE,0x0adfbc
0adf5e  LAB_0adf5e: mov r13,#0x9797
0adf62  movbz r12,RL6
0adf64  mov r14,r12
0adf66  shl r12,#0x2
0adf68  add r12,r14
0adf6a  shl r12,#0x1
0adf6c  add r13,r12
0adf6e  movb RL1,[r13]
0adf70  orb 0xc73f,RL1
0adf74  movb RL1,[r13]
0adf76  movbz r13,RL1
0adf78  movbz r14,0xc738
0adf7c  and r13,r14
0adf7e  jmpr cc_EQ,0x0adfa0
0adf80  mov r14,r12
0adf82  mov r12,0xd0f6
0adf86  mov r13,0xd0f8
0adf8a  movb RL1,[r14+#0x9798]
0adf8e  movbz r14,RL1
0adf90  calls 0x0ae07a
0adf94  mov 0xd0f6,r4
0adf98  mov 0xd0f8,r5
0adf9c  movb 0xc739,RL6
0adfa0  LAB_0adfa0: addb RL6,#0x1
0adfa2  movb RL1,0xf435
0adfa6  jmpr cc_NE,0x0adfbc
0adfa8  movbz r12,RL6
0adfaa  mov r13,r12
0adfac  shl r13,#0x2
0adfae  add r13,r12
0adfb0  shl r13,#0x1
0adfb2  movb RL2,[r13+#0x9796]
0adfb6  cmpb RL2,0xc737
0adfba  jmpr cc_EQ,0x0adf5e
0adfbc  LAB_0adfbc: movb RL1,0xc73f
0adfc0  cplb RL1
0adfc2  andb RL1,0xc738
0adfc6  jmpr cc_NE,0x0adfe2
0adfc8  movb RL1,0xc738
0adfcc  jmpr cc_NE,0x0ae018
0adfce  movbz r6,RL6
0adfd0  mov r12,r6
0adfd2  shl r12,#0x2
0adfd4  add r12,r6
0adfd6  shl r12,#0x1
0adfd8  movb RL6,[r12+#0x9797]
0adfdc  cmpb RL6,#0xff
0adfe0  jmpr cc_EQ,0x0ae018
0adfe2  LAB_0adfe2: movb RL6,#0x31
0adfe6  movb 0xf435,RL6
0adfea  mov 0xd0f6,0xff1c
0adfee  mov 0xd0f8,0xff1c
0adff2  jmpr cc_UC,0x0ae018
0adff4  LAB_0adff4: movb 0xc739,RL6
0adff8  mov r12,#0x0
0adffa  mov r13,#0x0
0adffc  movbz r14,RL6
0adffe  mov r15,r14
0ae000  shl r15,#0x2
0ae002  add r15,r14
0ae004  shl r15,#0x1
0ae006  movb RL1,[r15+#0x9798]
0ae00a  movbz r14,RL1
0ae00c  calls 0x0ae07a
0ae010  mov 0xd0f6,r4
0ae014  mov 0xd0f8,r5
0ae018  LAB_0ae018: movb RL6,0xf435
0ae01c  jmpr cc_NE,0x0ae076
0ae01e  movbz r12,0xc739
0ae022  mov r13,r12
0ae024  shl r12,#0x2
0ae026  add r12,r13
0ae028  shl r12,#0x1
0ae02a  movb RL1,[r12+#0x979a]
0ae02e  movbz r13,RL1
0ae030  cmp r13,0xf428
0ae034  jmpr cc_NE,0x0ae06e
0ae036  movb RL1,[r12+#0x979b]
0ae03a  movbz r13,RL1
0ae03c  and r13,0xfdbe
0ae040  jmpr cc_EQ,0x0ae05e
0ae042  jb 0xfd02.0xa,0x0ae050
0ae046  bset 0xfd02.0xa
0ae048  mov r13,0xf42e
0ae04c  mov 0xf604,r13
0ae050  LAB_0ae050: mov r4,[r12+#0x979c]
0ae054  mov r5,[r12+#0x979e]
0ae058  calls 0x0bfff8
0ae05c  jmpr cc_UC,0x0ae076
0ae05e  LAB_0ae05e: movb 0xd0ce,0xff1c
0ae062  movb RL6,#0x3
0ae064  movb 0xd0cf,RL6
0ae068  calls 0x0ae094
0ae06c  jmpr cc_UC,0x0ae076
0ae06e  LAB_0ae06e: movb RL6,#0x12
0ae072  movb 0xf435,RL6
0ae076  LAB_0ae076: mov r6,[r0+]
0ae078  rets
*/
