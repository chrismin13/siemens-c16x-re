// kwp_selftest_dtc_pack @ 0a351e  (764 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Helper (kwp_svc_33_routine_res 0a1cfa): scans DTC table 0xC3E0 for KOEO/KOER on-demand self-test
   faults (type 3 in 0x9231E) and packs result list for KWP $73 */

undefined2 kwp_selftest_dtc_pack(ushort param_1,ushort param_2,ushort param_3)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  byte bVar4;
  undefined1 uVar6;
  ushort uVar5;
  ushort uVar7;
  ushort uVar8;
  bool bVar9;
  ushort uVar10;
  char local_14;
  byte local_e;
  byte local_d;
  byte local_c;
  
  local_14 = '\0';
  local_e = 0;
  uVar6 = 0xc3;
  *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0;
  uVar10 = param_3;
  for (; bVar4 = v_obd_dtc_slot_cnt, local_e < bVar4; local_e = local_e + 1) {
    sVar3 = (ushort)local_e * 10;
    uVar5 = sVar3 + 0xc3ea;
    uVar8 = sVar3 + 0xc3ee;
    if (((((*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) & 0x400) != 0) ||
         ((*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) & 0x200) != 0)) ||
        ((*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) & 0x100) != 0)) &&
       (uVar5 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000), (uVar5 & 0x40) == 0)) {
      sVar1 = *(short *)((uint3)(sVar3 + 0xc3ecU & 0x3fff) + 0xf0000);
      if ((*(ushort *)((uint3)(ushort)(sVar1 * 10) + 0x9231e) & 0xf) == 3) {
        if (sVar1 == 0x79) {
          uVar5 = v_obd_misf_cyl_conf;
        }
        else if (sVar1 == 0x7a) {
          uVar5 = DAT_00c64c;
        }
        else {
          uVar5 = DAT_00c64e;
        }
        if ((uVar5 & 0x1000) != 0) {
          _DAT_00f5e0 = DAT_0f0d24;
        }
        bVar9 = false;
        uVar8 = param_3;
        while ((uVar8 <= uVar10 - 2 && (!bVar9))) {
          uVar7 = uVar8 + 1;
          if (*(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) == DAT_00f5e1) {
            uVar8 = uVar8 + 2;
            if (*(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) == DAT_00f5e0) {
              bVar9 = true;
            }
          }
          else {
            uVar8 = uVar8 + 2;
          }
        }
        if ((!bVar9) && (*(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000) + 1 < (param_1 & 0xff))) {
          uVar8 = uVar10 + 1;
          *(char *)((uint3)(uVar10 & 0x3fff) + 0xf0000) = DAT_00f5e1;
          uVar10 = uVar10 + 2;
          *(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = DAT_00f5e0;
          *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x02';
        }
        if ((uVar5 & 0x2000) != 0) {
          _DAT_00f5e0 = DAT_0f0d22;
        }
        bVar9 = false;
        uVar8 = param_3;
        while ((uVar8 <= uVar10 - 2 && (!bVar9))) {
          uVar7 = uVar8 + 1;
          if (*(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) == DAT_00f5e1) {
            uVar8 = uVar8 + 2;
            if (*(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) == DAT_00f5e0) {
              bVar9 = true;
            }
          }
          else {
            uVar8 = uVar8 + 2;
          }
        }
        if (bVar9) {
          local_14 = '\x01';
        }
        else if (*(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000) + 1 < (param_1 & 0xff)) {
          uVar8 = uVar10 + 1;
          *(char *)((uint3)(uVar10 & 0x3fff) + 0xf0000) = DAT_00f5e1;
          uVar10 = uVar10 + 2;
          *(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = DAT_00f5e0;
          *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x02';
          local_14 = '\x01';
        }
        else {
          local_14 = '\x02';
        }
        local_c = 0;
        do {
          uVar8 = (ushort)local_c;
          if ((1 << uVar8 & uVar5) != 0) {
            uVar2 = *(undefined2 *)((uint3)local_c * 2 + 0xf0d1a);
            bVar9 = false;
            uVar8 = param_3;
            while( true ) {
              DAT_00f5e1 = (char)((ushort)uVar2 >> 8);
              if ((uVar10 - 2 < uVar8) || (bVar9)) break;
              uVar7 = uVar8 + 1;
              if (*(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) == DAT_00f5e1) {
                uVar8 = uVar8 + 2;
                DAT_00f5e0 = (char)uVar2;
                if (*(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) == DAT_00f5e0) {
                  bVar9 = true;
                }
              }
              else {
                uVar8 = uVar8 + 2;
              }
            }
            _DAT_00f5e0 = uVar2;
            if (bVar9) {
              uVar8 = CONCAT11((char)(uVar10 - 2 >> 8),1);
              local_14 = '\x01';
            }
            else {
              uVar8 = *(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000) + 1;
              if ((param_1 & 0xff) <= uVar8) {
                uVar6 = (undefined1)(uVar8 >> 8);
                local_14 = '\x02';
                break;
              }
              uVar8 = uVar10 + 1;
              *(char *)((uint3)(uVar10 & 0x3fff) + 0xf0000) = DAT_00f5e1;
              _DAT_00f5e0 = uVar2;
              uVar10 = uVar10 + 2;
              *(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = DAT_00f5e0;
              *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
                   *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x02';
              uVar8 = CONCAT11((char)(uVar8 >> 8),1);
              local_14 = '\x01';
            }
          }
          uVar6 = (undefined1)(uVar8 >> 8);
          local_c = local_c + 1;
        } while (local_c < 4);
      }
      else {
        uVar5 = *(ushort *)((uint3)(sVar3 + 0xc3eeU & 0x3fff) + 0xf0000);
        local_d = 0;
        do {
          if ((uVar5 >> 0xc & 1 << (ushort)local_d) == 0) {
            uVar6 = 0;
          }
          else {
            uVar2 = *(undefined2 *)
                     ((uint3)(*(short *)((uint3)(ushort)(sVar1 * 10) + 0x9231a) +
                              (ushort)local_d * 2 & 0x3fff) + 0xf0000);
            bVar9 = false;
            uVar8 = param_3;
            while( true ) {
              DAT_00f5e1 = (char)((ushort)uVar2 >> 8);
              if ((uVar10 - 2 < uVar8) || (bVar9)) break;
              uVar7 = uVar8 + 1;
              if (*(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) == DAT_00f5e1) {
                uVar8 = uVar8 + 2;
                DAT_00f5e0 = (char)uVar2;
                if (*(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) == DAT_00f5e0) {
                  bVar9 = true;
                }
              }
              else {
                uVar8 = uVar8 + 2;
              }
            }
            _DAT_00f5e0 = uVar2;
            if (bVar9) {
              uVar6 = (undefined1)(uVar10 - 2 >> 8);
            }
            else {
              uVar8 = *(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000) + 1;
              if ((param_1 & 0xff) <= uVar8) {
                uVar6 = (undefined1)(uVar8 >> 8);
                local_14 = '\x02';
                break;
              }
              uVar8 = uVar10 + 1;
              *(char *)((uint3)(uVar10 & 0x3fff) + 0xf0000) = DAT_00f5e1;
              _DAT_00f5e0 = uVar2;
              uVar10 = uVar10 + 2;
              *(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = DAT_00f5e0;
              uVar6 = (undefined1)(uVar8 >> 8);
              *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
                   *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x02';
            }
          }
          local_14 = '\x01';
          local_d = local_d + 1;
        } while (local_d < 4);
      }
      uVar5 = CONCAT11(uVar6,local_14);
      if (local_14 == '\x02') break;
    }
    uVar6 = (undefined1)(uVar5 >> 8);
  }
  return CONCAT11(uVar6,local_14);
}


/* ---- disassembly ----
0a351e  mov [-r0],r9
0a3520  mov [-r0],r8
0a3522  mov [-r0],r7
0a3524  mov [-r0],r6
0a3526  sub r0,#0xc
0a352a  movb RL4,#0x0
0a352c  movb [r0],RL4
0a352e  movb RL5,#0x0
0a3530  movb [r0+#0x6],RL5
0a3534  mov r4,#0xc3ea
0a3538  mov [r0+#0x2],r4
0a353c  mov [r0+#0xa],r14
0a3540  movb RL4,#0x0
0a3542  movb [r13],RL4
0a3544  jmpa cc_UC,0x0a37fe
0a3548  LAB_0a3548: mov r4,#0xc3ea
0a354c  movb RL5,[r0+#0x6]
0a3550  movbz r5,RL5
0a3552  mov r2,r5
0a3554  shl r2,#0x2
0a3556  add r2,r5
0a3558  shl r2,#0x1
0a355a  add r4,r2
0a355c  mov [r0+#0x2],r4
0a3560  mov r1,r4
0a3562  add r1,#0x4
0a3564  mov r5,[r1]
0a3566  jb r5.0xa,0x0a357a
0a356a  mov r5,[r1]
0a356c  jb r5.0x9,0x0a357a
0a3570  mov r5,[r1]
0a3572  jb r5.0x8,0x0a357a
0a3576  jmpa cc_UC,0x0a37f4
0a357a  LAB_0a357a: mov r4,[r1]
0a357c  jnb r4.0x6,0x0a3584
0a3580  jmpa cc_UC,0x0a37f4
0a3584  LAB_0a3584: movb RL4,#0x1
0a3586  movb [r0],RL4
0a3588  mov r4,[r0+#0x2]
0a358c  mov r7,[r4+#0x2]
0a3590  mov r1,r4
0a3592  add r1,#0x4
0a3594  mov r5,[r1]
0a3596  mov [r0+#0x4],r5
0a359a  mov r2,r7
0a359c  shl r2,#0x2
0a359e  add r2,r7
0a35a0  shl r2,#0x1
0a35a2  mov r15,[r2+#0x631e]
0a35a6  and r15,#0xf
0a35aa  cmp r15,#0x3
0a35ac  jmpr cc_EQ,0x0a3664
0a35ae  mov r2,[r1]
0a35b0  mov [r0+#0x4],r2
0a35b4  movb RL4,#0x0
0a35b6  movb [r0+#0x7],RL4
0a35ba  LAB_0a35ba: mov r4,[r0+#0x4]
0a35be  shr r4,#0xc
0a35c0  and r4,#0xf
0a35c4  movb RL5,[r0+#0x7]
0a35c8  movbz r5,RL5
0a35ca  mov r2,#0x1
0a35cc  shl r2,r5
0a35ce  and r4,r2
0a35d0  cmp r4,#0x0
0a35d2  jmpr cc_EQ,0x0a3652
0a35d4  mov r4,r7
0a35d6  shl r4,#0x2
0a35d8  add r4,r7
0a35da  shl r4,#0x1
0a35dc  mov r5,[r4+#0x631a]
0a35e0  movb RL4,[r0+#0x7]
0a35e4  movbz r4,RL4
0a35e6  shl r4,#0x1
0a35e8  add r5,r4
0a35ea  mov 0xf5e0,[r5]
0a35ee  mov r6,[r0+#0xa]
0a35f2  bclr r9.0x0
0a35f4  jmpr cc_UC,0x0a360c
0a35f6  LAB_0a35f6: movb RL4,[r6+]
0a35f8  cmpb RL4,0xf5e1
0a35fc  jmpr cc_NE,0x0a360a
0a35fe  movb RL4,[r6+]
0a3600  cmpb RL4,0xf5e0
0a3604  jmpr cc_NE,0x0a360c
0a3606  bset r9.0x0
0a3608  jmpr cc_UC,0x0a360c
0a360a  LAB_0a360a: add r6,#0x1
0a360c  LAB_0a360c: mov r4,r14
0a360e  sub r4,#0x2
0a3610  cmp r6,r4
0a3612  jmpr cc_UGT,0x0a3618
0a3614  jnb r9.0x0,0x0a35f6
0a3618  LAB_0a3618: jb r9.0x0,0x0a364e
0a361c  movb RL4,[r13]
0a361e  movbz r4,RL4
0a3620  add r4,#0x1
0a3622  mov r5,r12
0a3624  movbz r5,RL5
0a3626  cmp r4,r5
0a3628  jmpr cc_SLT,0x0a3632
0a362a  movb RL4,#0x2
0a362c  movb [r0],RL4
0a362e  jmpa cc_UC,0x0a37ee
0a3632  LAB_0a3632: mov r4,r14
0a3634  add r14,#0x1
0a3636  movb [r4],0xf5e1
0a363a  mov r4,r14
0a363c  add r14,#0x1
0a363e  movb [r4],0xf5e0
0a3642  movb RL4,[r13]
0a3644  addb RL4,#0x2
0a3646  movb [r13],RL4
0a3648  movb RL4,#0x1
0a364a  movb [r0],RL4
0a364c  jmpr cc_UC,0x0a3652
0a364e  LAB_0a364e: movb RL4,#0x1
0a3650  movb [r0],RL4
0a3652  LAB_0a3652: movb RL4,[r0+#0x7]
0a3656  addb RL4,#0x1
0a3658  movb [r0+#0x7],RL4
0a365c  cmpb RL4,#0x4
0a365e  jmpr cc_C,0x0a35ba
0a3660  jmpa cc_UC,0x0a37ee
0a3664  LAB_0a3664: cmp r7,#0x79
0a3668  jmpr cc_NE,0x0a3670
0a366a  mov r8,0xc64a
0a366e  jmpr cc_UC,0x0a3680
0a3670  LAB_0a3670: cmp r7,#0x7a
0a3674  jmpr cc_NE,0x0a367c
0a3676  mov r8,0xc64c
0a367a  jmpr cc_UC,0x0a3680
0a367c  LAB_0a367c: mov r8,0xc64e
0a3680  LAB_0a3680: mov r4,#0x1000
0a3684  and r4,r8
0a3686  cmp r4,#0x0
0a3688  jmpr cc_EQ,0x0a3692
0a368a  mov r4,0xd24
0a368e  mov 0xf5e0,r4
0a3692  LAB_0a3692: mov r6,[r0+#0xa]
0a3696  bclr r9.0x0
0a3698  jmpr cc_UC,0x0a36b0
0a369a  LAB_0a369a: movb RL4,[r6+]
0a369c  cmpb RL4,0xf5e1
0a36a0  jmpr cc_NE,0x0a36ae
0a36a2  movb RL4,[r6+]
0a36a4  cmpb RL4,0xf5e0
0a36a8  jmpr cc_NE,0x0a36b0
0a36aa  bset r9.0x0
0a36ac  jmpr cc_UC,0x0a36b0
0a36ae  LAB_0a36ae: add r6,#0x1
0a36b0  LAB_0a36b0: mov r4,r14
0a36b2  sub r4,#0x2
0a36b4  cmp r6,r4
0a36b6  jmpr cc_UGT,0x0a36bc
0a36b8  jnb r9.0x0,0x0a369a
0a36bc  LAB_0a36bc: jb r9.0x0,0x0a36e4
0a36c0  movb RL4,[r13]
0a36c2  movbz r4,RL4
0a36c4  add r4,#0x1
0a36c6  mov r5,r12
0a36c8  movbz r5,RL5
0a36ca  cmp r4,r5
0a36cc  jmpr cc_SGE,0x0a36e4
0a36ce  mov r4,r14
0a36d0  add r14,#0x1
0a36d2  movb [r4],0xf5e1
0a36d6  mov r4,r14
0a36d8  add r14,#0x1
0a36da  movb [r4],0xf5e0
0a36de  movb RL4,[r13]
0a36e0  addb RL4,#0x2
0a36e2  movb [r13],RL4
0a36e4  LAB_0a36e4: mov r4,#0x2000
0a36e8  and r4,r8
0a36ea  cmp r4,#0x0
0a36ec  jmpr cc_EQ,0x0a36f6
0a36ee  mov r4,0xd22
0a36f2  mov 0xf5e0,r4
0a36f6  LAB_0a36f6: mov r6,[r0+#0xa]
0a36fa  bclr r9.0x0
0a36fc  jmpr cc_UC,0x0a3714
0a36fe  LAB_0a36fe: movb RL4,[r6+]
0a3700  cmpb RL4,0xf5e1
0a3704  jmpr cc_NE,0x0a3712
0a3706  movb RL4,[r6+]
0a3708  cmpb RL4,0xf5e0
0a370c  jmpr cc_NE,0x0a3714
0a370e  bset r9.0x0
0a3710  jmpr cc_UC,0x0a3714
0a3712  LAB_0a3712: add r6,#0x1
0a3714  LAB_0a3714: mov r4,r14
0a3716  sub r4,#0x2
0a3718  cmp r6,r4
0a371a  jmpr cc_UGT,0x0a3720
0a371c  jnb r9.0x0,0x0a36fe
0a3720  LAB_0a3720: jb r9.0x0,0x0a3754
0a3724  movb RL4,[r13]
0a3726  movbz r4,RL4
0a3728  add r4,#0x1
0a372a  mov r5,r12
0a372c  movbz r5,RL5
0a372e  cmp r4,r5
0a3730  jmpr cc_SGE,0x0a374e
0a3732  mov r4,r14
0a3734  add r14,#0x1
0a3736  movb [r4],0xf5e1
0a373a  mov r4,r14
0a373c  add r14,#0x1
0a373e  movb [r4],0xf5e0
0a3742  movb RL4,[r13]
0a3744  addb RL4,#0x2
0a3746  movb [r13],RL4
0a3748  movb RL4,#0x1
0a374a  movb [r0],RL4
0a374c  jmpr cc_UC,0x0a3758
0a374e  LAB_0a374e: movb RL4,#0x2
0a3750  movb [r0],RL4
0a3752  jmpr cc_UC,0x0a3758
0a3754  LAB_0a3754: movb RL4,#0x1
0a3756  movb [r0],RL4
0a3758  LAB_0a3758: movb RL4,#0x0
0a375a  movb [r0+#0x8],RL4
0a375e  LAB_0a375e: movb RL4,[r0+#0x8]
0a3762  movbz r4,RL4
0a3764  mov r5,#0x1
0a3766  shl r5,r4
0a3768  and r5,r8
0a376a  cmp r5,#0x0
0a376c  jmpr cc_EQ,0x0a37e0
0a376e  movb RL4,[r0+#0x8]
0a3772  movbz r4,RL4
0a3774  shl r4,#0x1
0a3776  mov r5,[r4+#0xd1a]
0a377a  mov 0xf5e0,r5
0a377e  mov r6,[r0+#0xa]
0a3782  bclr r9.0x0
0a3784  jmpr cc_UC,0x0a379c
0a3786  LAB_0a3786: movb RL4,[r6+]
0a3788  cmpb RL4,0xf5e1
0a378c  jmpr cc_NE,0x0a379a
0a378e  movb RL4,[r6+]
0a3790  cmpb RL4,0xf5e0
0a3794  jmpr cc_NE,0x0a379c
0a3796  bset r9.0x0
0a3798  jmpr cc_UC,0x0a379c
0a379a  LAB_0a379a: add r6,#0x1
0a379c  LAB_0a379c: mov r4,r14
0a379e  sub r4,#0x2
0a37a0  cmp r6,r4
0a37a2  jmpr cc_UGT,0x0a37a8
0a37a4  jnb r9.0x0,0x0a3786
0a37a8  LAB_0a37a8: jb r9.0x0,0x0a37dc
0a37ac  movb RL4,[r13]
0a37ae  movbz r4,RL4
0a37b0  add r4,#0x1
0a37b2  mov r5,r12
0a37b4  movbz r5,RL5
0a37b6  cmp r4,r5
0a37b8  jmpr cc_SLT,0x0a37c0
0a37ba  movb RL4,#0x2
0a37bc  movb [r0],RL4
0a37be  jmpr cc_UC,0x0a37ee
0a37c0  LAB_0a37c0: mov r4,r14
0a37c2  add r14,#0x1
0a37c4  movb [r4],0xf5e1
0a37c8  mov r4,r14
0a37ca  add r14,#0x1
0a37cc  movb [r4],0xf5e0
0a37d0  movb RL4,[r13]
0a37d2  addb RL4,#0x2
0a37d4  movb [r13],RL4
0a37d6  movb RL4,#0x1
0a37d8  movb [r0],RL4
0a37da  jmpr cc_UC,0x0a37e0
0a37dc  LAB_0a37dc: movb RL4,#0x1
0a37de  movb [r0],RL4
0a37e0  LAB_0a37e0: movb RL4,[r0+#0x8]
0a37e4  addb RL4,#0x1
0a37e6  movb [r0+#0x8],RL4
0a37ea  cmpb RL4,#0x4
0a37ec  jmpr cc_C,0x0a375e
0a37ee  LAB_0a37ee: movb RL4,[r0]
0a37f0  cmpb RL4,#0x2
0a37f2  jmpr cc_EQ,0x0a380a
0a37f4  LAB_0a37f4: movb RL4,[r0+#0x6]
0a37f8  addb RL4,#0x1
0a37fa  movb [r0+#0x6],RL4
0a37fe  LAB_0a37fe: movb RL4,[r0+#0x6]
0a3802  cmpb RL4,0xc3d0
0a3806  jmpa cc_C,0x0a3548
0a380a  LAB_0a380a: movb RL4,[r0]
0a380c  add r0,#0xc
0a3810  mov r6,[r0+]
0a3812  mov r7,[r0+]
0a3814  mov r8,[r0+]
0a3816  mov r9,[r0+]
0a3818  rets
*/
