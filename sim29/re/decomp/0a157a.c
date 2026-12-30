// kwp_svc_22_read_did @ 0a157a  (444 bytes)

/* KWP2000 $22 ReadDataByCommonIdentifier handler (0x91866[6]): scans 111-entry DID table 0x91444
   (SCALE via 0b23d8/0x92AAA, FUNC far call, or MEM far copy 0df57c), returns $62 */

void kwp_svc_22_read_did(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  byte bVar5;
  byte bVar6;
  ushort uVar7;
  undefined4 uVar8;
  undefined2 local_12;
  ushort local_e;
  undefined1 local_c [4];
  
  sVar3 = v_kwp_buf_ptr;
  kwp_memcpy_rev((short)&local_12 + 1,sVar3 + 1,2);
  bVar6 = 0;
  uVar7 = 0x5444;
  v_kwp_nrc = 0xfe;
  do {
    if (*(short *)((uint3)(uVar7 & 0x3fff) + 0xf0000) == local_12) {
      bVar5 = *(byte *)((uint3)(uVar7 + 3 & 0x3fff) + 0xf0000);
      if ((*(byte *)((uint3)(uVar7 + 2 & 0x3fff) + 0xf0000) & 0x80) == 0x80) {
        bVar2 = *(byte *)((uint3)(uVar7 + 2 & 0x3fff) + 0xf0000) & 0x3f;
        cVar1 = *(char *)((uint3)((ushort)bVar2 * 10) + 0x92aaa);
        if (cVar1 == '\0') {
          local_e = (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(uVar7 + 4 & 0x3fff) + 0xf0000) &
                                             0x3fff) + 0xf0000);
        }
        else if (cVar1 == '\x01') {
          local_e = (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(uVar7 + 4 & 0x3fff) + 0xf0000) &
                                             0x3fff) + 0xf0000);
        }
        else if (cVar1 == '\x02') {
          local_e = *(ushort *)
                     ((uint3)(*(ushort *)((uint3)(uVar7 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000
                     );
        }
        else if (cVar1 == '\x03') {
          local_e = *(ushort *)
                     ((uint3)(*(ushort *)((uint3)(uVar7 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000
                     );
        }
        diag_pid_scale(local_e,local_c,bVar2);
        local_12 = 0;
      }
      else if ((*(byte *)((uint3)(uVar7 + 2 & 0x3fff) + 0xf0000) & 0x40) == 0x40) {
        local_12 = sys_call_far_r4r5();
      }
      else {
        lib_rt_memcpy_huge_to_near
                  (&local_12,*(undefined2 *)((uint3)(uVar7 + 4 & 0x3fff) + 0xf0000),
                   *(undefined2 *)((uint3)(uVar7 + 6 & 0x3fff) + 0xf0000),bVar5 & 0x7f);
      }
      cVar1 = v_kwp_nrc;
      if (cVar1 != '\"') {
        v_kwp_tx_buf = 0x62;
        sVar3 = v_kwp_buf_ptr;
        lib_memcpy_near(0xc171,sVar3 + 1,2);
        if ((bVar5 & 0x80) == 0) {
          kwp_memcpy_rev(bVar5 + 0xc172,&local_12,bVar5);
        }
        else {
          bVar5 = bVar5 & 0x7f;
          uVar8 = lib_rt_near_to_huge_ptr(0xc173);
          lib_rt_memcpy_huge_to_near((short)uVar8,(short)((uint)uVar8 >> 0x10),bVar5);
        }
        v_kwp_tx_len = bVar5 + 3;
        v_kwp_nrc = 0xff;
        uVar4 = v_kwp_flags;
        v_kwp_flags = uVar4 | 0x20;
      }
    }
    else {
      bVar6 = bVar6 + 1;
      uVar7 = uVar7 + 8;
    }
  } while ((bVar6 < 0x6f) && (cVar1 = v_kwp_nrc, cVar1 == -2));
  cVar1 = v_kwp_nrc;
  if (cVar1 == -2) {
    v_kwp_nrc = 0x31;
  }
  return;
}


/* ---- disassembly ----
0a157a  mov [-r0],r9
0a157c  mov [-r0],r8
0a157e  mov [-r0],r7
0a1580  mov [-r0],r6
0a1582  sub r0,#0xa
0a1586  mov r12,#0x1
0a1588  add r12,r0
0a158a  mov r13,0xc0f6
0a158e  add r13,#0x1
0a1590  mov r14,#0x2
0a1592  calls 0x0a2960
0a1596  mov r8,#0x0
0a1598  mov r9,#0x5444
0a159c  movb RL4,#0xfe
0a15a0  movb 0xc061,RL4
0a15a4  LAB_0a15a4: mov r4,[r0]
0a15a6  mov r5,[r9]
0a15a8  cmp r5,r4
0a15aa  jmpa cc_NE,0x0a16f6
0a15ae  movb RL6,[r9+#0x3]
0a15b2  mov r5,r9
0a15b4  add r5,#0x2
0a15b6  movb RL4,[r5]
0a15b8  movbz r4,RL4
0a15ba  and r4,#0x80
0a15be  cmp r4,#0x80
0a15c2  jmpr cc_NE,0x0a1658
0a15c4  movb RL4,[r9+#0x2]
0a15c8  andb RL4,#0x3f
0a15cc  movb [r0+#0x8],RL4
0a15d0  movbz r4,RL4
0a15d2  mov r5,r4
0a15d4  shl r5,#0x2
0a15d6  add r5,r4
0a15d8  shl r5,#0x1
0a15da  movb RL7,[r5+#0x6aaa]
0a15de  cmpb RL7,#0x0
0a15e0  jmpr cc_NE,0x0a15f2
0a15e2  mov r4,[r9+#0x4]
0a15e6  mov r5,[r9+#0x6]
0a15ea  movb RL5,[r4]
0a15ec  movb [r0+#0x4],RL5
0a15f0  jmpr cc_UC,0x0a1630
0a15f2  LAB_0a15f2: movbz r4,RL7
0a15f4  cmp r4,#0x1
0a15f6  jmpr cc_NE,0x0a1608
0a15f8  mov r4,[r9+#0x4]
0a15fc  mov r5,[r9+#0x6]
0a1600  movb RL5,[r4]
0a1602  movb [r0+#0x4],RL5
0a1606  jmpr cc_UC,0x0a1630
0a1608  LAB_0a1608: cmpb RL7,#0x2
0a160a  jmpr cc_NE,0x0a161c
0a160c  mov r4,[r9+#0x4]
0a1610  mov r5,[r9+#0x6]
0a1614  mov r5,[r4]
0a1616  mov [r0+#0x4],r5
0a161a  jmpr cc_UC,0x0a1630
0a161c  LAB_0a161c: movbz r4,RL7
0a161e  cmp r4,#0x3
0a1620  jmpr cc_NE,0x0a1630
0a1622  mov r4,[r9+#0x4]
0a1626  mov r5,[r9+#0x6]
0a162a  mov r5,[r4]
0a162c  mov [r0+#0x4],r5
0a1630  LAB_0a1630: mov r4,#0x0
0a1632  mov [r0+#0x6],r4
0a1636  movb RL4,[r0+#0x8]
0a163a  movbz r4,RL4
0a163c  mov [-r0],r4
0a163e  mov r4,#0x8
0a1640  add r4,r0
0a1642  mov [-r0],r4
0a1644  mov r4,[r0+#0x8]
0a1648  mov [-r0],r4
0a164a  calls 0x0b23d8
0a164e  add r0,#0x6
0a1650  mov r4,[r0+#0x6]
0a1654  mov [r0],r4
0a1656  jmpr cc_UC,0x0a1690
0a1658  LAB_0a1658: movb RL4,[r9+#0x2]
0a165c  movbz r4,RL4
0a165e  and r4,#0x40
0a1662  cmp r4,#0x40
0a1666  jmpr cc_NE,0x0a167c
0a1668  mov r4,[r9+#0x4]
0a166c  mov r5,[r9+#0x6]
0a1670  calls 0x0df536
0a1674  mov [r0],r4
0a1676  mov [r0+#0x2],r5
0a167a  jmpr cc_UC,0x0a1690
0a167c  LAB_0a167c: mov r12,r0
0a167e  mov r13,[r9+#0x4]
0a1682  mov r14,[r9+#0x6]
0a1686  movbz r15,RL6
0a1688  and r15,#0x7f
0a168c  calls 0x0df57c
0a1690  LAB_0a1690: movb RL4,0xc061
0a1694  cmpb RL4,#0x22
0a1698  jmpr cc_EQ,0x0a1700
0a169a  movb RL5,#0x62
0a169e  movb 0xc170,RL5
0a16a2  mov r12,#0xc171
0a16a6  mov r13,0xc0f6
0a16aa  add r13,#0x1
0a16ac  mov r14,#0x2
0a16ae  calls 0x0df442
0a16b2  movbz r4,RL6
0a16b4  and r4,#0x80
0a16b8  cmp r4,#0x0
0a16ba  jmpr cc_EQ,0x0a16d6
0a16bc  andb RL6,#0x7f
0a16c0  mov r12,#0xc173
0a16c4  mov r4,r0
0a16c6  calls 0x0df5d4
0a16ca  mov r13,r4
0a16cc  mov r14,r5
0a16ce  movbz r15,RL6
0a16d0  calls 0x0df57c
0a16d4  jmpr cc_UC,0x0a16e6
0a16d6  LAB_0a16d6: mov r12,#0xc172
0a16da  movbz r4,RL6
0a16dc  add r12,r4
0a16de  mov r13,r0
0a16e0  movbz r14,RL6
0a16e2  calls 0x0a2960
0a16e6  LAB_0a16e6: movbz r4,RL6
0a16e8  add r4,#0x3
0a16ea  mov 0xc10e,r4
0a16ee  movb 0xc061,0xff1e
0a16f2  bset 0xfd06.0x5
0a16f4  jmpr cc_UC,0x0a1700
0a16f6  LAB_0a16f6: mov r4,r8
0a16f8  addb RL4,#0x1
0a16fa  mov r8,r4
0a16fc  add r9,#0x8
0a1700  LAB_0a1700: mov r4,r8
0a1702  movbz r4,RL4
0a1704  cmp r4,#0x6f
0a1708  jmpr cc_NC,0x0a1716
0a170a  movb RL4,0xc061
0a170e  cmpb RL4,#0xfe
0a1712  jmpa cc_EQ,0x0a15a4
0a1716  LAB_0a1716: movb RL4,0xc061
0a171a  cmpb RL4,#0xfe
0a171e  jmpr cc_NE,0x0a1728
0a1720  movb RL5,#0x31
0a1724  movb 0xc061,RL5
0a1728  LAB_0a1728: add r0,#0xa
0a172c  mov r6,[r0+]
0a172e  mov r7,[r0+]
0a1730  mov r8,[r0+]
0a1732  mov r9,[r0+]
0a1734  rets
*/
