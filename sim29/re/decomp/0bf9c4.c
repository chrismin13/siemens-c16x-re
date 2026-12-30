// obd_service_dispatch @ 0bf9c4  (344 bytes)

/* Top-level OBD-II Mode $01/$02/$03/$04/$06/$07/$09 router called by obd_isotp_task (0bf366) */

void obd_service_dispatch(undefined2 param_1,byte param_2,ushort param_3,ushort param_4)

{
  undefined2 uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  byte bVar5;
  undefined1 uVar6;
  bool bVar7;
  char cVar8;
  
  bVar7 = false;
  v_obd_req_ptr = param_1;
  v_obd_req_len = param_2;
  sVar2 = v_obd_req_ptr;
  bVar5 = v_obd_req_len;
  v_obd_out_ptr = sVar2 + (ushort)bVar5;
  v_obd_out_len = 0;
  if (param_2 < 3) {
    bVar7 = true;
  }
  else {
    uVar3 = v_obd_req_ptr;
    cVar8 = obd_pid_mask_query_chk
                      (*(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000),uVar3 + 1,param_2 - 1,
                       param_1);
    if (cVar8 == '\x01') {
      bVar7 = true;
    }
    else if ((cVar8 == '\x02') &&
            ((uVar3 = v_obd_req_ptr, *(char *)((uint3)(uVar3 & 0x3fff) + 0xf0000) == '\x01' ||
             (*(char *)((uint3)(uVar3 & 0x3fff) + 0xf0000) == '\x02')))) {
      uVar1 = v_obd_resp_maxlen;
      uVar4 = v_obd_req_ptr;
      uVar6 = v_obd_req_len;
      obd_modes_01_04_07_proc(uVar4,uVar6,0xcdf6,0xe1ef,uVar1);
    }
  }
  if (bVar7) {
    uVar3 = v_obd_req_ptr;
    switch(*(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000)) {
    case 1:
      uVar1 = v_obd_resp_maxlen;
      uVar4 = v_obd_req_ptr;
      uVar6 = v_obd_req_len;
      obd_modes_01_04_07_proc(uVar4,uVar6,0xcdf6,0xe1ef,uVar1);
      break;
    case 2:
      uVar1 = v_obd_resp_maxlen;
      uVar4 = v_obd_req_ptr;
      uVar6 = v_obd_req_len;
      obd_modes_01_04_07_proc(uVar4,uVar6,0xcdf6,0xe1ef,uVar1);
      break;
    case 3:
      uVar1 = v_obd_resp_maxlen;
      uVar4 = v_obd_req_ptr;
      uVar6 = v_obd_req_len;
      obd_modes_01_04_07_proc(uVar4,uVar6,0xcdf6,0xe1ef,uVar1);
      break;
    case 4:
      uVar1 = v_obd_resp_maxlen;
      uVar4 = v_obd_req_ptr;
      uVar6 = v_obd_req_len;
      obd_modes_01_04_07_proc(uVar4,uVar6,0xcdf6,0xe1ef,uVar1);
      break;
    case 6:
      obd_mode06_proc();
      break;
    case 7:
      uVar1 = v_obd_resp_maxlen;
      uVar4 = v_obd_req_ptr;
      uVar6 = v_obd_req_len;
      obd_modes_01_04_07_proc(uVar4,uVar6,0xcdf6,0xe1ef,uVar1);
      break;
    case 9:
      obd_mode09_proc();
    }
  }
  uVar1 = v_obd_out_ptr;
  *(undefined2 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = uVar1;
  uVar6 = v_obd_out_len;
  *(undefined1 *)((uint3)(param_4 & 0x3fff) + 0xf0000) = uVar6;
  return;
}


/* ---- disassembly ----
0bf9c4  mov [-r0],r15
0bf9c6  mov [-r0],r14
0bf9c8  mov [-r0],r12
0bf9ca  mov [-r0],r7
0bf9cc  mov [-r0],r6
0bf9ce  mov r7,r13
0bf9d0  movb RL6,#0x0
0bf9d2  mov 0xcdf4,r12
0bf9d6  movb 0xe1ee,RL7
0bf9da  mov r4,0xcdf4
0bf9de  movbz r5,0xe1ee
0bf9e2  add r4,r5
0bf9e4  mov 0xcdf6,r4
0bf9e8  movb 0xe1ef,0xff1c
0bf9ec  cmpb RL7,#0x2
0bf9ee  jmpr cc_ULE,0x0bfa42
0bf9f0  mov r5,0xcdf4
0bf9f4  movb RL4,[r5]
0bf9f6  movbz r12,RL4
0bf9f8  mov r13,r5
0bf9fa  add r13,#0x1
0bf9fc  movb RL4,RL7
0bf9fe  subb RL4,#0x1
0bfa00  movbz r14,RL4
0bfa02  calls 0x0bf942
0bfa06  cmpb RL4,#0x1
0bfa08  jmpr cc_EQ,0x0bfa3e
0bfa0a  cmpb RL4,#0x2
0bfa0c  jmpr cc_EQ,0x0bfa10
0bfa0e  jmpr cc_UC,0x0bfa44
0bfa10  LAB_0bfa10: mov r4,0xcdf4
0bfa14  movb RL5,[r4]
0bfa16  cmpb RL5,#0x1
0bfa18  jmpr cc_EQ,0x0bfa20
0bfa1a  movb RL5,[r4]
0bfa1c  cmpb RL5,#0x2
0bfa1e  jmpr cc_NE,0x0bfa44
0bfa20  LAB_0bfa20: mov r4,0xcdf0
0bfa24  mov [-r0],r4
0bfa26  mov r12,0xcdf4
0bfa2a  movbz r13,0xe1ee
0bfa2e  mov r14,#0xcdf6
0bfa32  mov r15,#0xe1ef
0bfa36  calls 0x0be0d2
0bfa3a  add r0,#0x2
0bfa3c  jmpr cc_UC,0x0bfa44
0bfa3e  LAB_0bfa3e: movb RL6,#0x1
0bfa40  jmpr cc_UC,0x0bfa44
0bfa42  LAB_0bfa42: movb RL6,#0x1
0bfa44  LAB_0bfa44: cmpb RL6,#0x0
0bfa46  jmpr cc_EQ,0x0bfb02
0bfa48  mov r4,0xcdf4
0bfa4c  movb RL5,[r4]
0bfa4e  subb RL5,#0x1
0bfa50  cmpb RL5,#0x8
0bfa54  jmpr cc_UGT,0x0bfb02
0bfa56  movbz r5,RL5
0bfa58  shl r5,#0x1
0bfa5a  add r5,#0x71ce
0bfa5e  mov r5,[r5]
0bfa60  switchD: jmpi cc_UC,[r5]
0bfa62  caseD_3: mov r4,0xcdf0
0bfa66  mov [-r0],r4
0bfa68  mov r12,0xcdf4
0bfa6c  movbz r13,0xe1ee
0bfa70  mov r14,#0xcdf6
0bfa74  mov r15,#0xe1ef
0bfa78  calls 0x0be0d2
0bfa7c  add r0,#0x2
0bfa7e  jmpr cc_UC,0x0bfb02
0bfa80  caseD_4: mov r4,0xcdf0
0bfa84  mov [-r0],r4
0bfa86  mov r12,0xcdf4
0bfa8a  movbz r13,0xe1ee
0bfa8e  mov r14,#0xcdf6
0bfa92  mov r15,#0xe1ef
0bfa96  calls 0x0be0d2
0bfa9a  add r0,#0x2
0bfa9c  jmpr cc_UC,0x0bfb02
0bfa9e  caseD_6: calls 0x0bf51c
0bfaa2  jmpr cc_UC,0x0bfb02
0bfaa4  caseD_7: mov r4,0xcdf0
0bfaa8  mov [-r0],r4
0bfaaa  mov r12,0xcdf4
0bfaae  movbz r13,0xe1ee
0bfab2  mov r14,#0xcdf6
0bfab6  mov r15,#0xe1ef
0bfaba  calls 0x0be0d2
0bfabe  add r0,#0x2
0bfac0  jmpr cc_UC,0x0bfb02
0bfac2  caseD_9: calls 0x0bf890
0bfac6  jmpr cc_UC,0x0bfb02
0bfac8  caseD_1: mov r4,0xcdf0
0bfacc  mov [-r0],r4
0bface  mov r12,0xcdf4
0bfad2  movbz r13,0xe1ee
0bfad6  mov r14,#0xcdf6
0bfada  mov r15,#0xe1ef
0bfade  calls 0x0be0d2
0bfae2  add r0,#0x2
0bfae4  jmpr cc_UC,0x0bfb02
0bfae6  caseD_2: mov r4,0xcdf0
0bfaea  mov [-r0],r4
0bfaec  mov r12,0xcdf4
0bfaf0  movbz r13,0xe1ee
0bfaf4  mov r14,#0xcdf6
0bfaf8  mov r15,#0xe1ef
0bfafc  calls 0x0be0d2
0bfb00  add r0,#0x2
0bfb02  caseD_5: mov r4,0xcdf6
0bfb06  mov r5,[r0+#0x6]
0bfb0a  mov [r5],r4
0bfb0c  mov r4,[r0+#0x8]
0bfb10  movb [r4],0xe1ef
0bfb14  mov r6,[r0+]
0bfb16  mov r7,[r0+]
0bfb18  add r0,#0x6
0bfb1a  rets
*/
