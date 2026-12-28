// obd_svc_09 @ 0ae526  (204 bytes)

/* SAE J1979 Mode $09 vehicle info: dispatches 4-entry InfoType table at 0x90B92 (00/02/04/06 ->
   VIN/CALID/CVN) (verified) */

void obd_svc_09(void)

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
    bVar1 = 1;
    uVar4 = DAT_00f424;
    if (pcVar2 < (char *)0xc2fe) {
      do {
        uVar3 = 0;
        do {
          if (*(char *)((uint3)(uVar3 * 6) + 0x90b92) == *pcVar2) {
            sys_call_far_r4r5(uVar4);
            bVar1 = (bVar1 + (char)v_diag_len) - 1;
            uVar4 = (uVar4 - 1) + v_diag_len;
            v_diag_nrc = '\0';
            break;
          }
          uVar3 = uVar3 + 1;
        } while (uVar3 < 4);
        pcVar2 = pcVar2 + 1;
      } while (pcVar2 < v_diag_req_ptr);
    }
    if (v_diag_nrc == '\x12') {
      DAT_00fd02 = DAT_00fd02 | 0x40;
    }
    else {
      v_diag_len = (ushort)bVar1;
    }
    v_diag_req_ptr = (char *)DAT_00f424;
  }
  return;
}


/* ---- disassembly ----
0ae526  mov [-r0],r6
0ae528  movb RL1,#0x12
0ae52c  movb 0xf435,RL1
0ae530  mov r12,0xf428
0ae534  cmp r12,#0x2
0ae536  jmpa cc_C,0x0ae5ec
0ae53a  cmp r12,#0x7
0ae53c  jmpa cc_UGT,0x0ae5ec
0ae540  mov r14,0xf422
0ae544  mov r13,#0xc2ff
0ae548  sub r13,0xf428
0ae54c  mov 0xf422,r13
0ae550  mov r12,r13
0ae552  movb RL6,#0x0
0ae554  mov r15,#0x0
0ae556  cmp r15,0xf428
0ae55a  jmpr cc_NC,0x0ae56e
0ae55c  LAB_0ae55c: movb RL1,[r14+]
0ae55e  mov r13,r12
0ae560  add r12,#0x1
0ae562  movb [r13],RL1
0ae564  addb RL6,#0x1
0ae566  movbz r13,RL6
0ae568  cmp r13,0xf428
0ae56c  jmpr cc_C,0x0ae55c
0ae56e  LAB_0ae56e: mov r14,0xf422
0ae572  mov r6,#0xc2fe
0ae576  mov 0xf422,r6
0ae57a  mov r12,0xf424
0ae57e  movb RL6,#0x1
0ae580  cmp r14,0xf422
0ae584  jmpr cc_NC,0x0ae5ce
0ae586  LAB_0ae586: mov r13,#0x0
0ae588  LAB_0ae588: mov r15,r13
0ae58a  shl r15,#0x2
0ae58c  sub r15,r13
0ae58e  shl r15,#0x1
0ae590  movb RL1,[r15+#0x8b92]
0ae594  mov r2,r14
0ae596  cmpb RL1,[r2]
0ae598  jmpr cc_NE,0x0ae5c0
0ae59a  mov [-r0],r12
0ae59c  mov [-r0],r14
0ae59e  mov r4,[r15+#0x8b94]
0ae5a2  mov r5,[r15+#0x8b96]
0ae5a6  calls 0x0bfff8
0ae5aa  mov r14,[r0+]
0ae5ac  mov r12,[r0+]
0ae5ae  addb RL6,0xf428
0ae5b2  subb RL6,#0x1
0ae5b4  sub r12,#0x1
0ae5b6  add r12,0xf428
0ae5ba  movb 0xf435,0xff1c
0ae5be  jmpr cc_UC,0x0ae5c6
0ae5c0  LAB_0ae5c0: add r13,#0x1
0ae5c2  cmp r13,#0x4
0ae5c4  jmpr cc_C,0x0ae588
0ae5c6  LAB_0ae5c6: add r14,#0x1
0ae5c8  cmp r14,0xf422
0ae5cc  jmpr cc_C,0x0ae586
0ae5ce  LAB_0ae5ce: movb RL1,0xf435
0ae5d2  cmpb RL1,#0x12
0ae5d6  jmpr cc_NE,0x0ae5dc
0ae5d8  bset 0xfd02.0x6
0ae5da  jmpr cc_UC,0x0ae5e2
0ae5dc  LAB_0ae5dc: movbz r6,RL6
0ae5de  mov 0xf428,r6
0ae5e2  LAB_0ae5e2: mov r6,0xf424
0ae5e6  mov 0xf422,r6
0ae5ea  jmpr cc_UC,0x0ae5ee
0ae5ec  LAB_0ae5ec: bset 0xfd02.0x6
0ae5ee  LAB_0ae5ee: mov r6,[r0+]
0ae5f0  rets
*/
