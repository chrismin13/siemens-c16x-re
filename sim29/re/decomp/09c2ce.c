// drv_clutch_sw_diag_1s @ 09c2ce  (360 bytes)

/* 1 s (task 0x33 0d2a58): clutch switch plausibility monitor (DTC 0x17 = P0704 via 0ae28c/0ae4fc,
   record 0x92402): verifies CAN/HW clutch switch 0xC946.6 toggles during driving (09c436) and
   updates 0xFD12.11/.12 */

ushort drv_clutch_sw_diag_1s(void)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  char cVar6;
  ushort uVar7;
  bool bVar8;
  
  drv_clutch_sw_inhibit();
  uVar7 = v_sys_cfg_flags;
  if ((((uVar7 & 8) == 0) && (uVar7 = DAT_00fdaa, (uVar7 & 0x4000) != 0)) &&
     (uVar7 = v_tq_revlim_ac_flags, (uVar7 & 4) == 0)) {
    uVar7 = 0x10;
    uVar1 = v_can_rx_flags_a;
    uVar4 = v_obd_byp_clutch_flags;
    if ((uVar4 & 0x4000) >> 0xe == (uVar1 >> 6 & 1)) {
      bVar3 = v_vss_kmh;
      if (bVar3 < DAT_0f18f4) {
        uVar1 = v_obd_byp_clutch_flags;
        v_obd_byp_clutch_flags = uVar1 & 0xdfff;
      }
    }
    else {
      uVar1 = v_obd_byp_clutch_flags;
      v_obd_byp_clutch_flags = uVar1 | 0x2000;
    }
    uVar5 = PSW;
    uVar1 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = v_obd_byp_clutch_flags;
    uVar4 = PSW;
    uVar1 = v_obd_byp_clutch_flags;
    v_obd_byp_clutch_flags = uVar1 & 0xbfff | ((uVar4 & 0x40) >> 6) << 0xe;
    drv_clutch_sw_drive_check();
    uVar1 = *(ushort *)((uint3)((ushort)PTR_DAT_092402 & 0x3fff) + 0xf0000) & 0xf;
    uVar4 = v_obd_byp_clutch_flags;
    if ((uVar4 & 0x8000) == 0) {
      uVar4 = v_obd_byp_clutch_flags;
      if ((uVar4 & 0x2000) == 0) {
        bVar8 = false;
        uVar7 = uVar1 | 0x10;
      }
      else {
        bVar8 = true;
      }
    }
    else {
      uVar7 = v_tq_revlim_ac_flags;
      if ((uVar7 & 1) == 0) {
        bVar8 = false;
        uVar7 = uVar1 | 0x10;
      }
      else {
        uVar7 = v_tq_revlim_ac_flags;
        if ((uVar7 & 2) == 0) {
          uVar7 = v_tq_revlim_ac_flags;
          v_tq_revlim_ac_flags = uVar7 | 2;
          bVar8 = false;
          uVar7 = uVar1 | 0x10;
        }
        else {
          uVar2 = DAT_00e00f;
          cVar6 = lib_sub_sat_u8(uVar2,1);
          DAT_00e00f = cVar6;
          if (cVar6 == '\0') {
            uVar7 = v_tq_revlim_ac_flags;
            v_tq_revlim_ac_flags = uVar7 & 0xfffe;
            uVar7 = 0x11;
            bVar8 = true;
          }
          else {
            bVar8 = false;
            uVar7 = uVar1 | 0x10;
          }
        }
      }
    }
  }
  else {
    uVar7 = 0;
    bVar8 = true;
  }
  if (bVar8) {
    *(ushort *)((uint3)((ushort)PTR_DAT_092402 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092402 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar7 >> 4) << 4;
    if (uVar7 >> 4 == 0) {
      uVar7 = *(ushort *)((uint3)((ushort)PTR_DAT_092402 & 0x3fff) + 0xf0000) >> 8 & 1;
    }
    else {
      if (((*(ushort *)((uint3)((ushort)PTR_DAT_092402 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
         ((uVar7 & 0xf) != 0)) {
        obd_fault_report_deb(0x17,uVar7,DAT_0f1719,DAT_0f176f,DAT_0f1704);
        uVar7 = PSW;
        cVar6 = (char)((uVar7 & 0x40) >> 6);
      }
      else {
        cVar6 = '\0';
      }
      uVar7 = (ushort)cVar6;
    }
    uVar5 = PSW;
    uVar1 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = v_obd_byp_clutch_flags;
    uVar4 = PSW;
    uVar1 = v_obd_byp_clutch_flags;
    v_obd_byp_clutch_flags = uVar1 & 0xefff | ((uVar4 & 0x40) >> 6) << 0xc;
  }
  else {
    uVar7 = obd_fault_report_imm(0x17,uVar7,1);
    uVar5 = v_obd_byp_clutch_flags;
    uVar4 = PSW;
    uVar1 = v_obd_byp_clutch_flags;
    v_obd_byp_clutch_flags = uVar1 & 0xefff | ((uVar4 & 0x40) >> 6) << 0xc;
  }
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = v_obd_byp_clutch_flags;
    if ((((uVar1 & 0x1000) == 0) && (uVar1 = v_sys_cfg_flags, (uVar1 & 0x100) == 0)) &&
       (uVar1 = v_sys_cfg_flags, (uVar1 & 0x400) == 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar5 = v_obd_byp_clutch_flags;
    uVar4 = PSW;
    uVar1 = v_obd_byp_clutch_flags;
    v_obd_byp_clutch_flags = uVar1 & 0xf7ff | ((uVar4 & 0x40) >> 6) << 0xb;
  }
  return uVar7;
}


/* ---- disassembly ----
09c2ce  mov [-r0],r9
09c2d0  mov [-r0],r8
09c2d2  mov [-r0],r6
09c2d4  calls 0x09c470
09c2d8  jb 0xfdf4.0x3,0x09c37e
09c2dc  jnb 0xfdaa.0xe,0x09c37e
09c2e0  jb 0xfd14.0x2,0x09c37e
09c2e4  mov r8,#0x10
09c2e8  mov r4,0xc946
09c2ec  shr r4,#0x6
09c2ee  and r4,#0x1
09c2f0  mov r5,#0x0
09c2f2  bmov r5.0x0,0xfd12.0xe
09c2f6  cmp r5,r4
09c2f8  jmpr cc_EQ,0x09c2fe
09c2fa  bset 0xfd12.0xd
09c2fc  jmpr cc_UC,0x09c30a
09c2fe  LAB_09c2fe: movb RL4,0xe39e
09c302  cmpb RL4,0x18f4
09c306  jmpr cc_NC,0x09c30a
09c308  bclr 0xfd12.0xd
09c30a  LAB_09c30a: mov r4,0xc946
09c30e  shr r4,#0x6
09c310  and r4,#0x1
09c312  cmp r4,#0x0
09c314  bmovn 0xff10.0x6,0xff10.0x3
09c318  bmov 0xfd12.0xe,0xff10.0x6
09c31c  calls 0x09c436
09c320  mov r4,0x6402
09c324  mov r5,[r4]
09c326  and r5,#0xf
09c32a  movb RL6,RL5
09c32c  jnb 0xfd12.0xf,0x09c36e
09c330  jnb 0xfd14.0x0,0x09c366
09c334  jb 0xfd14.0x1,0x09c342
09c338  bset 0xfd14.0x1
09c33a  bclr r9.0x0
09c33c  movbz r5,RL6
09c33e  or r8,r5
09c340  jmpr cc_UC,0x09c382
09c342  LAB_09c342: movbz r12,0xe00f
09c346  mov r13,#0x1
09c348  calls 0x099064
09c34c  movb 0xe00f,RL4
09c350  cmpb RL4,#0x0
09c352  jmpr cc_NE,0x09c35e
09c354  bclr 0xfd14.0x0
09c356  mov r8,#0x11
09c35a  bset r9.0x0
09c35c  jmpr cc_UC,0x09c382
09c35e  LAB_09c35e: bclr r9.0x0
09c360  movbz r4,RL6
09c362  or r8,r4
09c364  jmpr cc_UC,0x09c382
09c366  LAB_09c366: bclr r9.0x0
09c368  movbz r4,RL6
09c36a  or r8,r4
09c36c  jmpr cc_UC,0x09c382
09c36e  LAB_09c36e: jnb 0xfd12.0xd,0x09c376
09c372  bset r9.0x0
09c374  jmpr cc_UC,0x09c382
09c376  LAB_09c376: bclr r9.0x0
09c378  movbz r4,RL6
09c37a  or r8,r4
09c37c  jmpr cc_UC,0x09c382
09c37e  LAB_09c37e: mov r8,#0x0
09c380  bset r9.0x0
09c382  LAB_09c382: jnb r9.0x0,0x09c3fe
09c386  mov r4,#0x10
09c38a  and r4,r8
09c38c  shr r4,#0x4
09c38e  mov r5,0x6402
09c392  and r4,#0x1
09c394  shl r4,#0x4
09c396  mov r2,[r5]
09c398  and r2,#0xffef
09c39c  or r2,r4
09c39e  shr r4,#0x4
09c3a0  mov [r5],r2
09c3a2  cmp r4,#0x0
09c3a4  jmpr cc_EQ,0x09c3e6
09c3a6  jmpr cc_UC,0x09c3a8
09c3a8  LAB_09c3a8: mov r4,0x6402
09c3ac  mov r5,[r4]
09c3ae  jnb r5.0x9,0x09c3c2
09c3b2  jmpr cc_UC,0x09c3b4
09c3b4  LAB_09c3b4: mov r4,#0xf
09c3b6  and r4,r8
09c3b8  cmp r4,#0x0
09c3ba  jmpr cc_NE,0x09c3c2
09c3bc  jmpr cc_UC,0x09c3be
09c3be  LAB_09c3be: movb RL4,#0x0
09c3c0  jmpr cc_UC,0x09c3e2
09c3c2  LAB_09c3c2: movbz r4,0x1704
09c3c6  mov [-r0],r4
09c3c8  mov r12,#0x17
09c3cc  mov r13,r8
09c3ce  movbz r14,0x1719
09c3d2  movbz r15,0x176f
09c3d6  calls 0x0ae28c
09c3da  add r0,#0x2
09c3dc  movb RL4,#0x0
09c3de  bmov r4.0x0,0xff10.0x6
09c3e2  LAB_09c3e2: movbs r4,RL4
09c3e4  jmpr cc_UC,0x09c3f2
09c3e6  LAB_09c3e6: mov r4,0x6402
09c3ea  mov r5,[r4]
09c3ec  shr r5,#0x8
09c3ee  and r5,#0x1
09c3f0  mov r4,r5
09c3f2  LAB_09c3f2: cmp r4,#0x0
09c3f4  bmovn 0xff10.0x6,0xff10.0x3
09c3f8  bmov 0xfd12.0xc,0xff10.0x6
09c3fc  jmpr cc_UC,0x09c40e
09c3fe  LAB_09c3fe: mov r12,#0x17
09c402  mov r13,r8
09c404  mov r14,#0x1
09c406  calls 0x0ae4fc
09c40a  bmov 0xfd12.0xc,0xff10.0x6
09c40e  LAB_09c40e: jnb 0xfdaa.0xc,0x09c42e
09c412  jb 0xfd12.0xc,0x09c424
09c416  jmpr cc_UC,0x09c418
09c418  LAB_09c418: jb 0xfdf4.0x8,0x09c424
09c41c  jmpr cc_UC,0x09c41e
09c41e  LAB_09c41e: jb 0xfdf4.0xa,0x09c424
09c422  jmpr cc_UC,0x09c428
09c424  LAB_09c424: bset 0xff10.0x6
09c426  jmpr cc_UC,0x09c42a
09c428  LAB_09c428: bclr 0xff10.0x6
09c42a  LAB_09c42a: bmov 0xfd12.0xb,0xff10.0x6
09c42e  LAB_09c42e: mov r6,[r0+]
09c430  mov r8,[r0+]
09c432  mov r9,[r0+]
09c434  rets
*/
