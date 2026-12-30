// obd_fault_report_deb @ 0ae28c  (624 bytes)

/* Master debounced OBD fault reporter (61+ callers; S75 counterpart 0b6b68): updates 4 B RAM status
   via 0x92316[id], up/down fail/test counters, calls 0b1236 & 0b050c, returns active bit in PSW.C
    */

ushort obd_fault_report_deb
                 (short param_1,ushort param_2,byte param_3,ushort param_4,byte unaff_00000000)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  short sVar5;
  ushort uVar6;
  char cVar7;
  
  v_obd_cur_status =
       *(undefined2 *)
        ((uint3)(*(ushort *)((uint3)(param_1 * 10 + 0x631cU & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000
        );
  uVar1 = v_ign_flags_a;
  if ((uVar1 & 4) == 0) {
    if ((param_2 & 0xf) != 0) {
      uVar1 = v_obd_cur_status;
      v_obd_cur_status = uVar1 & 0xfdff;
    }
    uVar2 = v_obd_cur_status;
    DAT_00f686 = (byte)uVar2 & 0xf;
    DAT_00f682 = (ushort)*(byte *)((uint3)(*(short *)((uint3)(ushort)(param_1 * 10) + 0x9231c) + 3U
                                          & 0x3fff) + 0xf0000);
    DAT_00f684 = (ushort)*(byte *)((uint3)(*(short *)((uint3)(ushort)(param_1 * 10) + 0x9231c) + 2U
                                          & 0x3fff) + 0xf0000);
    uVar1 = v_obd_cur_status;
    if (((uVar1 & 0x80) != 0) && (uVar1 = v_obd_cur_status, (uVar1 & 0x400) == 0)) {
      obd_hook_stub_0b159a(param_1);
      uVar1 = v_obd_cur_status;
      v_obd_cur_status = uVar1 | 0x400;
    }
    DAT_00f687 = 0;
    if (param_3 == 0) {
      uVar1 = v_obd_cur_status;
      v_obd_cur_status = uVar1 & 0xfff0;
    }
    else {
      uVar1 = v_obd_cur_status;
      v_obd_cur_status = uVar1 & 0xfff0 | param_2 & 0xf;
    }
    uVar1 = v_obd_cur_status;
    if ((uVar1 & 0x20) == 0) {
      cVar7 = DAT_00f686;
      if (((cVar7 == '\0') && (uVar1 = v_obd_cur_status, (uVar1 & 0xf) != 0)) ||
         ((cVar7 = DAT_00f686, cVar7 != '\0' && (uVar1 = v_obd_cur_status, (uVar1 & 0xf) == 0)))) {
        DAT_00f684 = 0;
      }
      if (param_3 != 0) {
        if ((param_2 & 0xf) == 0) {
          sVar5 = DAT_00f684;
          DAT_00f684 = sVar5 + (ushort)unaff_00000000;
        }
        else {
          sVar5 = DAT_00f684;
          DAT_00f684 = sVar5 + (ushort)param_3;
        }
      }
      uVar1 = param_4 & 0xff;
      uVar3 = DAT_00f684;
      uVar6 = DAT_00f684;
      if (uVar1 == uVar6 || uVar1 < uVar3) {
        uVar3 = v_obd_cur_status;
        v_obd_cur_status = uVar3 | 0x20;
        DAT_00f684 = uVar1;
        uVar1 = v_obd_cur_status;
        if ((uVar1 & 0x100) != 0) {
          uVar1 = v_obd_cur_status;
          if ((uVar1 & 0x80) == 0) {
            DAT_00f687 = 2;
          }
          else {
            DAT_00f687 = 1;
          }
        }
      }
      uVar4 = DAT_00f684._0_1_;
      *(undefined1 *)
       ((uint3)(*(short *)((uint3)(ushort)(param_1 * 10) + 0x9231c) + 2U & 0x3fff) + 0xf0000) =
           uVar4;
    }
    if ((param_2 & 0xf) == 0) {
      sVar5 = DAT_00f682;
      if ((sVar5 != 0) &&
         (((*(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231e) & 0x800) == 0 ||
          (uVar1 = v_obd_cur_status, (uVar1 & 0x100) == 0)))) {
        sVar5 = DAT_00f682;
        DAT_00f682 = sVar5 - (ushort)unaff_00000000;
        sVar5 = DAT_00f682;
        if (sVar5 < 1) {
          DAT_00f682 = 0;
          uVar1 = v_obd_cur_status;
          v_obd_cur_status = uVar1 & 0xfeff;
        }
      }
    }
    else if (param_3 != 0) {
      if (c_obd_first_fail_log_en != '\0') {
        obd_first_fail_log(param_1);
      }
      param_4 = param_4 & 0xff;
      sVar5 = DAT_00f682;
      uVar1 = DAT_00f682;
      if (param_4 == uVar1 || (short)(param_4 - uVar1) < 0 != SBORROW2(param_4,sVar5)) {
        DAT_00f682 = param_4;
      }
      else {
        sVar5 = DAT_00f682;
        DAT_00f682 = sVar5 + (ushort)param_3;
        sVar5 = DAT_00f682;
        uVar1 = DAT_00f682;
        if (param_4 == uVar1 || (short)(param_4 - uVar1) < 0 != SBORROW2(param_4,sVar5)) {
          DAT_00f682 = param_4;
          uVar1 = v_obd_cur_status;
          if ((uVar1 & 0x100) == 0) {
            uVar1 = v_obd_cur_status;
            v_obd_cur_status = uVar1 | 0x100;
            uVar1 = v_obd_cur_status;
            v_obd_cur_status = uVar1 | 0x20;
            DAT_00f687 = 2;
          }
        }
      }
    }
    sVar5 = DAT_00f682;
    if (((sVar5 == 0) && (uVar1 = v_obd_cur_status, (uVar1 & 0x100) == 0)) &&
       (uVar1 = v_obd_cur_status, (uVar1 & 0x20) != 0)) {
      uVar1 = v_obd_cur_status;
      v_obd_cur_status = uVar1 | 0x200;
    }
    uVar2 = v_obd_cur_status;
    *(undefined2 *)
     ((uint3)(*(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231c) & 0x3fff) + 0xf0000) = uVar2;
    uVar4 = DAT_00f682._0_1_;
    *(undefined1 *)
     ((uint3)(*(short *)((uint3)(ushort)(param_1 * 10) + 0x9231c) + 3U & 0x3fff) + 0xf0000) = uVar4;
    uVar4 = DAT_00f687;
    obd_fault_slot_dispatch(param_1,uVar4);
  }
  else {
    uVar1 = *(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231c);
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfff0 | param_2 & 0xf;
  }
  uVar1 = v_obd_cur_status;
  uVar2 = PSW;
  uVar3 = PSW;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  return uVar1 >> 8 & 1;
}


/* ---- disassembly ----
0ae28c  mov [-r0],r9
0ae28e  mov [-r0],r8
0ae290  mov [-r0],r7
0ae292  mov [-r0],r6
0ae294  mov r6,r15
0ae296  mov r7,r14
0ae298  mov r8,r13
0ae29a  mov r9,r12
0ae29c  mov r4,#0x631c
0ae2a0  mov r5,r9
0ae2a2  shl r5,#0x2
0ae2a4  add r5,r9
0ae2a6  shl r5,#0x1
0ae2a8  add r4,r5
0ae2aa  mov r5,[r4]
0ae2ac  mov 0xf680,[r5]
0ae2b0  jnb 0xfd38.0x2,0x0ae2d6
0ae2b4  mov r4,#0xf
0ae2b6  and r4,r8
0ae2b8  mov r5,r9
0ae2ba  shl r5,#0x2
0ae2bc  add r5,r9
0ae2be  shl r5,#0x1
0ae2c0  mov r2,[r5+#0x631c]
0ae2c4  and r4,#0xf
0ae2c8  mov r5,[r2]
0ae2ca  and r5,#0xfff0
0ae2ce  or r5,r4
0ae2d0  mov [r2],r5
0ae2d2  jmpa cc_UC,0x0ae4e4
0ae2d6  LAB_0ae2d6: mov r4,#0xf
0ae2d8  and r4,r8
0ae2da  cmp r4,#0x0
0ae2dc  jmpr cc_EQ,0x0ae2e6
0ae2de  mov r4,#0xfdff
0ae2e2  and 0xf680,r4
0ae2e6  LAB_0ae2e6: mov r4,0xf680
0ae2ea  and r4,#0xf
0ae2ee  movb 0xf686,RL4
0ae2f2  mov r4,r9
0ae2f4  shl r4,#0x2
0ae2f6  add r4,r9
0ae2f8  shl r4,#0x1
0ae2fa  mov r5,[r4+#0x631c]
0ae2fe  movb RL4,[r5+#0x3]
0ae302  movbz r4,RL4
0ae304  mov 0xf682,r4
0ae308  mov r5,r9
0ae30a  shl r5,#0x2
0ae30c  add r5,r9
0ae30e  shl r5,#0x1
0ae310  mov r2,[r5+#0x631c]
0ae314  movb RL4,[r2+#0x2]
0ae318  movbz r4,RL4
0ae31a  mov 0xf684,r4
0ae31e  mov r5,0xf680
0ae322  jnb r5.0x7,0x0ae33c
0ae326  mov r2,0xf680
0ae32a  jb r2.0xa,0x0ae33c
0ae32e  mov r12,r9
0ae330  calls 0x0b159a
0ae334  mov r4,#0x400
0ae338  or 0xf680,r4
0ae33c  LAB_0ae33c: movb 0xf687,0xff1c
0ae340  cmpb RL7,#0x0
0ae342  jmpr cc_EQ,0x0ae35c
0ae344  mov r4,#0xf
0ae346  and r4,r8
0ae348  and r4,#0xf
0ae34c  mov r5,0xf680
0ae350  and r5,#0xfff0
0ae354  or r5,r4
0ae356  mov 0xf680,r5
0ae35a  jmpr cc_UC,0x0ae364
0ae35c  LAB_0ae35c: mov r4,#0xfff0
0ae360  and 0xf680,r4
0ae364  LAB_0ae364: mov r4,0xf680
0ae368  jb r4.0x5,0x0ae3fc
0ae36c  movb RL4,0xf686
0ae370  cmpb RL4,#0x0
0ae372  jmpr cc_NE,0x0ae380
0ae374  mov r4,0xf680
0ae378  and r4,#0xf
0ae37c  cmp r4,#0x0
0ae37e  jmpr cc_NE,0x0ae394
0ae380  LAB_0ae380: movb RL4,0xf686
0ae384  cmpb RL4,#0x0
0ae386  jmpr cc_EQ,0x0ae398
0ae388  mov r4,0xf680
0ae38c  and r4,#0xf
0ae390  cmp r4,#0x0
0ae392  jmpr cc_NE,0x0ae398
0ae394  LAB_0ae394: mov 0xf684,0xff1c
0ae398  LAB_0ae398: cmpb RL7,#0x0
0ae39a  jmpr cc_EQ,0x0ae3b6
0ae39c  mov r4,#0xf
0ae39e  and r4,r8
0ae3a0  cmp r4,#0x0
0ae3a2  jmpr cc_NE,0x0ae3b0
0ae3a4  movb RL4,[r0+#0x8]
0ae3a8  movbz r4,RL4
0ae3aa  add 0xf684,r4
0ae3ae  jmpr cc_UC,0x0ae3b6
0ae3b0  LAB_0ae3b0: movbz r4,RL7
0ae3b2  add 0xf684,r4
0ae3b6  LAB_0ae3b6: movbz r1,RL6
0ae3b8  cmp r1,0xf684
0ae3bc  jmpr cc_UGT,0x0ae3e8
0ae3be  mov r4,#0x20
0ae3c2  or 0xf680,r4
0ae3c6  mov 0xf684,r1
0ae3ca  mov r4,0xf680
0ae3ce  jnb r4.0x8,0x0ae3e8
0ae3d2  mov r5,0xf680
0ae3d6  jnb r5.0x7,0x0ae3e2
0ae3da  movb RL4,#0x1
0ae3dc  movb 0xf687,RL4
0ae3e0  jmpr cc_UC,0x0ae3e8
0ae3e2  LAB_0ae3e2: movb RL4,#0x2
0ae3e4  movb 0xf687,RL4
0ae3e8  LAB_0ae3e8: movb RL4,0xf684
0ae3ec  mov r5,r9
0ae3ee  shl r5,#0x2
0ae3f0  add r5,r9
0ae3f2  shl r5,#0x1
0ae3f4  mov r2,[r5+#0x631c]
0ae3f8  movb [r2+#0x2],RL4
0ae3fc  LAB_0ae3fc: mov r4,#0xf
0ae3fe  and r4,r8
0ae400  cmp r4,#0x0
0ae402  jmpr cc_EQ,0x0ae454
0ae404  cmpb RL7,#0x0
0ae406  jmpr cc_EQ,0x0ae496
0ae408  movb RL4,0x225f
0ae40c  cmpb RL4,#0x0
0ae40e  jmpr cc_EQ,0x0ae416
0ae410  mov r12,r9
0ae412  calls 0x0b1236
0ae416  LAB_0ae416: movbz r1,RL6
0ae418  cmp r1,0xf682
0ae41c  jmpr cc_SLE,0x0ae44e
0ae41e  movbz r4,RL7
0ae420  add 0xf682,r4
0ae424  cmp r1,0xf682
0ae428  jmpr cc_SGT,0x0ae496
0ae42a  mov 0xf682,r1
0ae42e  mov r4,0xf680
0ae432  jb r4.0x8,0x0ae496
0ae436  mov r5,#0x100
0ae43a  or 0xf680,r5
0ae43e  mov r4,#0x20
0ae442  or 0xf680,r4
0ae446  movb RL4,#0x2
0ae448  movb 0xf687,RL4
0ae44c  jmpr cc_UC,0x0ae496
0ae44e  LAB_0ae44e: mov 0xf682,r1
0ae452  jmpr cc_UC,0x0ae496
0ae454  LAB_0ae454: mov r4,0xf682
0ae458  cmp r4,#0x0
0ae45a  jmpr cc_EQ,0x0ae496
0ae45c  mov r5,r9
0ae45e  shl r5,#0x2
0ae460  add r5,r9
0ae462  shl r5,#0x1
0ae464  mov r2,[r5+#0x631e]
0ae468  and r2,#0x800
0ae46c  cmp r2,#0x0
0ae46e  jmpr cc_EQ,0x0ae478
0ae470  mov r5,0xf680
0ae474  jb r5.0x8,0x0ae496
0ae478  LAB_0ae478: movb RL4,[r0+#0x8]
0ae47c  movbz r4,RL4
0ae47e  sub 0xf682,r4
0ae482  mov r4,0xf682
0ae486  cmp r4,#0x0
0ae488  jmpr cc_SGT,0x0ae496
0ae48a  mov 0xf682,0xff1c
0ae48e  mov r4,#0xfeff
0ae492  and 0xf680,r4
0ae496  LAB_0ae496: mov r4,0xf682
0ae49a  cmp r4,#0x0
0ae49c  jmpr cc_NE,0x0ae4b6
0ae49e  mov r5,0xf680
0ae4a2  jb r5.0x8,0x0ae4b6
0ae4a6  mov r2,0xf680
0ae4aa  jnb r2.0x5,0x0ae4b6
0ae4ae  mov r3,#0x200
0ae4b2  or 0xf680,r3
0ae4b6  LAB_0ae4b6: mov r4,r9
0ae4b8  shl r4,#0x2
0ae4ba  add r4,r9
0ae4bc  shl r4,#0x1
0ae4be  mov r5,[r4+#0x631c]
0ae4c2  mov [r5],0xf680
0ae4c6  movb RL4,0xf682
0ae4ca  mov r5,r9
0ae4cc  shl r5,#0x2
0ae4ce  add r5,r9
0ae4d0  shl r5,#0x1
0ae4d2  mov r2,[r5+#0x631c]
0ae4d6  movb [r2+#0x3],RL4
0ae4da  mov r12,r9
0ae4dc  movbz r13,0xf687
0ae4e0  calls 0x0b050c
0ae4e4  LAB_0ae4e4: mov r4,0xf680
0ae4e8  shr r4,#0x8
0ae4ea  and r4,#0x1
0ae4ec  cmp r4,#0x0
0ae4ee  bmovn 0xff10.0x6,0xff10.0x3
0ae4f2  mov r6,[r0+]
0ae4f4  mov r7,[r0+]
0ae4f6  mov r8,[r0+]
0ae4f8  mov r9,[r0+]
0ae4fa  rets
*/
