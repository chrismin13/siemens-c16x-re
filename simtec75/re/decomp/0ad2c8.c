// diag_task @ 0ad2c8  (498 bytes)

/* task 0x73 (10 ms): request processing, response 0x7F/positive (SID|0x40) framing, 0x78 pending,
   sends via ISO-TP (0xD120 code 0x19), queued response 0xD0CA */

void diag_task(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  if ((DAT_00fd00 & 1) != 0) {
    return;
  }
  if (((DAT_00fd02 & 1) == 0) && ((DAT_00fd02 & 0x4000) == 0)) goto LAB_0ad45a;
  if (((DAT_00fd02 & 0x4000) != 0) ||
     (((DAT_00fd02 & 2) == 0 && (((DAT_00fd02 & 4) == 0 || ((DAT_00fd02 & 8) != 0)))))) {
    if ((DAT_00fd02 & 4) == 0) {
      DAT_00fd02 = DAT_00fd02 & 0xfffe | (DAT_00fd02 & 2) >> 1;
    }
    else {
      if (v_isotp_txstate == 0) {
        v_isotp_txstate = 3;
      }
      if (v_isotp_txstate == 3) {
        v_diag_sid = v_diag_sid & 0xbf;
        diag_service_dispatch();
        if ((DAT_00fd02 & 8) == 0) {
          diag_send_response();
          v_isotp_txstate = 3;
          DAT_00fd02 = DAT_00fd02 & 0xbfff | ((PSW & 8) >> 3 ^ 1) << 0xe;
        }
      }
      else {
        DAT_00fd02 = DAT_00fd02 | 0x4000;
      }
    }
    goto LAB_0ad45a;
  }
  if ((DAT_00fd02 & 2) == 0) {
    if (((DAT_00fd02 & 4) != 0) && ((DAT_00fd02 & 8) == 0)) {
      v_diag_sid = v_diag_sid & 0xbf;
LAB_0ad32c:
      diag_service_dispatch();
    }
  }
  else {
    if ((DAT_00fd02 & 0x1000) == 0) {
      v_diag_req_ptr = DAT_00f424;
      goto LAB_0ad32c;
    }
    DAT_00fd02 = DAT_00fd02 & 0xefff | ((PSW & 8) >> 3 ^ 1) << 0xc;
    v_diag_nrc = '\x10';
  }
  sVar3 = v_diag_len;
  if (v_diag_nrc == '\x01') {
    v_diag_len = v_diag_len + -1;
    diag_dpid_tx();
    v_diag_nrc = '\0';
  }
  else if ((DAT_00fd02 & 0x40) == 0) {
    v_diag_len = sVar3;
    if ((DAT_00fd02 & 8) == 0) {
      if (v_isotp_txstate == 0) {
        v_isotp_txstate = 3;
      }
      if (v_isotp_txstate == 3) {
        if (v_diag_nrc == '\0') {
          *(byte *)((uint3)(DAT_00f424 - 1 & 0x3fff) + 0x70000) = v_diag_sid | 0x40;
        }
        else {
          if (v_diag_nrc == 'x') {
            DAT_00f424 = DAT_00f424 + v_diag_len;
          }
          *(undefined1 *)((uint3)(DAT_00f424 - 1 & 0x3fff) + 0x70000) = 0x7f;
          *(byte *)((uint3)(DAT_00f424 & 0x3fff) + 0x70000) = v_diag_sid;
          *(char *)((uint3)(DAT_00f424 + 1 & 0x3fff) + 0x70000) = v_diag_nrc;
          v_diag_len = 3;
        }
        diag_send_response();
        if (v_diag_nrc == 'x') {
          DAT_00f424 = DAT_00f424 - sVar3;
          v_isotp_txstate = 3;
        }
        v_diag_len = sVar3;
        DAT_00fd02 = DAT_00fd02 & 0xbfff | ((PSW & 8) >> 3 ^ 1) << 0xe;
      }
      else {
        DAT_00fd02 = DAT_00fd02 | 0x4000;
      }
    }
  }
  else {
    uVar1 = DAT_00fd02 & 0xffbf;
    uVar2 = DAT_00fd02 & 2;
    v_diag_len = sVar3;
    DAT_00fd02 = uVar1;
    if (uVar2 != 0) {
      DAT_00f424 = v_diag_req_ptr;
      DAT_00f40a = v_diag_req_ptr - 1;
      v_isotp_txstate = 0;
      v_isotp_buf_ptr = DAT_00f40a;
    }
  }
  DAT_00fd02 = DAT_00fd02 & 0xfffd | ((PSW & 8) >> 3 ^ 1) << 1;
LAB_0ad45a:
  sVar3 = v_isotp_txstate;
  if (DAT_00d0ca != 0) {
    v_isotp_buf_ptr = 0xd0cb;
    DAT_00f40a = v_diag_req_ptr - 1;
    DAT_00f410 = (ushort)DAT_00d0ca;
    DAT_00f40e = DAT_00f426;
    DAT_00d120 = 0x19;
    DAT_00d122 = 0x13;
    v_isotp_txstate = 3;
    can_api_request(0xd120);
    v_isotp_buf_ptr = DAT_00f424 - 1;
    DAT_00d0ca = 0;
  }
  v_isotp_txstate = sVar3;
  return;
}


/* ---- disassembly ----
0ad2c8  jnb 0xfd00.0x0,0x0ad2d0
0ad2cc  jmpa cc_UC,0x0ad4b8
0ad2d0  LAB_0ad2d0: jb 0xfd02.0x0,0x0ad2dc
0ad2d4  jb 0xfd02.0xe,0x0ad2dc
0ad2d8  jmpa cc_UC,0x0ad45a
0ad2dc  LAB_0ad2dc: jnb 0xfd02.0xe,0x0ad2e4
0ad2e0  jmpa cc_UC,0x0ad416
0ad2e4  LAB_0ad2e4: jb 0xfd02.0x1,0x0ad2f8
0ad2e8  jb 0xfd02.0x2,0x0ad2f0
0ad2ec  jmpa cc_UC,0x0ad416
0ad2f0  LAB_0ad2f0: jnb 0xfd02.0x3,0x0ad2f8
0ad2f4  jmpa cc_UC,0x0ad416
0ad2f8  LAB_0ad2f8: jnb 0xfd02.0x1,0x0ad31c
0ad2fc  jb 0xfd02.0xc,0x0ad30a
0ad300  mov r12,0xf424
0ad304  mov 0xf422,r12
0ad308  jmpr cc_UC,0x0ad32c
0ad30a  LAB_0ad30a: mov r12,0xff1c
0ad30e  bmovn 0xfd02.0xc,0xff10.0x3
0ad312  movb RL1,#0x10
0ad316  movb 0xf435,RL1
0ad31a  jmpr cc_UC,0x0ad330
0ad31c  LAB_0ad31c: jnb 0xfd02.0x2,0x0ad330
0ad320  jb 0xfd02.0x3,0x0ad330
0ad324  movb RL1,#0xbf
0ad328  andb 0xf436,RL1
0ad32c  LAB_0ad32c: calls 0x0ad206
0ad330  LAB_0ad330: movb RL1,0xf435
0ad334  cmpb RL1,#0x1
0ad336  jmpr cc_NE,0x0ad348
0ad338  add 0xf428,0xff1e
0ad33c  calls 0x0ad75c
0ad340  movb 0xf435,0xff1c
0ad344  jmpa cc_UC,0x0ad40c
0ad348  LAB_0ad348: jnb 0xfd02.0x6,0x0ad36c
0ad34c  bclr 0xfd02.0x6
0ad34e  jnb 0xfd02.0x1,0x0ad40c
0ad352  mov r12,0xf422
0ad356  mov 0xf424,r12
0ad35a  sub r12,#0x1
0ad35c  mov 0xf40a,r12
0ad360  mov 0xf40c,r12
0ad364  mov 0xf3fa,0xff1c
0ad368  jmpa cc_UC,0x0ad40c
0ad36c  LAB_0ad36c: jb 0xfd02.0x3,0x0ad40c
0ad370  mov r12,0xf3fa
0ad374  jmpr cc_NE,0x0ad37c
0ad376  mov r13,#0x3
0ad378  mov 0xf3fa,r13
0ad37c  LAB_0ad37c: mov r12,0xf3fa
0ad380  cmp r12,#0x3
0ad382  jmpa cc_NE,0x0ad40a
0ad386  mov r12,0xf428
0ad38a  movb RL1,0xf435
0ad38e  jmpr cc_EQ,0x0ad3ca
0ad390  cmpb RL1,#0x78
0ad394  jmpr cc_NE,0x0ad3a2
0ad396  mov r13,0xf424
0ad39a  add r13,0xf428
0ad39e  mov 0xf424,r13
0ad3a2  LAB_0ad3a2: movb RL1,#0x7f
0ad3a6  mov r13,0xf424
0ad3aa  sub r13,#0x1
0ad3ac  movb [r13],RL1
0ad3ae  mov r13,0xf424
0ad3b2  movb [r13],0xf436
0ad3b6  movb RL2,0xf435
0ad3ba  mov r13,0xf424
0ad3be  movb [r13+#0x1],RL2
0ad3c2  mov r13,#0x3
0ad3c4  mov 0xf428,r13
0ad3c8  jmpr cc_UC,0x0ad3d8
0ad3ca  LAB_0ad3ca: movb RL1,0xf436
0ad3ce  bset r1.0x6
0ad3d0  mov r13,0xf424
0ad3d4  sub r13,#0x1
0ad3d6  movb [r13],RL1
0ad3d8  LAB_0ad3d8: mov [-r0],r12
0ad3da  calls 0x0ad60e
0ad3de  mov r12,[r0+]
0ad3e0  mov 0xf428,r12
0ad3e4  movb RL1,0xf435
0ad3e8  cmpb RL1,#0x78
0ad3ec  jmpr cc_NE,0x0ad400
0ad3ee  mov r13,0xf424
0ad3f2  sub r13,0xf428
0ad3f6  mov 0xf424,r13
0ad3fa  mov r14,#0x3
0ad3fc  mov 0xf3fa,r14
0ad400  LAB_0ad400: mov r12,0xff1c
0ad404  bmovn 0xfd02.0xe,0xff10.0x3
0ad408  jmpr cc_UC,0x0ad40c
0ad40a  LAB_0ad40a: bset 0xfd02.0xe
0ad40c  LAB_0ad40c: mov r12,0xff1c
0ad410  bmovn 0xfd02.0x1,0xff10.0x3
0ad414  jmpr cc_UC,0x0ad45a
0ad416  LAB_0ad416: jnb 0xfd02.0x2,0x0ad456
0ad41a  mov r12,0xf3fa
0ad41e  jmpr cc_NE,0x0ad426
0ad420  mov r13,#0x3
0ad422  mov 0xf3fa,r13
0ad426  LAB_0ad426: mov r12,0xf3fa
0ad42a  cmp r12,#0x3
0ad42c  jmpr cc_NE,0x0ad452
0ad42e  movb RL1,#0xbf
0ad432  andb 0xf436,RL1
0ad436  calls 0x0ad206
0ad43a  jb 0xfd02.0x3,0x0ad45a
0ad43e  calls 0x0ad60e
0ad442  mov r12,#0x3
0ad444  mov 0xf3fa,r12
0ad448  mov r13,0xff1c
0ad44c  bmovn 0xfd02.0xe,0xff10.0x3
0ad450  jmpr cc_UC,0x0ad45a
0ad452  LAB_0ad452: bset 0xfd02.0xe
0ad454  jmpr cc_UC,0x0ad45a
0ad456  LAB_0ad456: bmov 0xfd02.0x0,0xfd02.0x1
0ad45a  LAB_0ad45a: movb RL1,0xd0ca
0ad45e  jmpr cc_EQ,0x0ad4b8
0ad460  mov r12,#0xd0cb
0ad464  mov 0xf40c,r12
0ad468  mov r13,0xf422
0ad46c  sub r13,#0x1
0ad46e  mov 0xf40a,r13
0ad472  movbz r14,RL1
0ad474  mov 0xf410,r14
0ad478  mov r15,0xf426
0ad47c  mov 0xf40e,r15
0ad480  movb RL2,#0x19
0ad484  movb 0xd120,RL2
0ad488  movb RL3,#0x13
0ad48c  movb 0xd122,RL3
0ad490  mov r12,0xf3fa
0ad494  mov r4,#0x3
0ad496  mov 0xf3fa,r4
0ad49a  mov [-r0],r12
0ad49c  mov r12,#0xd120
0ad4a0  calls 0x0981f2
0ad4a4  mov r12,[r0+]
0ad4a6  mov 0xf3fa,r12
0ad4aa  mov r13,0xf424
0ad4ae  sub r13,#0x1
0ad4b0  mov 0xf40c,r13
0ad4b4  movb 0xd0ca,0xff1c
0ad4b8  LAB_0ad4b8: rets
*/
