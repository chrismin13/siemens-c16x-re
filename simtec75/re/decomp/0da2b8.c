// diag_svc_23_read_mem @ 0da2b8  (206 bytes)

/* GMLAN $23 ReadMemoryByAddress: exact 6-byte request (23 A2 A1 A0 S1 S0, S0=1..0xFB, S1 ignored);
   no security required for RAM 0x0C000-0x0CC80 and 0x0CCFC-0x0FFFF */

void diag_svc_23_read_mem(void)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined2 local_4;
  ushort local_2;
  
  uVar5 = DAT_00f424;
  uVar6 = v_diag_req_ptr;
  if (v_diag_len == 6) {
    v_diag23_len = *(byte *)((uint3)(v_diag_req_ptr + 4 & 0x3fff) + 0x70000);
    if ((v_diag23_len == 0) || (0xfb < v_diag23_len)) {
      v_diag_nrc = '1';
    }
    else {
      v_diag23_addr = v_diag_req_ptr;
      DAT_00e748 = 0xff;
      diag_mem_range_check();
      if (v_diag_nrc == '\0') {
        bVar2 = *(byte *)((uint3)(uVar6 & 0x3fff) + 0x70000);
        local_2 = (ushort)bVar2;
        *(byte *)((uint3)(uVar5 & 0x3fff) + 0x70000) = bVar2;
        uVar3 = *(undefined1 *)((uint3)(uVar6 + 1 & 0x3fff) + 0x70000);
        *(undefined1 *)((uint3)(uVar5 + 1 & 0x3fff) + 0x70000) = uVar3;
        uVar4 = *(undefined1 *)((uint3)(uVar6 + 2 & 0x3fff) + 0x70000);
        local_4 = CONCAT11(uVar3,uVar4);
        *(undefined1 *)((uint3)(uVar5 + 2 & 0x3fff) + 0x70000) = uVar4;
        v_diag_len = v_diag23_len + 4;
        uVar6 = uVar5 + 3;
        if (v_diag23_len != 0) {
          do {
            bVar1 = 0xfffe < local_4;
            *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0x70000) =
                 *(undefined1 *)((uint3)local_4 + (uint3)local_2 * 0x10000);
            v_diag23_len = v_diag23_len - 1;
            uVar6 = uVar6 + 1;
            local_4 = local_4 + 1;
            local_2 = local_2 + bVar1;
          } while (v_diag23_len != 0);
          v_diag23_len = 0;
        }
      }
      else if (v_diag_nrc == '\"') {
        v_diag_nrc = 'R';
      }
    }
  }
  else {
    v_diag_nrc = '\x12';
  }
  return;
}


/* ---- disassembly ----
0da2b8  sub r0,#0x4
0da2ba  mov r13,0xf422
0da2be  mov r12,0xf424
0da2c2  mov r14,0xf428
0da2c6  cmp r14,#0x6
0da2c8  jmpa cc_NE,0x0da37a
0da2cc  movb RL1,[r13+#0x4]
0da2d0  movb 0xe744,RL1
0da2d4  cmpb RL1,#0x0
0da2d6  jmpa cc_EQ,0x0da370
0da2da  cmpb RL1,#0xfb
0da2de  jmpa cc_UGT,0x0da370
0da2e2  mov 0xe746,r13
0da2e6  movb 0xe748,0xff1e
0da2ea  mov [-r0],r12
0da2ec  mov [-r0],r13
0da2ee  calls 0x0da386
0da2f2  mov r13,[r0+]
0da2f4  mov r12,[r0+]
0da2f6  movb RL1,0xf435
0da2fa  jmpr cc_NE,0x0da35c
0da2fc  movb RL2,#0x0
0da2fe  movb [r0+#0x3],RL2
0da302  movb RL3,[r13]
0da304  movb [r0+#0x2],RL3
0da308  mov r14,r12
0da30a  add r12,#0x1
0da30c  movb [r14],RL3
0da30e  movb RL1,[r13+#0x1]
0da312  movb [r0+#0x1],RL1
0da316  mov r14,r12
0da318  add r12,#0x1
0da31a  movb [r14],RL1
0da31c  movb RL1,[r13+#0x2]
0da320  movb [r0],RL1
0da322  mov r13,r12
0da324  add r12,#0x1
0da326  movb [r13],RL1
0da328  mov r13,[r0]
0da32a  mov r14,[r0+#0x2]
0da32e  movbz r15,0xe744
0da332  add r15,#0x4
0da334  mov 0xf428,r15
0da338  movb RL1,0xe744
0da33c  jmpr cc_EQ,0x0da382
0da33e  LAB_0da33e: mov r15,r13
0da340  mov r2,r14
0da342  add r13,#0x1
0da344  addc r14,#0x0
0da346  exts r2, #0x1
0da348  movb RL1,[r15]
0da34a  mov r15,r12
0da34c  add r12,#0x1
0da34e  movb [r15],RL1
0da350  addb 0xe744,0xff1e
0da354  movb RL1,0xe744
0da358  jmpr cc_NE,0x0da33e
0da35a  jmpr cc_UC,0x0da382
0da35c  LAB_0da35c: movb RL1,0xf435
0da360  cmpb RL1,#0x22
0da364  jmpr cc_NE,0x0da382
0da366  movb RL2,#0x52
0da36a  movb 0xf435,RL2
0da36e  jmpr cc_UC,0x0da382
0da370  LAB_0da370: movb RL1,#0x31
0da374  movb 0xf435,RL1
0da378  jmpr cc_UC,0x0da382
0da37a  LAB_0da37a: movb RL1,#0x12
0da37e  movb 0xf435,RL1
0da382  LAB_0da382: add r0,#0x4
0da384  rets
*/
