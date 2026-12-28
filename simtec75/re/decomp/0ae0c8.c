// obd_svc_01 @ 0ae0c8  (226 bytes)

/* OBD service 01, live data (pointer 91a62). Takes 1 to 6 PIDs, asks 0cc570 for each and leaves out
   the unsupported ones; answers 7F 12 for a wrong length and 7F 31 when no PID was answered */

void obd_svc_01(void)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  ushort local_4;
  
  if ((v_diag_len < 2) || (7 < v_diag_len)) {
    v_diag_nrc = 0x12;
    DAT_00fd02 = DAT_00fd02 | 0x40;
  }
  else {
    local_4 = v_diag_req_ptr;
    v_diag_req_ptr = 0xc2ff - v_diag_len;
    bVar2 = 0;
    uVar3 = v_diag_req_ptr;
    if (v_diag_len != 0) {
      do {
        uVar1 = local_4 & 0x3fff;
        local_4 = local_4 + 1;
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = *(undefined1 *)((uint3)uVar1 + 0x70000)
        ;
        bVar2 = bVar2 + 1;
        uVar3 = uVar3 + 1;
      } while (bVar2 < v_diag_len);
    }
    uVar1 = v_diag_req_ptr;
    local_4 = v_diag_req_ptr;
    v_diag_req_ptr = 0xc2fe;
    v_diag_len = 1;
    v_diag_nrc = 0;
    uVar3 = DAT_00f424;
    if (uVar1 < 0xc2fe) {
      do {
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(local_4 & 0x3fff) + 0x70000);
        v_diag_len = v_diag_len + 1;
        uVar1 = local_4 & 0x3fff;
        local_4 = local_4 + 1;
        bVar2 = diag_pid_read(*(undefined1 *)((uint3)uVar1 + 0x70000),uVar3 + 1,0xf7,0);
        if (bVar2 == 0xfe) {
          v_diag_len = v_diag_len - 1;
        }
        else {
          v_diag_len = v_diag_len + bVar2;
          uVar3 = uVar3 + 1 + (ushort)bVar2;
        }
      } while (local_4 < v_diag_req_ptr);
    }
    if (v_diag_len < 3) {
      v_diag_nrc = 0x31;
      DAT_00fd02 = DAT_00fd02 | 0x40;
    }
    v_diag_req_ptr = DAT_00f424;
  }
  return;
}


/* ---- disassembly ----
0ae0c8  mov [-r0],r6
0ae0ca  sub r0,#0x2
0ae0cc  mov r12,0xf428
0ae0d0  cmp r12,#0x1
0ae0d2  jmpa cc_ULE,0x0ae19a
0ae0d6  cmp r12,#0x7
0ae0d8  jmpa cc_UGT,0x0ae19a
0ae0dc  mov r13,0xf422
0ae0e0  mov [r0],r13
0ae0e2  mov r14,#0xc2ff
0ae0e6  sub r14,0xf428
0ae0ea  mov 0xf422,r14
0ae0ee  mov r12,r14
0ae0f0  movb RL6,#0x0
0ae0f2  mov r13,#0x0
0ae0f4  cmp r13,0xf428
0ae0f8  jmpr cc_NC,0x0ae110
0ae0fa  LAB_0ae0fa: mov r13,[r0]
0ae0fc  movb RL1,[r13+]
0ae0fe  mov [r0],r13
0ae100  mov r14,r12
0ae102  add r12,#0x1
0ae104  movb [r14],RL1
0ae106  addb RL6,#0x1
0ae108  movbz r13,RL6
0ae10a  cmp r13,0xf428
0ae10e  jmpr cc_C,0x0ae0fa
0ae110  LAB_0ae110: mov r6,0xf422
0ae114  mov [r0],r6
0ae116  mov r12,#0xc2fe
0ae11a  mov 0xf422,r12
0ae11e  mov r12,0xf424
0ae122  mov r6,#0x1
0ae124  mov 0xf428,r6
0ae128  movb 0xf435,0xff1c
0ae12c  mov r13,[r0]
0ae12e  cmp r13,0xf422
0ae132  jmpr cc_NC,0x0ae17e
0ae134  LAB_0ae134: mov r6,[r0]
0ae136  mov r13,r12
0ae138  add r12,#0x1
0ae13a  movb [r13],[r6]
0ae13c  sub 0xf428,0xff1e
0ae140  mov [-r0],r12
0ae142  mov r13,[r0+#0x2]
0ae146  movb RL1,[r13+]
0ae148  mov [r0+#0x2],r13
0ae14c  movbz r12,RL1
0ae14e  mov r13,[r0]
0ae150  mov r14,#0xf7
0ae154  mov r15,#0x0
0ae156  calls 0x0cc570
0ae15a  movb RL6,RL4
0ae15c  mov r12,[r0+]
0ae15e  cmpb RL6,#0xfe
0ae162  jmpr cc_EQ,0x0ae170
0ae164  movbz r13,RL6
0ae166  add 0xf428,r13
0ae16a  movbz r6,RL6
0ae16c  add r12,r6
0ae16e  jmpr cc_UC,0x0ae176
0ae170  LAB_0ae170: add 0xf428,0xff1e
0ae174  sub r12,#0x1
0ae176  LAB_0ae176: mov r6,[r0]
0ae178  cmp r6,0xf422
0ae17c  jmpr cc_C,0x0ae134
0ae17e  LAB_0ae17e: mov r6,0xf428
0ae182  cmp r6,#0x2
0ae184  jmpr cc_UGT,0x0ae190
0ae186  movb RL1,#0x31
0ae18a  movb 0xf435,RL1
0ae18e  bset 0xfd02.0x6
0ae190  LAB_0ae190: mov r6,0xf424
0ae194  mov 0xf422,r6
0ae198  jmpr cc_UC,0x0ae1a4
0ae19a  LAB_0ae19a: movb RL6,#0x12
0ae19e  movb 0xf435,RL6
0ae1a2  bset 0xfd02.0x6
0ae1a4  LAB_0ae1a4: add r0,#0x2
0ae1a6  mov r6,[r0+]
0ae1a8  rets
*/
