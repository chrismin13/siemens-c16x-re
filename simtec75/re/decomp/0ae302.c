// obd_svc_06 @ 0ae302  (202 bytes)

/* SAE J1979 Mode $06 monitor test results: dispatches 16-entry MID table at 0x90B28
   (00/01/02/20/21/40/41/42/60/80/A0..A5) (verified) */

void obd_svc_06(void)

{
  byte bVar1;
  char *pcVar2;
  ushort uVar3;
  ushort uVar4;
  
  v_diag_nrc = '\x12';
  if ((v_diag_len < 2) || (7 < v_diag_len)) {
    DAT_00fd02 = DAT_00fd02 | 0x40;
  }
  else {
    pcVar2 = (char *)(-0x3d01 - v_diag_len);
    bVar1 = 0;
    uVar4 = (ushort)v_diag_req_ptr;
    v_diag_req_ptr = pcVar2;
    if (v_diag_len != 0) {
      do {
        uVar3 = uVar4 & 0x3fff;
        uVar4 = uVar4 + 1;
        *(undefined1 *)((uint3)((ushort)pcVar2 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)uVar3 + 0x70000);
        bVar1 = bVar1 + 1;
        pcVar2 = pcVar2 + 1;
      } while (bVar1 < v_diag_len);
    }
    pcVar2 = v_diag_req_ptr;
    v_diag_req_ptr = (char *)0xc2fe;
    v_diag_len = 1;
    uVar4 = DAT_00f424;
    if (pcVar2 < (char *)0xc2fe) {
      do {
        uVar3 = 0;
        do {
          if (*(char *)((uint3)(uVar3 * 6) + 0x90b28) == *pcVar2) {
            bVar1 = sys_call_far_r4r5(uVar4);
            uVar4 = uVar4 + bVar1;
            v_diag_len = v_diag_len + bVar1;
            v_diag_nrc = '\0';
            break;
          }
          uVar3 = uVar3 + 1;
        } while (uVar3 < 0x10);
        pcVar2 = pcVar2 + 1;
      } while (pcVar2 < v_diag_req_ptr);
    }
    if (v_diag_nrc == '\x12') {
      DAT_00fd02 = DAT_00fd02 | 0x40;
    }
    v_diag_req_ptr = (char *)DAT_00f424;
  }
  return;
}


/* ---- disassembly ----
0ae302  mov [-r0],r6
0ae304  movb RL1,#0x12
0ae308  movb 0xf435,RL1
0ae30c  mov r12,0xf428
0ae310  cmp r12,#0x2
0ae312  jmpa cc_C,0x0ae3c6
0ae316  cmp r12,#0x7
0ae318  jmpa cc_UGT,0x0ae3c6
0ae31c  mov r14,0xf422
0ae320  mov r13,#0xc2ff
0ae324  sub r13,0xf428
0ae328  mov 0xf422,r13
0ae32c  mov r12,r13
0ae32e  movb RL6,#0x0
0ae330  mov r15,#0x0
0ae332  cmp r15,0xf428
0ae336  jmpr cc_NC,0x0ae34a
0ae338  LAB_0ae338: movb RL1,[r14+]
0ae33a  mov r13,r12
0ae33c  add r12,#0x1
0ae33e  movb [r13],RL1
0ae340  addb RL6,#0x1
0ae342  movbz r13,RL6
0ae344  cmp r13,0xf428
0ae348  jmpr cc_C,0x0ae338
0ae34a  LAB_0ae34a: mov r14,0xf422
0ae34e  mov r6,#0xc2fe
0ae352  mov 0xf422,r6
0ae356  mov r12,0xf424
0ae35a  mov r13,#0x1
0ae35c  mov 0xf428,r13
0ae360  cmp r14,0xf422
0ae364  jmpr cc_NC,0x0ae3b0
0ae366  LAB_0ae366: mov r13,#0x0
0ae368  LAB_0ae368: mov r15,r13
0ae36a  shl r15,#0x2
0ae36c  sub r15,r13
0ae36e  shl r15,#0x1
0ae370  movb RL6,[r15+#0x8b28]
0ae374  mov r1,r14
0ae376  cmpb RL6,[r1]
0ae378  jmpr cc_NE,0x0ae3a0
0ae37a  mov [-r0],r12
0ae37c  mov [-r0],r14
0ae37e  mov r4,[r15+#0x8b2a]
0ae382  mov r5,[r15+#0x8b2c]
0ae386  calls 0x0bfff8
0ae38a  movb RL6,RL4
0ae38c  mov r14,[r0+]
0ae38e  mov r12,[r0+]
0ae390  movbz r13,RL6
0ae392  add r12,r13
0ae394  movbz r6,RL6
0ae396  add 0xf428,r6
0ae39a  movb 0xf435,0xff1c
0ae39e  jmpr cc_UC,0x0ae3a8
0ae3a0  LAB_0ae3a0: add r13,#0x1
0ae3a2  cmp r13,#0x10
0ae3a6  jmpr cc_C,0x0ae368
0ae3a8  LAB_0ae3a8: add r14,#0x1
0ae3aa  cmp r14,0xf422
0ae3ae  jmpr cc_C,0x0ae366
0ae3b0  LAB_0ae3b0: movb RL6,0xf435
0ae3b4  cmpb RL6,#0x12
0ae3b8  jmpr cc_NE,0x0ae3bc
0ae3ba  bset 0xfd02.0x6
0ae3bc  LAB_0ae3bc: mov r6,0xf424
0ae3c0  mov 0xf422,r6
0ae3c4  jmpr cc_UC,0x0ae3c8
0ae3c6  LAB_0ae3c6: bset 0xfd02.0x6
0ae3c8  LAB_0ae3c8: mov r6,[r0+]
0ae3ca  rets
*/
