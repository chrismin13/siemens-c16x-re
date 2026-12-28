// obd_svc_03 @ 0ae294  (110 bytes)

/* OBD service 03, confirmed codes (pointer 91a72). Answers the number and the DTCs of all memory
   slots whose fault is confirmed (0xE24E bit 2); 7F 12 for a wrong length */

void obd_svc_03(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  
  if (v_diag_len == 1) {
    uVar5 = v_diag_req_ptr + 1;
    uVar4 = 0;
    bVar3 = 0;
    if (v_flt_count != 0) {
      do {
        uVar2 = uVar4 << 5;
        if (((&v_flt_id_state)[(uint3)(byte)(&v_flt_tab)[uVar2] * 2] & 4) != 0) {
          uVar1 = uVar5 + 1;
          *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = (&DAT_00d206)[uVar2];
          uVar5 = uVar5 + 2;
          *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = (&DAT_00d205)[uVar2];
          bVar3 = bVar3 + 1;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < v_flt_count);
    }
    *(byte *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000) = bVar3;
    v_diag_nrc = 0;
    v_diag_len = (ushort)bVar3 * 2 + 2;
    return;
  }
  v_diag_nrc = 0x12;
  return;
}


/* ---- disassembly ----
0ae294  mov r12,0xf428
0ae298  cmp r12,#0x1
0ae29a  jmpr cc_NE,0x0ae2f8
0ae29c  mov r13,0xf422
0ae2a0  add r13,#0x1
0ae2a2  mov r12,#0x0
0ae2a4  movb RL1,#0x0
0ae2a6  movbz r14,0xc81a
0ae2aa  cmp r14,#0x0
0ae2ac  jmpr cc_ULE,0x0ae2e2
0ae2ae  LAB_0ae2ae: mov r14,r12
0ae2b0  shl r14,#0x5
0ae2b2  movb RL2,[r14+#0xd1fa]
0ae2b6  movbz r15,RL2
0ae2b8  shl r15,#0x1
0ae2ba  movb RL2,[r15+#0xe24e]
0ae2be  jnb r2.0x2,0x0ae2d8
0ae2c2  movb RL2,[r14+#0xd206]
0ae2c6  mov r15,r13
0ae2c8  add r13,#0x1
0ae2ca  movb [r15],RL2
0ae2cc  movb RL2,[r14+#0xd205]
0ae2d0  mov r14,r13
0ae2d2  add r13,#0x1
0ae2d4  movb [r14],RL2
0ae2d6  addb RL1,#0x1
0ae2d8  LAB_0ae2d8: add r12,#0x1
0ae2da  movbz r14,0xc81a
0ae2de  cmp r12,r14
0ae2e0  jmpr cc_C,0x0ae2ae
0ae2e2  LAB_0ae2e2: mov r12,0xf422
0ae2e6  movb [r12],RL1
0ae2e8  movb 0xf435,0xff1c
0ae2ec  movbz r12,RL1
0ae2ee  shl r12,#0x1
0ae2f0  add r12,#0x2
0ae2f2  mov 0xf428,r12
0ae2f6  rets
0ae2f8  LAB_0ae2f8: movb RL1,#0x12
0ae2fc  movb 0xf435,RL1
0ae300  rets
*/
