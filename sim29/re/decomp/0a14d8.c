// kwp_svc_21_read_lid @ 0a14d8  (162 bytes)

/* KWP2000 $21 ReadDataByLocalIdentifier handler (0x91866[5]): scans 14-entry LID table 0x913B8
   (0x90..0x9D), checks session/security masks, invokes far handler & returns $61 */

void kwp_svc_21_read_lid(void)

{
  char cVar1;
  ushort uVar2;
  byte bVar3;
  char cVar4;
  short sVar5;
  ushort uVar6;
  byte bVar7;
  
  sVar5 = v_kwp_buf_ptr;
  cVar1 = *(char *)((uint3)(sVar5 + 1U & 0x3fff) + 0xf0000);
  bVar7 = 0;
  v_kwp_nrc = 0x31;
  do {
    uVar2 = (ushort)bVar7 * 10;
    if (cVar1 == *(char *)((uint3)uVar2 + 0x913b8)) {
      uVar6 = v_kwp_session_mask;
      if ((*(ushort *)((uint3)uVar2 + 0x913ba) & uVar6) == 0) {
        v_kwp_nrc = 0x22;
      }
      else {
        bVar3 = v_kwp_sec_mask;
        if ((*(byte *)((uint3)uVar2 + 0x913bc) & bVar3) == 0) {
          v_kwp_nrc = 0x33;
        }
        else {
          v_kwp_nrc = 0xff;
          sys_call_far_r4r5();
        }
      }
    }
    else {
      bVar7 = bVar7 + 1;
    }
  } while ((bVar7 < 0xe) && (cVar4 = v_kwp_nrc, cVar4 == '1'));
  cVar1 = v_kwp_nrc;
  if (cVar1 == -1) {
    v_kwp_tx_buf = 0x61;
    sVar5 = v_kwp_buf_ptr;
    DAT_00c171 = *(undefined1 *)((uint3)(sVar5 + 1U & 0x3fff) + 0xf0000);
    uVar2 = v_kwp_flags;
    v_kwp_flags = uVar2 | 0x20;
  }
  return;
}


/* ---- disassembly ----
0a14d8  mov [-r0],r7
0a14da  mov [-r0],r6
0a14dc  mov r4,0xc0f6
0a14e0  movb RL7,[r4+#0x1]
0a14e4  movb RL6,#0x0
0a14e6  movb RL4,#0x31
0a14ea  movb 0xc061,RL4
0a14ee  LAB_0a14ee: movbz r4,RL6
0a14f0  mov r1,r4
0a14f2  shl r1,#0x2
0a14f4  add r1,r4
0a14f6  shl r1,#0x1
0a14f8  movb RL4,[r1+#0x53b8]
0a14fc  cmpb RL7,RL4
0a14fe  jmpr cc_NE,0x0a1542
0a1500  mov r4,[r1+#0x53ba]
0a1504  and r4,0xc108
0a1508  cmp r4,#0x0
0a150a  jmpr cc_EQ,0x0a1538
0a150c  movb RL4,[r1+#0x53bc]
0a1510  movbz r4,RL4
0a1512  movbz r5,0xc05c
0a1516  and r4,r5
0a1518  cmp r4,#0x0
0a151a  jmpr cc_EQ,0x0a152e
0a151c  movb 0xc061,0xff1e
0a1520  mov r4,[r1+#0x53be]
0a1524  mov r5,[r1+#0x53c0]
0a1528  calls 0x0df536
0a152c  jmpr cc_UC,0x0a1544
0a152e  LAB_0a152e: movb RL4,#0x33
0a1532  movb 0xc061,RL4
0a1536  jmpr cc_UC,0x0a1544
0a1538  LAB_0a1538: movb RL4,#0x22
0a153c  movb 0xc061,RL4
0a1540  jmpr cc_UC,0x0a1544
0a1542  LAB_0a1542: addb RL6,#0x1
0a1544  LAB_0a1544: cmpb RL6,#0xe
0a1548  jmpr cc_NC,0x0a1554
0a154a  movb RL4,0xc061
0a154e  cmpb RL4,#0x31
0a1552  jmpr cc_EQ,0x0a14ee
0a1554  LAB_0a1554: movb RL4,0xc061
0a1558  cmpb RL4,#0xff
0a155c  jmpr cc_NE,0x0a1574
0a155e  movb RL5,#0x61
0a1562  movb 0xc170,RL5
0a1566  mov r4,0xc0f6
0a156a  movb RL3,[r4+#0x1]
0a156e  movb 0xc171,RL3
0a1572  bset 0xfd06.0x5
0a1574  LAB_0a1574: mov r6,[r0+]
0a1576  mov r7,[r0+]
0a1578  rets
*/
