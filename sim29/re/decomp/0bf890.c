// obd_mode09_proc @ 0bf890  (178 bytes)

/* WARNING: Removing unreachable block (ram,0x0bf8ae) */
/* OBD-II Mode $09 (Vehicle Information) dispatcher: matches infotype in table 0x931B4
   (0x00/0x02/0x04/0x06) and calls via 0df536 */

void obd_mode09_proc(void)

{
  short sVar1;
  undefined2 uVar2;
  byte bVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  short sVar7;
  byte local_8 [2];
  
  DAT_00e1b6 = 0;
  DAT_00e1b5 = 0;
  bVar6 = v_obd_req_len;
  sVar7 = v_obd_out_ptr;
  bVar5 = v_obd_req_len;
  if (bVar5 < 8) {
    DAT_00e1ba = 1;
    while( true ) {
      bVar5 = DAT_00e1ba;
      bVar3 = v_obd_req_len;
      if (bVar3 <= bVar5) break;
      for (bVar5 = 0; bVar5 < DAT_0931cc; bVar5 = bVar5 + 1) {
        sVar1 = v_obd_req_ptr;
        bVar3 = DAT_00e1ba;
        if (*(char *)((uint3)(sVar1 + (ushort)bVar3 & 0x3fff) + 0xf0000) ==
            *(char *)((uint3)((ushort)bVar5 * 6) + 0x931b4)) {
          sVar1 = v_obd_resp_maxlen;
          sys_call_far_r4r5(sVar7,local_8,sVar1 - (ushort)bVar6 & 0xff);
          sVar7 = sVar7 + (ushort)local_8[0];
          bVar6 = bVar6 + local_8[0];
          break;
        }
      }
      cVar4 = DAT_00e1ba;
      DAT_00e1ba = cVar4 + '\x01';
    }
  }
  cVar4 = v_obd_req_len;
  v_obd_out_len = bVar6 - cVar4;
  uVar2 = v_obd_out_ptr;
  obd_nrc_write(uVar2);
  return;
}


/* ---- disassembly ----
0bf890  mov [-r0],r9
0bf892  mov [-r0],r7
0bf894  mov [-r0],r6
0bf896  sub r0,#0x2
0bf898  movb 0xe1b6,0xff1c
0bf89c  movb 0xe1b5,0xff1c
0bf8a0  movb RL7,0xe1ee
0bf8a4  mov r9,0xcdf6
0bf8a8  movb RL4,0xe1ee
0bf8ac  cmpb RL4,#0x0
0bf8ae  jmpr cc_C,0x0bf926
0bf8b0  cmpb RL4,#0x7
0bf8b2  jmpr cc_UGT,0x0bf926
0bf8b4  movb RL5,#0x1
0bf8b6  movb 0xe1ba,RL5
0bf8ba  jmpr cc_UC,0x0bf91c
0bf8bc  LAB_0bf8bc: movb RL6,#0x0
0bf8be  jmpr cc_UC,0x0bf906
0bf8c0  LAB_0bf8c0: mov r4,0xcdf4
0bf8c4  movbz r5,0xe1ba
0bf8c8  add r4,r5
0bf8ca  movb RL5,[r4]
0bf8cc  movbz r4,RL6
0bf8ce  mov r1,r4
0bf8d0  shl r1,#0x2
0bf8d2  sub r1,r4
0bf8d4  shl r1,#0x1
0bf8d6  movb RL4,[r1+#0x71b4]
0bf8da  cmpb RL5,RL4
0bf8dc  jmpr cc_NE,0x0bf904
0bf8de  mov r12,r9
0bf8e0  mov r13,r0
0bf8e2  movbz r4,RL7
0bf8e4  mov r5,0xcdf0
0bf8e8  sub r5,r4
0bf8ea  movbz r14,RL5
0bf8ec  mov r4,[r1+#0x71b6]
0bf8f0  mov r5,[r1+#0x71b8]
0bf8f4  calls 0x0df536
0bf8f8  movb RL4,[r0]
0bf8fa  movbz r4,RL4
0bf8fc  add r9,r4
0bf8fe  movb RL4,[r0]
0bf900  addb RL7,RL4
0bf902  jmpr cc_UC,0x0bf90c
0bf904  LAB_0bf904: addb RL6,#0x1
0bf906  LAB_0bf906: cmpb RL6,0x71cc
0bf90a  jmpr cc_C,0x0bf8c0
0bf90c  LAB_0bf90c: cmpb RL6,0x71cc
0bf910  jmpr cc_C,0x0bf916
0bf912  mov r4,#0x1
0bf914  jmpr cc_UC,0x0bf918
0bf916  LAB_0bf916: mov r4,#0x0
0bf918  LAB_0bf918: subb 0xe1ba,0xff1e
0bf91c  LAB_0bf91c: movb RL4,0xe1ba
0bf920  cmpb RL4,0xe1ee
0bf924  jmpr cc_C,0x0bf8bc
0bf926  LAB_0bf926: movb RL4,RL7
0bf928  subb RL4,0xe1ee
0bf92c  movb 0xe1ef,RL4
0bf930  mov r12,0xcdf6
0bf934  calls 0x0bf26e
0bf938  add r0,#0x2
0bf93a  mov r6,[r0+]
0bf93c  mov r7,[r0+]
0bf93e  mov r9,[r0+]
0bf940  rets
*/
