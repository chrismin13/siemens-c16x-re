// diag_svc_a9_read_dtc @ 0d8fea  (256 bytes)

/* Tester service $A9, read fault codes. 80: one code, only when sent to this ECU alone. 81: all
   codes whose status fits the given mask (CBFF); when sent to several control units only mask 0x12
   is allowed. 8F: report changes from now on (FD7E.8). No direct answer (FD02.6): the frames come
   from task 0x74 (0d90fc). A request while another readout runs is ignored, except during 8F
   (0d8fea). NRC 12 for a wrong length. Service table 0x91A4A */

void diag_svc_a9_read_dtc(void)

{
  ushort uVar1;
  
  if ((DAT_00cbfa == '\0') || ((v_eng_flags3 & 0x100) != 0)) {
    DAT_00cbfa = *(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000);
    if (DAT_00cbfa == -0x80) {
      if ((v_diag_len == 5) && ((DAT_00fd02 & 0x10) == 0)) {
        DAT_00cbfc = *(undefined1 *)((uint3)(v_diag_req_ptr + 1 & 0x3fff) + 0x70000);
        DAT_00cbfd = *(undefined1 *)((uint3)(v_diag_req_ptr + 2 & 0x3fff) + 0x70000);
        DAT_00cbfe = *(undefined1 *)((uint3)(v_diag_req_ptr + 3 & 0x3fff) + 0x70000);
        DAT_00cbfb = 0;
        v_dpid_flags = v_dpid_flags + 1 | 0x10;
        uVar1 = DAT_00fd02 | 0x40;
        goto LAB_0d90c4;
      }
    }
    else if (DAT_00cbfa == -0x7f) {
      if ((v_diag_len == 3) &&
         ((DAT_00cbff = *(char *)((uint3)(v_diag_req_ptr + 1 & 0x3fff) + 0x70000),
          (DAT_00fd02 & 0x10) == 0 || (DAT_00cbff == '\x12')))) {
        DAT_00cc00 = 0;
        v_dpid_flags = v_dpid_flags + 1 | 0x10;
        DAT_00cbfb = 0;
        uVar1 = DAT_00fd02 | 0x40;
        goto LAB_0d90c4;
      }
    }
    else if (((DAT_00cbfa == -0x71) && (v_diag_len == 2)) && ((DAT_00fd02 & 0x10) == 0)) {
      v_eng_flags3 = v_eng_flags3 | 0x100;
      uVar1 = DAT_00fd02 | 0x40;
      if ((DAT_00fd02 & 0x400) == 0) {
        DAT_00f604 = DAT_00f42e;
        uVar1 = DAT_00fd02 | 0x440;
      }
      goto LAB_0d90c4;
    }
    v_diag_nrc = 0x12;
    DAT_00cbfa = '\0';
    uVar1 = DAT_00fd02;
  }
  else {
    uVar1 = DAT_00fd02 | 0x40;
  }
LAB_0d90c4:
  DAT_00fd02 = uVar1;
  v_diag_req_ptr = DAT_00f424;
  if ((((v_eng_flags3 & 0x100) != 0) && (DAT_00cbfa != -0x71)) &&
     (v_eng_flags3 = v_eng_flags3 | 0x200, DAT_00cbfa == '\0')) {
    DAT_00cbfa = -0x71;
  }
  return;
}


/* ---- disassembly ----
0d8fea  movb RL1,0xcbfa
0d8fee  jmpr cc_EQ,0x0d8ff4
0d8ff0  jnb 0xfd7e.0x8,0x0d90c2
0d8ff4  LAB_0d8ff4: mov r12,0xf422
0d8ff8  movb RL1,[r12+]
0d8ffa  mov 0xf422,r12
0d8ffe  movb 0xcbfa,RL1
0d9002  cmpb RL1,#0x80
0d9006  jmpr cc_EQ,0x0d901a
0d9008  cmpb RL1,#0x81
0d900c  jmpr cc_EQ,0x0d905e
0d900e  cmpb RL1,#0x8f
0d9012  jmpa cc_EQ,0x0d9094
0d9016  jmpa cc_UC,0x0d90b4
0d901a  LAB_0d901a: mov r12,0xf428
0d901e  cmp r12,#0x5
0d9020  jmpa cc_NE,0x0d90b4
0d9024  jb 0xfd02.0x4,0x0d90b4
0d9028  mov r13,0xf422
0d902c  movb RL1,[r13+]
0d902e  mov 0xf422,r13
0d9032  movb 0xcbfc,RL1
0d9036  mov r14,0xf422
0d903a  movb RL2,[r14+]
0d903c  mov 0xf422,r14
0d9040  movb 0xcbfd,RL2
0d9044  movb 0xcbfe,[r14]
0d9048  bset 0xfd02.0x6
0d904a  movb 0xcbfb,0xff1c
0d904e  subb 0xd0d2,0xff1e
0d9052  movb RL3,#0x10
0d9056  orb 0xd0d2,RL3
0d905a  jmpa cc_UC,0x0d90c4
0d905e  LAB_0d905e: mov r12,0xf428
0d9062  cmp r12,#0x3
0d9064  jmpr cc_NE,0x0d90b4
0d9066  mov r13,0xf422
0d906a  movb 0xcbff,[r13]
0d906e  jnb 0xfd02.0x4,0x0d907c
0d9072  movbz r14,0xcbff
0d9076  cmp r14,#0x12
0d907a  jmpr cc_NE,0x0d90b4
0d907c  LAB_0d907c: movb 0xcc00,0xff1c
0d9080  bset 0xfd02.0x6
0d9082  subb 0xd0d2,0xff1e
0d9086  movb RL1,#0x10
0d908a  orb 0xd0d2,RL1
0d908e  movb 0xcbfb,0xff1c
0d9092  jmpr cc_UC,0x0d90c4
0d9094  LAB_0d9094: mov r12,0xf428
0d9098  cmp r12,#0x2
0d909a  jmpr cc_NE,0x0d90b4
0d909c  jb 0xfd02.0x4,0x0d90b4
0d90a0  bset 0xfd02.0x6
0d90a2  bset 0xfd7e.0x8
0d90a4  jb 0xfd02.0xa,0x0d90c4
0d90a8  bset 0xfd02.0xa
0d90aa  mov r13,0xf42e
0d90ae  mov 0xf604,r13
0d90b2  jmpr cc_UC,0x0d90c4
0d90b4  LAB_0d90b4: movb RL1,#0x12
0d90b8  movb 0xf435,RL1
0d90bc  movb 0xcbfa,0xff1c
0d90c0  jmpr cc_UC,0x0d90c4
0d90c2  LAB_0d90c2: bset 0xfd02.0x6
0d90c4  LAB_0d90c4: mov r12,0xf424
0d90c8  mov 0xf422,r12
0d90cc  jnb 0xfd7e.0x8,0x0d90e8
0d90d0  movb RL1,0xcbfa
0d90d4  cmpb RL1,#0x8f
0d90d8  jmpr cc_EQ,0x0d90e8
0d90da  bset 0xfd7e.0x9
0d90dc  cmpb RL1,#0x0
0d90de  jmpr cc_NE,0x0d90e8
0d90e0  movb RL2,#0x8f
0d90e4  movb 0xcbfa,RL2
0d90e8  LAB_0d90e8: rets
*/
