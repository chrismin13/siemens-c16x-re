// kwp_io_ctrl_exec @ 0a24b4  (396 bytes)

/* KWP $2F actuator test executor (table 0x917BC): unpacks 1..2 B control parameter via 0b23d8,
   invokes actuator driver 0ad386 (subfunc 0=return-to-ECU, 7=short-term adjust), emits $6F */

void kwp_io_ctrl_exec(byte param_1)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  char cVar7;
  ushort local_e;
  undefined1 local_c [2];
  
  Ram00c942 = 0;
  v_kwp_nrc = 0x22;
  bVar1 = *(byte *)((uint3)((ushort)param_1 * 10 + 0x57bf & 0x3fff) + 0xf0000);
  sVar3 = v_kwp_buf_ptr;
  kwp_memcpy_rev(bVar1 + 0xc941,sVar3 + 4,bVar1);
  bVar2 = *(byte *)((uint3)((ushort)param_1 * 10) + 0x917c0);
  cVar7 = *(char *)((uint3)((ushort)bVar2 * 10) + 0x92aaa);
  if (cVar7 == '\0') {
    bVar4 = DAT_00c942;
    local_e = (ushort)bVar4;
  }
  else if (cVar7 == '\x01') {
    bVar4 = DAT_00c942;
    local_e = (ushort)bVar4;
  }
  else if (cVar7 == '\x02') {
    local_e = Ram00c942;
  }
  else if (cVar7 == '\x03') {
    local_e = Ram00c942;
  }
  diag_pid_scale(local_e,local_c,bVar2);
  Ram00c942 = 0;
  cVar7 = DAT_00c173;
  if (cVar7 == '\0') {
    sVar3 = v_kwp_msg_len;
    if (sVar3 == 4) {
      uVar5 = Ram00c942;
      diag_io_ctrl_svc(1,*(undefined1 *)((uint3)((ushort)param_1 * 10) + 0x917be),uVar5);
      v_kwp_tx_len = 4;
      v_kwp_nrc = 0;
    }
    else {
      v_kwp_nrc = 0x12;
    }
  }
  else {
    if (cVar7 != '\a') {
      v_kwp_nrc = 0x31;
      return;
    }
    sVar3 = v_kwp_msg_len;
    if (*(byte *)((uint3)((ushort)param_1 * 10) + 0x917bf) + 4 == sVar3) {
      uVar5 = Ram00c942;
      cVar7 = diag_io_ctrl_svc(0,*(undefined1 *)((uint3)((ushort)param_1 * 10) + 0x917be),uVar5);
      if (cVar7 == '\x03') {
        v_kwp_tx_len = bVar1 + 4;
        v_kwp_nrc = 0;
      }
    }
    else {
      v_kwp_nrc = 0x12;
    }
  }
  cVar7 = v_kwp_nrc;
  if (cVar7 == '\0') {
    v_kwp_tx_buf = 0x6f;
    v_kwp_nrc = 0xff;
    uVar6 = v_kwp_flags;
    v_kwp_flags = uVar6 | 0x20;
  }
  return;
}


/* ---- disassembly ----
0a24b4  mov [-r0],r12
0a24b6  mov [-r0],r9
0a24b8  mov [-r0],r8
0a24ba  mov [-r0],r7
0a24bc  mov [-r0],r6
0a24be  sub r0,#0x4
0a24c0  mov 0xc942,0xff1c
0a24c4  movb RL4,#0x22
0a24c8  movb 0xc061,RL4
0a24cc  mov r4,#0x57bf
0a24d0  mov r5,r12
0a24d2  movbz r5,RL5
0a24d4  mov r2,r5
0a24d6  shl r2,#0x2
0a24d8  add r2,r5
0a24da  shl r2,#0x1
0a24dc  add r4,r2
0a24de  movb RL7,[r4]
0a24e0  mov r12,#0xc941
0a24e4  movbz r4,RL7
0a24e6  add r12,r4
0a24e8  mov r13,0xc0f6
0a24ec  add r13,#0x4
0a24ee  movbz r14,RL7
0a24f0  calls 0x0a2960
0a24f4  movb RL4,[r0+#0xc]
0a24f8  movbz r4,RL4
0a24fa  mov r5,r4
0a24fc  shl r5,#0x2
0a24fe  add r5,r4
0a2500  shl r5,#0x1
0a2502  movb RL4,[r5+#0x57c0]
0a2506  mov r9,r4
0a2508  mov r4,r9
0a250a  movbz r4,RL4
0a250c  mov r5,r4
0a250e  shl r5,#0x2
0a2510  add r5,r4
0a2512  shl r5,#0x1
0a2514  movb RL6,[r5+#0x6aaa]
0a2518  cmpb RL6,#0x0
0a251a  jmpr cc_NE,0x0a2524
0a251c  movb RL4,0xc942
0a2520  movb [r0],RL4
0a2522  jmpr cc_UC,0x0a254a
0a2524  LAB_0a2524: movbz r4,RL6
0a2526  cmp r4,#0x1
0a2528  jmpr cc_NE,0x0a2532
0a252a  movb RL4,0xc942
0a252e  movb [r0],RL4
0a2530  jmpr cc_UC,0x0a254a
0a2532  LAB_0a2532: cmpb RL6,#0x2
0a2534  jmpr cc_NE,0x0a253e
0a2536  mov r4,0xc942
0a253a  mov [r0],r4
0a253c  jmpr cc_UC,0x0a254a
0a253e  LAB_0a253e: movbz r4,RL6
0a2540  cmp r4,#0x3
0a2542  jmpr cc_NE,0x0a254a
0a2544  mov r4,0xc942
0a2548  mov [r0],r4
0a254a  LAB_0a254a: mov r4,#0x0
0a254c  mov [r0+#0x2],r4
0a2550  mov r4,r9
0a2552  movbz r4,RL4
0a2554  mov [-r0],r4
0a2556  mov r4,#0x4
0a2558  add r4,r0
0a255a  mov [-r0],r4
0a255c  mov r4,[r0+#0x4]
0a2560  mov [-r0],r4
0a2562  calls 0x0b23d8
0a2566  add r0,#0x6
0a2568  mov r4,[r0+#0x2]
0a256c  mov 0xc942,r4
0a2570  movb RL4,0xc173
0a2574  cmpb RL4,#0x0
0a2576  jmpr cc_EQ,0x0a257e
0a2578  cmpb RL4,#0x7
0a257a  jmpr cc_EQ,0x0a2590
0a257c  jmpr cc_UC,0x0a25ea
0a257e  LAB_0a257e: mov r4,0xc0fc
0a2582  cmp r4,#0x4
0a2584  jmpr cc_EQ,0x0a25f4
0a2586  movb RL4,#0x12
0a258a  movb 0xc061,RL4
0a258e  jmpr cc_UC,0x0a261c
0a2590  LAB_0a2590: movb RL4,[r0+#0xc]
0a2594  movbz r4,RL4
0a2596  mov r5,r4
0a2598  shl r5,#0x2
0a259a  add r5,r4
0a259c  shl r5,#0x1
0a259e  movb RL4,[r5+#0x57bf]
0a25a2  movbz r4,RL4
0a25a4  add r4,#0x4
0a25a6  cmp r4,0xc0fc
0a25aa  jmpr cc_NE,0x0a25e0
0a25ac  mov r12,#0x0
0a25ae  movb RL4,[r0+#0xc]
0a25b2  movbz r4,RL4
0a25b4  mov r5,r4
0a25b6  shl r5,#0x2
0a25b8  add r5,r4
0a25ba  shl r5,#0x1
0a25bc  movb RL4,[r5+#0x57be]
0a25c0  movbz r13,RL4
0a25c2  mov r14,0xc942
0a25c6  calls 0x0ad386
0a25ca  mov r8,r4
0a25cc  mov r4,r8
0a25ce  cmpb RL4,#0x3
0a25d0  jmpr cc_NE,0x0a261c
0a25d2  movbz r4,RL7
0a25d4  add r4,#0x4
0a25d6  mov 0xc10e,r4
0a25da  movb 0xc061,0xff1c
0a25de  jmpr cc_UC,0x0a261c
0a25e0  LAB_0a25e0: movb RL4,#0x12
0a25e4  movb 0xc061,RL4
0a25e8  jmpr cc_UC,0x0a261c
0a25ea  LAB_0a25ea: movb RL4,#0x31
0a25ee  movb 0xc061,RL4
0a25f2  jmpr cc_UC,0x0a2632
0a25f4  LAB_0a25f4: mov r12,#0x1
0a25f6  movb RL4,[r0+#0xc]
0a25fa  movbz r4,RL4
0a25fc  mov r5,r4
0a25fe  shl r5,#0x2
0a2600  add r5,r4
0a2602  shl r5,#0x1
0a2604  movb RL4,[r5+#0x57be]
0a2608  movbz r13,RL4
0a260a  mov r14,0xc942
0a260e  calls 0x0ad386
0a2612  mov r4,#0x4
0a2614  mov 0xc10e,r4
0a2618  movb 0xc061,0xff1c
0a261c  LAB_0a261c: movb RL4,0xc061
0a2620  cmpb RL4,#0x0
0a2622  jmpr cc_NE,0x0a2632
0a2624  movb RL5,#0x6f
0a2628  movb 0xc170,RL5
0a262c  movb 0xc061,0xff1e
0a2630  bset 0xfd06.0x5
0a2632  LAB_0a2632: add r0,#0x4
0a2634  mov r6,[r0+]
0a2636  mov r7,[r0+]
0a2638  mov r8,[r0+]
0a263a  mov r9,[r0+]
0a263c  add r0,#0x2
0a263e  rets
*/
