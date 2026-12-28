// obd_svc_08 @ 0ae45e  (200 bytes)

/* WARNING: Removing unreachable block (ram,0x0ae500) */
/* SAE J1979 Mode $08 request control: 1-entry table at 0x90B8A (TID 0x00 -> 0x0D750C only, no
   actuator tests) (verified) */

void obd_svc_08(void)

{
  ushort uVar1;
  byte bVar2;
  char *pcVar3;
  ushort uVar4;
  
  v_diag_nrc = '\x12';
  if ((v_diag_len < 2) || (7 < v_diag_len)) {
    DAT_00fd02 = DAT_00fd02 | 0x40;
  }
  else {
    pcVar3 = (char *)(-0x3d01 - v_diag_len);
    bVar2 = 0;
    uVar4 = (ushort)v_diag_req_ptr;
    v_diag_req_ptr = pcVar3;
    if (v_diag_len != 0) {
      do {
        uVar1 = uVar4 & 0x3fff;
        uVar4 = uVar4 + 1;
        *(undefined1 *)((uint3)((ushort)pcVar3 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)uVar1 + 0x70000);
        bVar2 = bVar2 + 1;
        pcVar3 = pcVar3 + 1;
      } while (bVar2 < v_diag_len);
    }
    pcVar3 = v_diag_req_ptr;
    v_diag_req_ptr = (char *)0xc2fe;
    v_diag_len = 1;
    uVar4 = DAT_00f424;
    if (pcVar3 < (char *)0xc2fe) {
      do {
        if ((char)t_obd_m08_handler == *pcVar3) {
          bVar2 = sys_call_far_r4r5(uVar4);
          uVar4 = uVar4 + bVar2;
          v_diag_len = v_diag_len + bVar2;
          v_diag_nrc = '\0';
        }
        pcVar3 = pcVar3 + 1;
      } while (pcVar3 < v_diag_req_ptr);
    }
    if (v_diag_nrc == '\x12') {
      DAT_00fd02 = DAT_00fd02 | 0x40;
    }
    v_diag_req_ptr = (char *)DAT_00f424;
  }
  return;
}


/* ---- disassembly ----
0ae45e  mov [-r0],r6
0ae460  movb RL1,#0x12
0ae464  movb 0xf435,RL1
0ae468  mov r12,0xf428
0ae46c  cmp r12,#0x2
0ae46e  jmpa cc_C,0x0ae520
0ae472  cmp r12,#0x7
0ae474  jmpa cc_UGT,0x0ae520
0ae478  mov r14,0xf422
0ae47c  mov r13,#0xc2ff
0ae480  sub r13,0xf428
0ae484  mov 0xf422,r13
0ae488  mov r12,r13
0ae48a  movb RL6,#0x0
0ae48c  mov r15,#0x0
0ae48e  cmp r15,0xf428
0ae492  jmpr cc_NC,0x0ae4a6
0ae494  LAB_0ae494: movb RL1,[r14+]
0ae496  mov r13,r12
0ae498  add r12,#0x1
0ae49a  movb [r13],RL1
0ae49c  addb RL6,#0x1
0ae49e  movbz r13,RL6
0ae4a0  cmp r13,0xf428
0ae4a4  jmpr cc_C,0x0ae494
0ae4a6  LAB_0ae4a6: mov r14,0xf422
0ae4aa  mov r6,#0xc2fe
0ae4ae  mov 0xf422,r6
0ae4b2  mov r12,0xf424
0ae4b6  mov r13,#0x1
0ae4b8  mov 0xf428,r13
0ae4bc  cmp r14,0xf422
0ae4c0  jmpr cc_NC,0x0ae50a
0ae4c2  LAB_0ae4c2: mov r13,#0x0
0ae4c4  LAB_0ae4c4: mov r15,r13
0ae4c6  shl r15,#0x2
0ae4c8  sub r15,r13
0ae4ca  shl r15,#0x1
0ae4cc  movb RL6,[r15+#0x8b8a]
0ae4d0  mov r1,r14
0ae4d2  cmpb RL6,[r1]
0ae4d4  jmpr cc_NE,0x0ae4fc
0ae4d6  mov [-r0],r12
0ae4d8  mov [-r0],r14
0ae4da  mov r4,[r15+#0x8b8c]
0ae4de  mov r5,[r15+#0x8b8e]
0ae4e2  calls 0x0bfff8
0ae4e6  movb RL6,RL4
0ae4e8  mov r14,[r0+]
0ae4ea  mov r12,[r0+]
0ae4ec  movbz r13,RL6
0ae4ee  add r12,r13
0ae4f0  movbz r6,RL6
0ae4f2  add 0xf428,r6
0ae4f6  movb 0xf435,0xff1c
0ae4fa  jmpr cc_UC,0x0ae502
0ae4fc  LAB_0ae4fc: add r13,#0x1
0ae4fe  cmp r13,#0x1
0ae500  jmpr cc_C,0x0ae4c4
0ae502  LAB_0ae502: add r14,#0x1
0ae504  cmp r14,0xf422
0ae508  jmpr cc_C,0x0ae4c2
0ae50a  LAB_0ae50a: movb RL6,0xf435
0ae50e  cmpb RL6,#0x12
0ae512  jmpr cc_NE,0x0ae516
0ae514  bset 0xfd02.0x6
0ae516  LAB_0ae516: mov r6,0xf424
0ae51a  mov 0xf422,r6
0ae51e  jmpr cc_UC,0x0ae522
0ae520  LAB_0ae520: bset 0xfd02.0x6
0ae522  LAB_0ae522: mov r6,[r0+]
0ae524  rets
*/
