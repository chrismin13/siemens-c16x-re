// obd_mode06_proc @ 0bf51c  (884 bytes)

/* WARNING: Removing unreachable block (ram,0x0bf53a) */
/* OBD-II Mode $06 (On-Board Monitoring Test Results) dispatcher for MIDs
   0x00,0x01,0x02,0x20,0x21,0x40,0x41,0x42 using table 0x930A4 */

void obd_mode06_proc(void)

{
  char cVar1;
  short sVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  short sVar6;
  byte local_8 [2];
  
  DAT_00e1b6 = 0;
  DAT_00e1b5 = 0;
  bVar5 = v_obd_req_len;
  sVar6 = v_obd_out_ptr;
  bVar4 = v_obd_req_len;
  if (bVar4 < 8) {
    DAT_00e1b9 = 1;
    while( true ) {
      bVar4 = DAT_00e1b9;
      bVar3 = v_obd_req_len;
      if (bVar3 <= bVar4) break;
      sVar2 = v_obd_req_ptr;
      bVar4 = DAT_00e1b9;
      cVar1 = *(char *)((uint3)(sVar2 + (ushort)bVar4 & 0x3fff) + 0xf0000);
      if (cVar1 == '\0') {
        obd_m06_mask_00(sVar6,local_8,0);
        sVar6 = sVar6 + (ushort)local_8[0];
        bVar5 = bVar5 + local_8[0];
      }
      else if (cVar1 == '\x01') {
        if ((c_obd_m06_mask_00_hi & 0x80) != 0) {
          bVar4 = 0;
          while ((bVar4 < DAT_0931b2 &&
                 (*(char *)((uint3)((ushort)bVar4 * 0x12) + 0x930a4) == '\x01'))) {
            lib_rt_wordcopy_near();
            sVar2 = v_obd_resp_maxlen;
            obd_m06_can_fmt(*(undefined1 *)((uint3)((ushort)bVar4 * 0x12) + 0x930a4),sVar6,local_8,
                            sVar2 - (ushort)bVar5);
            sVar6 = sVar6 + (ushort)local_8[0];
            bVar5 = bVar5 + local_8[0];
            bVar4 = bVar4 + 1;
          }
        }
      }
      else if (cVar1 == '\x02') {
        if ((c_obd_m06_mask_00_hi & 0x40) != 0) {
          bVar4 = 10;
          while ((bVar4 < DAT_0931b2 &&
                 (*(char *)((uint3)((ushort)bVar4 * 0x12) + 0x930a4) == '\x02'))) {
            lib_rt_wordcopy_near();
            sVar2 = v_obd_resp_maxlen;
            obd_m06_can_fmt(*(undefined1 *)((uint3)((ushort)bVar4 * 0x12) + 0x930a4),sVar6,local_8,
                            sVar2 - (ushort)bVar5);
            sVar6 = sVar6 + (ushort)local_8[0];
            bVar5 = bVar5 + local_8[0];
            bVar4 = bVar4 + 1;
          }
        }
      }
      else if (cVar1 == ' ') {
        if ((c_obd_m06_mask_00_lo & 1) != 0) {
          obd_m06_mask_20(sVar6,local_8,0);
          sVar6 = sVar6 + (ushort)local_8[0];
          bVar5 = bVar5 + local_8[0];
        }
      }
      else if (cVar1 == '!') {
        if ((c_obd_m06_mask_20_hi & 0x80) != 0) {
          bVar4 = 0xc;
          while ((bVar4 < DAT_0931b2 && (*(char *)((uint3)((ushort)bVar4 * 0x12) + 0x930a4) == '!'))
                ) {
            lib_rt_wordcopy_near();
            sVar2 = v_obd_resp_maxlen;
            obd_m06_can_fmt(*(undefined1 *)((uint3)((ushort)bVar4 * 0x12) + 0x930a4),sVar6,local_8,
                            sVar2 - (ushort)bVar5);
            sVar6 = sVar6 + (ushort)local_8[0];
            bVar5 = bVar5 + local_8[0];
            bVar4 = bVar4 + 1;
          }
        }
      }
      else if (cVar1 == '@') {
        if ((c_obd_m06_mask_20_lo & 1) != 0) {
          obd_m06_mask_40(sVar6,local_8,0);
          sVar6 = sVar6 + (ushort)local_8[0];
          bVar5 = bVar5 + local_8[0];
        }
      }
      else if (cVar1 == 'A') {
        if ((c_obd_m06_mask_40_hi & 0x80) != 0) {
          bVar4 = 0xd;
          while ((bVar4 < DAT_0931b2 && (*(char *)((uint3)((ushort)bVar4 * 0x12) + 0x930a4) == 'A'))
                ) {
            lib_rt_wordcopy_near();
            sVar2 = v_obd_resp_maxlen;
            obd_m06_can_fmt(*(undefined1 *)((uint3)((ushort)bVar4 * 0x12) + 0x930a4),sVar6,local_8,
                            sVar2 - (ushort)bVar5);
            sVar6 = sVar6 + (ushort)local_8[0];
            bVar5 = bVar5 + local_8[0];
            bVar4 = bVar4 + 1;
          }
        }
      }
      else if ((cVar1 == 'B') && ((c_obd_m06_mask_40_hi & 0x40) != 0)) {
        bVar4 = 0xe;
        while ((bVar4 < DAT_0931b2 && (*(char *)((uint3)((ushort)bVar4 * 0x12) + 0x930a4) == 'B')))
        {
          lib_rt_wordcopy_near();
          sVar2 = v_obd_resp_maxlen;
          obd_m06_can_fmt(*(undefined1 *)((uint3)((ushort)bVar4 * 0x12) + 0x930a4),sVar6,local_8,
                          sVar2 - (ushort)bVar5);
          sVar6 = sVar6 + (ushort)local_8[0];
          bVar5 = bVar5 + local_8[0];
          bVar4 = bVar4 + 1;
        }
      }
      cVar1 = DAT_00e1b9;
      DAT_00e1b9 = cVar1 + '\x01';
    }
    cVar1 = v_obd_req_len;
    v_obd_out_len = bVar5 - cVar1;
  }
  return;
}


/* ---- disassembly ----
0bf51c  mov [-r0],r9
0bf51e  mov [-r0],r7
0bf520  mov [-r0],r6
0bf522  sub r0,#0x2
0bf524  movb 0xe1b6,0xff1c
0bf528  movb 0xe1b5,0xff1c
0bf52c  movb RL7,0xe1ee
0bf530  mov r9,0xcdf6
0bf534  movb RL4,0xe1ee
0bf538  cmpb RL4,#0x0
0bf53a  jmpa cc_C,0x0bf886
0bf53e  cmpb RL4,#0x7
0bf540  jmpa cc_UGT,0x0bf886
0bf544  movb RL5,#0x1
0bf546  movb 0xe1b9,RL5
0bf54a  jmpa cc_UC,0x0bf870
0bf54e  LAB_0bf54e: mov r4,0xcdf4
0bf552  movbz r5,0xe1b9
0bf556  add r4,r5
0bf558  movb RL5,[r4]
0bf55a  cmpb RL5,#0x0
0bf55c  jmpa cc_EQ,0x0bf858
0bf560  cmpb RL5,#0x1
0bf562  jmpr cc_EQ,0x0bf594
0bf564  cmpb RL5,#0x2
0bf566  jmpr cc_EQ,0x0bf614
0bf568  cmpb RL5,#0x20
0bf56c  jmpa cc_EQ,0x0bf694
0bf570  cmpb RL5,#0x21
0bf574  jmpa cc_EQ,0x0bf6b8
0bf578  cmpb RL5,#0x40
0bf57c  jmpa cc_EQ,0x0bf73a
0bf580  cmpb RL5,#0x41
0bf584  jmpa cc_EQ,0x0bf75e
0bf588  cmpb RL5,#0x42
0bf58c  jmpa cc_EQ,0x0bf7dc
0bf590  jmpa cc_UC,0x0bf86c
0bf594  LAB_0bf594: movbz r4,0x1c4c
0bf598  and r4,#0x80
0bf59c  cmp r4,#0x0
0bf59e  jmpa cc_EQ,0x0bf86c
0bf5a2  movb RL6,#0x0
0bf5a4  jmpr cc_UC,0x0bf5f6
0bf5a6  LAB_0bf5a6: mov r4,#0x70a6
0bf5aa  movbz r5,RL6
0bf5ac  mov r2,r5
0bf5ae  shl r2,#0x3
0bf5b0  add r2,r5
0bf5b2  shl r2,#0x1
0bf5b4  add r4,r2
0bf5b6  sub r0,#0x10
0bf5ba  mov r10,r0
0bf5bc  mov r3,#0x8
0bf5be  calls 0x0df52c
0bf5c2  movbz r4,RL6
0bf5c4  mov r5,r4
0bf5c6  shl r5,#0x3
0bf5c8  add r5,r4
0bf5ca  shl r5,#0x1
0bf5cc  movb RL4,[r5+#0x70a4]
0bf5d0  movbz r12,RL4
0bf5d2  mov r13,r9
0bf5d4  mov r14,#0x10
0bf5d8  add r14,r0
0bf5da  mov r15,0xcdf0
0bf5de  movbz r4,RL7
0bf5e0  sub r15,r4
0bf5e2  calls 0x0c0312
0bf5e6  add r0,#0x10
0bf5ea  movb RL4,[r0]
0bf5ec  movbz r4,RL4
0bf5ee  add r9,r4
0bf5f0  movb RL4,[r0]
0bf5f2  addb RL7,RL4
0bf5f4  addb RL6,#0x1
0bf5f6  LAB_0bf5f6: cmpb RL6,0x71b2
0bf5fa  jmpa cc_NC,0x0bf86c
0bf5fe  movbz r4,RL6
0bf600  mov r5,r4
0bf602  shl r5,#0x3
0bf604  add r5,r4
0bf606  shl r5,#0x1
0bf608  movb RL4,[r5+#0x70a4]
0bf60c  cmpb RL4,#0x1
0bf60e  jmpr cc_EQ,0x0bf5a6
0bf610  jmpa cc_UC,0x0bf86c
0bf614  LAB_0bf614: movbz r4,0x1c4c
0bf618  and r4,#0x40
0bf61c  cmp r4,#0x0
0bf61e  jmpa cc_EQ,0x0bf86c
0bf622  movb RL6,#0xa
0bf624  jmpr cc_UC,0x0bf676
0bf626  LAB_0bf626: mov r4,#0x70a6
0bf62a  movbz r5,RL6
0bf62c  mov r2,r5
0bf62e  shl r2,#0x3
0bf630  add r2,r5
0bf632  shl r2,#0x1
0bf634  add r4,r2
0bf636  sub r0,#0x10
0bf63a  mov r10,r0
0bf63c  mov r3,#0x8
0bf63e  calls 0x0df52c
0bf642  movbz r4,RL6
0bf644  mov r5,r4
0bf646  shl r5,#0x3
0bf648  add r5,r4
0bf64a  shl r5,#0x1
0bf64c  movb RL4,[r5+#0x70a4]
0bf650  movbz r12,RL4
0bf652  mov r13,r9
0bf654  mov r14,#0x10
0bf658  add r14,r0
0bf65a  mov r15,0xcdf0
0bf65e  movbz r4,RL7
0bf660  sub r15,r4
0bf662  calls 0x0c0312
0bf666  add r0,#0x10
0bf66a  movb RL4,[r0]
0bf66c  movbz r4,RL4
0bf66e  add r9,r4
0bf670  movb RL4,[r0]
0bf672  addb RL7,RL4
0bf674  addb RL6,#0x1
0bf676  LAB_0bf676: cmpb RL6,0x71b2
0bf67a  jmpa cc_NC,0x0bf86c
0bf67e  movbz r4,RL6
0bf680  mov r5,r4
0bf682  shl r5,#0x3
0bf684  add r5,r4
0bf686  shl r5,#0x1
0bf688  movb RL4,[r5+#0x70a4]
0bf68c  cmpb RL4,#0x2
0bf68e  jmpr cc_EQ,0x0bf626
0bf690  jmpa cc_UC,0x0bf86c
0bf694  LAB_0bf694: movbz r4,0x1c58
0bf698  and r4,#0x1
0bf69a  cmp r4,#0x0
0bf69c  jmpa cc_EQ,0x0bf86c
0bf6a0  mov r12,r9
0bf6a2  mov r13,r0
0bf6a4  mov r14,#0x0
0bf6a6  calls 0x0c008c
0bf6aa  movb RL4,[r0]
0bf6ac  movbz r4,RL4
0bf6ae  add r9,r4
0bf6b0  movb RL4,[r0]
0bf6b2  addb RL7,RL4
0bf6b4  jmpa cc_UC,0x0bf86c
0bf6b8  LAB_0bf6b8: movbz r4,0x1c59
0bf6bc  and r4,#0x80
0bf6c0  cmp r4,#0x0
0bf6c2  jmpa cc_EQ,0x0bf86c
0bf6c6  movb RL6,#0xc
0bf6c8  jmpr cc_UC,0x0bf71a
0bf6ca  LAB_0bf6ca: mov r4,#0x70a6
0bf6ce  movbz r5,RL6
0bf6d0  mov r2,r5
0bf6d2  shl r2,#0x3
0bf6d4  add r2,r5
0bf6d6  shl r2,#0x1
0bf6d8  add r4,r2
0bf6da  sub r0,#0x10
0bf6de  mov r10,r0
0bf6e0  mov r3,#0x8
0bf6e2  calls 0x0df52c
0bf6e6  movbz r4,RL6
0bf6e8  mov r5,r4
0bf6ea  shl r5,#0x3
0bf6ec  add r5,r4
0bf6ee  shl r5,#0x1
0bf6f0  movb RL4,[r5+#0x70a4]
0bf6f4  movbz r12,RL4
0bf6f6  mov r13,r9
0bf6f8  mov r14,#0x10
0bf6fc  add r14,r0
0bf6fe  mov r15,0xcdf0
0bf702  movbz r4,RL7
0bf704  sub r15,r4
0bf706  calls 0x0c0312
0bf70a  add r0,#0x10
0bf70e  movb RL4,[r0]
0bf710  movbz r4,RL4
0bf712  add r9,r4
0bf714  movb RL4,[r0]
0bf716  addb RL7,RL4
0bf718  addb RL6,#0x1
0bf71a  LAB_0bf71a: cmpb RL6,0x71b2
0bf71e  jmpa cc_NC,0x0bf86c
0bf722  movbz r4,RL6
0bf724  mov r5,r4
0bf726  shl r5,#0x3
0bf728  add r5,r4
0bf72a  shl r5,#0x1
0bf72c  movb RL4,[r5+#0x70a4]
0bf730  cmpb RL4,#0x21
0bf734  jmpr cc_EQ,0x0bf6ca
0bf736  jmpa cc_UC,0x0bf86c
0bf73a  LAB_0bf73a: movbz r4,0x1c5c
0bf73e  and r4,#0x1
0bf740  cmp r4,#0x0
0bf742  jmpa cc_EQ,0x0bf86c
0bf746  mov r12,r9
0bf748  mov r13,r0
0bf74a  mov r14,#0x0
0bf74c  calls 0x0c0102
0bf750  movb RL4,[r0]
0bf752  movbz r4,RL4
0bf754  add r9,r4
0bf756  movb RL4,[r0]
0bf758  addb RL7,RL4
0bf75a  jmpa cc_UC,0x0bf86c
0bf75e  LAB_0bf75e: movbz r4,0x1c5d
0bf762  and r4,#0x80
0bf766  cmp r4,#0x0
0bf768  jmpa cc_EQ,0x0bf86c
0bf76c  movb RL6,#0xd
0bf76e  jmpr cc_UC,0x0bf7c0
0bf770  LAB_0bf770: mov r4,#0x70a6
0bf774  movbz r5,RL6
0bf776  mov r2,r5
0bf778  shl r2,#0x3
0bf77a  add r2,r5
0bf77c  shl r2,#0x1
0bf77e  add r4,r2
0bf780  sub r0,#0x10
0bf784  mov r10,r0
0bf786  mov r3,#0x8
0bf788  calls 0x0df52c
0bf78c  movbz r4,RL6
0bf78e  mov r5,r4
0bf790  shl r5,#0x3
0bf792  add r5,r4
0bf794  shl r5,#0x1
0bf796  movb RL4,[r5+#0x70a4]
0bf79a  movbz r12,RL4
0bf79c  mov r13,r9
0bf79e  mov r14,#0x10
0bf7a2  add r14,r0
0bf7a4  mov r15,0xcdf0
0bf7a8  movbz r4,RL7
0bf7aa  sub r15,r4
0bf7ac  calls 0x0c0312
0bf7b0  add r0,#0x10
0bf7b4  movb RL4,[r0]
0bf7b6  movbz r4,RL4
0bf7b8  add r9,r4
0bf7ba  movb RL4,[r0]
0bf7bc  addb RL7,RL4
0bf7be  addb RL6,#0x1
0bf7c0  LAB_0bf7c0: cmpb RL6,0x71b2
0bf7c4  jmpr cc_NC,0x0bf86c
0bf7c6  movbz r4,RL6
0bf7c8  mov r5,r4
0bf7ca  shl r5,#0x3
0bf7cc  add r5,r4
0bf7ce  shl r5,#0x1
0bf7d0  movb RL4,[r5+#0x70a4]
0bf7d4  cmpb RL4,#0x41
0bf7d8  jmpr cc_EQ,0x0bf770
0bf7da  jmpr cc_UC,0x0bf86c
0bf7dc  LAB_0bf7dc: movbz r4,0x1c5d
0bf7e0  and r4,#0x40
0bf7e4  cmp r4,#0x0
0bf7e6  jmpr cc_EQ,0x0bf86c
0bf7e8  movb RL6,#0xe
0bf7ea  jmpr cc_UC,0x0bf83c
0bf7ec  LAB_0bf7ec: mov r4,#0x70a6
0bf7f0  movbz r5,RL6
0bf7f2  mov r2,r5
0bf7f4  shl r2,#0x3
0bf7f6  add r2,r5
0bf7f8  shl r2,#0x1
0bf7fa  add r4,r2
0bf7fc  sub r0,#0x10
0bf800  mov r10,r0
0bf802  mov r3,#0x8
0bf804  calls 0x0df52c
0bf808  movbz r4,RL6
0bf80a  mov r5,r4
0bf80c  shl r5,#0x3
0bf80e  add r5,r4
0bf810  shl r5,#0x1
0bf812  movb RL4,[r5+#0x70a4]
0bf816  movbz r12,RL4
0bf818  mov r13,r9
0bf81a  mov r14,#0x10
0bf81e  add r14,r0
0bf820  mov r15,0xcdf0
0bf824  movbz r4,RL7
0bf826  sub r15,r4
0bf828  calls 0x0c0312
0bf82c  add r0,#0x10
0bf830  movb RL4,[r0]
0bf832  movbz r4,RL4
0bf834  add r9,r4
0bf836  movb RL4,[r0]
0bf838  addb RL7,RL4
0bf83a  addb RL6,#0x1
0bf83c  LAB_0bf83c: cmpb RL6,0x71b2
0bf840  jmpr cc_NC,0x0bf86c
0bf842  movbz r4,RL6
0bf844  mov r5,r4
0bf846  shl r5,#0x3
0bf848  add r5,r4
0bf84a  shl r5,#0x1
0bf84c  movb RL4,[r5+#0x70a4]
0bf850  cmpb RL4,#0x42
0bf854  jmpr cc_EQ,0x0bf7ec
0bf856  jmpr cc_UC,0x0bf86c
0bf858  LAB_0bf858: mov r12,r9
0bf85a  mov r13,r0
0bf85c  mov r14,#0x0
0bf85e  calls 0x0c0018
0bf862  movb RL4,[r0]
0bf864  movbz r4,RL4
0bf866  add r9,r4
0bf868  movb RL4,[r0]
0bf86a  addb RL7,RL4
0bf86c  LAB_0bf86c: subb 0xe1b9,0xff1e
0bf870  LAB_0bf870: movb RL4,0xe1b9
0bf874  cmpb RL4,0xe1ee
0bf878  jmpa cc_C,0x0bf54e
0bf87c  movb RL5,RL7
0bf87e  subb RL5,0xe1ee
0bf882  movb 0xe1ef,RL5
0bf886  LAB_0bf886: add r0,#0x2
0bf888  mov r6,[r0+]
0bf88a  mov r7,[r0+]
0bf88c  mov r9,[r0+]
0bf88e  rets
*/
