// obd_svc_02 @ 0ae1aa  (234 bytes)

/* OBD service 02, freeze frame (pointer 91a6a). Takes pairs of PID and frame number; only frame 0
   exists. Values come from 0cc570 with its freeze-frame argument set to 1 */

void obd_svc_02(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  
  if ((v_diag_len < 2) || (7 < v_diag_len)) {
    v_diag_nrc = '\x12';
    DAT_00fd02 = DAT_00fd02 | 0x40;
  }
  else {
    uVar3 = 0xc2ff - v_diag_len;
    bVar2 = 0;
    uVar5 = v_diag_req_ptr;
    v_diag_req_ptr = uVar3;
    if (v_diag_len != 0) {
      do {
        uVar4 = uVar5 & 0x3fff;
        uVar5 = uVar5 + 1;
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = *(undefined1 *)((uint3)uVar4 + 0x70000)
        ;
        bVar2 = bVar2 + 1;
        uVar3 = uVar3 + 1;
      } while (bVar2 < v_diag_len);
    }
    uVar5 = v_diag_req_ptr;
    v_diag_req_ptr = 0xc2fe;
    v_diag_len = 1;
    v_diag_nrc = '\0';
    uVar3 = DAT_00f424;
    if (uVar5 < 0xc2fe) {
      do {
        uVar4 = uVar5 + 1;
        uVar1 = *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000);
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = uVar1;
        v_diag_len = v_diag_len + 1;
        *(undefined1 *)((uint3)(uVar3 + 1 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000);
        v_diag_len = v_diag_len + 1;
        uVar5 = uVar5 + 2;
        if ((*(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) == '\0') &&
           (bVar2 = diag_pid_read(uVar1,uVar3 + 2,0xf7,1,uVar1), bVar2 != 0xfe)) {
          v_diag_len = v_diag_len + bVar2;
          uVar3 = uVar3 + 2 + (ushort)bVar2;
        }
        else {
          v_diag_len = v_diag_len - 2;
        }
      } while ((uVar5 < v_diag_req_ptr) && (v_diag_nrc == '\0'));
    }
    if (v_diag_len < 3) {
      v_diag_nrc = '1';
      DAT_00fd02 = DAT_00fd02 | 0x40;
    }
    v_diag_req_ptr = DAT_00f424;
  }
  return;
}


/* ---- disassembly ----
0ae1aa  mov [-r0],r6
0ae1ac  mov r12,0xf428
0ae1b0  cmp r12,#0x1
0ae1b2  jmpa cc_ULE,0x0ae286
0ae1b6  cmp r12,#0x7
0ae1b8  jmpa cc_UGT,0x0ae286
0ae1bc  mov r13,0xf422
0ae1c0  mov r14,#0xc2ff
0ae1c4  sub r14,0xf428
0ae1c8  mov 0xf422,r14
0ae1cc  mov r12,r14
0ae1ce  movb RL6,#0x0
0ae1d0  mov r15,#0x0
0ae1d2  cmp r15,0xf428
0ae1d6  jmpr cc_NC,0x0ae1ea
0ae1d8  LAB_0ae1d8: movb RL1,[r13+]
0ae1da  mov r14,r12
0ae1dc  add r12,#0x1
0ae1de  movb [r14],RL1
0ae1e0  addb RL6,#0x1
0ae1e2  movbz r14,RL6
0ae1e4  cmp r14,0xf428
0ae1e8  jmpr cc_C,0x0ae1d8
0ae1ea  LAB_0ae1ea: mov r13,0xf422
0ae1ee  mov r6,#0xc2fe
0ae1f2  mov 0xf422,r6
0ae1f6  mov r12,0xf424
0ae1fa  mov r14,#0x1
0ae1fc  mov 0xf428,r14
0ae200  movb 0xf435,0xff1c
0ae204  cmp r13,0xf422
0ae208  jmpr cc_NC,0x0ae26a
0ae20a  LAB_0ae20a: movb RL6,[r13+]
0ae20c  movb RL1,RL6
0ae20e  mov r6,r12
0ae210  add r12,#0x1
0ae212  movb [r6],RL1
0ae214  sub 0xf428,0xff1e
0ae218  mov r6,r12
0ae21a  add r12,#0x1
0ae21c  movb [r6],[r13]
0ae21e  sub 0xf428,0xff1e
0ae222  movb RL6,[r13+]
0ae224  jmpr cc_NE,0x0ae256
0ae226  mov [-r0],r1
0ae228  mov [-r0],r12
0ae22a  mov [-r0],r13
0ae22c  movbz r12,RL1
0ae22e  mov r13,[r0+#0x2]
0ae232  mov r14,#0xf7
0ae236  mov r15,#0x1
0ae238  calls 0x0cc570
0ae23c  movb RL6,RL4
0ae23e  mov r13,[r0+]
0ae240  mov r12,[r0+]
0ae242  add r0,#0x2
0ae244  cmpb RL6,#0xfe
0ae248  jmpr cc_EQ,0x0ae256
0ae24a  movbz r14,RL6
0ae24c  add 0xf428,r14
0ae250  movbz r6,RL6
0ae252  add r12,r6
0ae254  jmpr cc_UC,0x0ae25e
0ae256  LAB_0ae256: mov r6,#0x2
0ae258  sub 0xf428,r6
0ae25c  sub r12,#0x2
0ae25e  LAB_0ae25e: cmp r13,0xf422
0ae262  jmpr cc_NC,0x0ae26a
0ae264  movb RL6,0xf435
0ae268  jmpr cc_EQ,0x0ae20a
0ae26a  LAB_0ae26a: mov r6,0xf428
0ae26e  cmp r6,#0x2
0ae270  jmpr cc_UGT,0x0ae27c
0ae272  movb RL1,#0x31
0ae276  movb 0xf435,RL1
0ae27a  bset 0xfd02.0x6
0ae27c  LAB_0ae27c: mov r6,0xf424
0ae280  mov 0xf422,r6
0ae284  jmpr cc_UC,0x0ae290
0ae286  LAB_0ae286: movb RL6,#0x12
0ae28a  movb 0xf435,RL6
0ae28e  bset 0xfd02.0x6
0ae290  LAB_0ae290: mov r6,[r0+]
0ae292  rets
*/
