// kwp_svc_12_read_ff @ 0a12a2  (306 bytes)

/* KWP2000 $12 ReadFreezeFrameData handler (0x91866[2]): parses 16-bit DTC, validates via 0a32de,
   reads freeze-frame via 0af610 and builds positive response $52 at 0xC170 */

void kwp_svc_12_read_ff(void)

{
  undefined1 uVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  char cVar5;
  byte local_8 [2];
  undefined2 local_6;
  
  sVar2 = v_kwp_buf_ptr;
  if (*(char *)((uint3)(sVar2 + 2U & 0x3fff) + 0xf0000) == '\x04') {
    sVar3 = v_kwp_msg_len;
    if (sVar3 == 5) {
      if ((*(char *)((uint3)(sVar2 + 1U & 0x3fff) + 0xf0000) == '\0') ||
         (*(char *)((uint3)(sVar2 + 1U & 0x3fff) + 0xf0000) == -1)) {
        sVar2 = v_kwp_buf_ptr;
        kwp_memcpy_rev((short)&local_6 + 1,sVar2 + 3,2);
        sVar2 = v_kwp_buf_ptr;
        uVar1 = *(undefined1 *)((uint3)(sVar2 + 1U & 0x3fff) + 0xf0000);
        cVar5 = kwp_ff_dtc_lookup(local_6,0x83,local_8,0xc170);
        if (cVar5 == '\x01') {
          cVar5 = obd_ff_read_svc(1,2,uVar1,local_6,0x83,local_8,0xc170);
          if (cVar5 == '\x01') {
            uVar4 = v_kwp_flags;
            v_kwp_flags = uVar4 | 0x20;
            (&v_kwp_tx_buf)[local_8[0]] = 4;
            kwp_memcpy_rev(local_8[0] + 0xc172,&local_6,2);
            DAT_00c171 = 0;
            v_kwp_tx_buf = 0x52;
            v_kwp_tx_len = local_8[0] + 3;
          }
          else {
            v_kwp_nrc = 0x31;
          }
        }
        else {
          v_kwp_nrc = 0x31;
        }
      }
      else {
        v_kwp_nrc = 0x31;
      }
    }
    else {
      v_kwp_nrc = 0x12;
    }
  }
  else {
    sVar2 = v_kwp_buf_ptr;
    if (*(char *)((uint3)(sVar2 + 2U & 0x3fff) + 0xf0000) == '\0') {
      sVar2 = v_kwp_msg_len;
      if (sVar2 == 3) {
        v_kwp_nrc = 0x31;
      }
      else {
        v_kwp_nrc = 0x12;
      }
    }
    else {
      sVar2 = v_kwp_msg_len;
      if ((sVar2 == 5) || (sVar2 == 3)) {
        v_kwp_nrc = 0x31;
      }
      else {
        v_kwp_nrc = 0x12;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0a12a2  mov [-r0],r7
0a12a4  mov [-r0],r6
0a12a6  sub r0,#0x4
0a12a8  mov r4,0xc0f6
0a12ac  movb RL5,[r4+#0x2]
0a12b0  cmpb RL5,#0x4
0a12b2  jmpr cc_NE,0x0a1386
0a12b4  mov r5,0xc0fc
0a12b8  cmp r5,#0x5
0a12ba  jmpr cc_NE,0x0a137c
0a12bc  mov r1,r4
0a12be  add r1,#0x1
0a12c0  movb RL4,[r1]
0a12c2  cmpb RL4,#0x0
0a12c4  jmpr cc_EQ,0x0a12ce
0a12c6  movb RL4,[r1]
0a12c8  cmpb RL4,#0xff
0a12cc  jmpr cc_NE,0x0a1372
0a12ce  LAB_0a12ce: mov r12,#0x3
0a12d0  add r12,r0
0a12d2  mov r13,0xc0f6
0a12d6  add r13,#0x3
0a12d8  mov r14,#0x2
0a12da  calls 0x0a2960
0a12de  mov r4,0xc0f6
0a12e2  movb RL7,[r4+#0x1]
0a12e6  mov r12,[r0+#0x2]
0a12ea  mov r13,#0x83
0a12ee  mov r14,r0
0a12f0  mov r15,#0xc170
0a12f4  calls 0x0a32de
0a12f8  movb RL6,RL4
0a12fa  cmpb RL6,#0x1
0a12fc  jmpr cc_NE,0x0a1368
0a12fe  mov r4,#0xc170
0a1302  mov [-r0],r4
0a1304  mov r5,#0x2
0a1306  add r5,r0
0a1308  mov [-r0],r5
0a130a  mov r5,#0x83
0a130e  mov [-r0],r5
0a1310  mov r12,#0x1
0a1312  mov r13,#0x2
0a1314  movbz r14,RL7
0a1316  mov r15,[r0+#0x8]
0a131a  calls 0x0af610
0a131e  add r0,#0x6
0a1320  movb RL6,RL4
0a1322  cmpb RL6,#0x1
0a1324  jmpr cc_NE,0x0a135e
0a1326  bset 0xfd06.0x5
0a1328  movb RL4,#0x4
0a132a  movb RL5,[r0]
0a132c  movbz r5,RL5
0a132e  movb [r5+#0xc170],RL4
0a1332  mov r12,#0xc172
0a1336  movb RL4,[r0]
0a1338  movbz r4,RL4
0a133a  add r12,r4
0a133c  mov r13,#0x2
0a133e  add r13,r0
0a1340  mov r14,#0x2
0a1342  calls 0x0a2960
0a1346  movb 0xc171,0xff1c
0a134a  movb RL4,#0x52
0a134e  movb 0xc170,RL4
0a1352  movb RL5,[r0]
0a1354  movbz r4,RL5
0a1356  add r4,#0x3
0a1358  mov 0xc10e,r4
0a135c  jmpr cc_UC,0x0a13cc
0a135e  LAB_0a135e: movb RL4,#0x31
0a1362  movb 0xc061,RL4
0a1366  jmpr cc_UC,0x0a13cc
0a1368  LAB_0a1368: movb RL4,#0x31
0a136c  movb 0xc061,RL4
0a1370  jmpr cc_UC,0x0a13cc
0a1372  LAB_0a1372: movb RL4,#0x31
0a1376  movb 0xc061,RL4
0a137a  jmpr cc_UC,0x0a13cc
0a137c  LAB_0a137c: movb RL4,#0x12
0a1380  movb 0xc061,RL4
0a1384  jmpr cc_UC,0x0a13cc
0a1386  LAB_0a1386: mov r4,0xc0f6
0a138a  movb RL5,[r4+#0x2]
0a138e  cmpb RL5,#0x0
0a1390  jmpr cc_NE,0x0a13ae
0a1392  mov r5,0xc0fc
0a1396  cmp r5,#0x3
0a1398  jmpr cc_NE,0x0a13a4
0a139a  movb RL4,#0x31
0a139e  movb 0xc061,RL4
0a13a2  jmpr cc_UC,0x0a13cc
0a13a4  LAB_0a13a4: movb RL4,#0x12
0a13a8  movb 0xc061,RL4
0a13ac  jmpr cc_UC,0x0a13cc
0a13ae  LAB_0a13ae: mov r4,0xc0fc
0a13b2  cmp r4,#0x5
0a13b4  jmpr cc_EQ,0x0a13ba
0a13b6  cmp r4,#0x3
0a13b8  jmpr cc_NE,0x0a13c4
0a13ba  LAB_0a13ba: movb RL4,#0x31
0a13be  movb 0xc061,RL4
0a13c2  jmpr cc_UC,0x0a13cc
0a13c4  LAB_0a13c4: movb RL4,#0x12
0a13c8  movb 0xc061,RL4
0a13cc  LAB_0a13cc: add r0,#0x4
0a13ce  mov r6,[r0+]
0a13d0  mov r7,[r0+]
0a13d2  rets
*/
