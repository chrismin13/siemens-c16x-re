// kwp_ff_dtc_lookup @ 0a32de  (576 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Helper (kwp_svc_12_read_ff 0a12a2): searches DTC table 0xC3E0 for requested 16-bit DTC (0xF5E0)
   to confirm presence/eligibility for freeze-frame readout */

undefined2 kwp_ff_dtc_lookup(short param_1,ushort param_2,ushort param_3,ushort param_4)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  byte bVar4;
  undefined2 in_r4;
  undefined1 uVar8;
  short sVar5;
  ushort uVar6;
  ushort uVar7;
  char local_10;
  byte local_f;
  byte local_c;
  byte local_b;
  byte local_a;
  
  uVar8 = (undefined1)((ushort)in_r4 >> 8);
  local_10 = '\0';
  local_a = 0;
  _DAT_00f5e0 = param_1;
  *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 0;
  do {
    bVar4 = v_obd_dtc_slot_cnt;
    if (bVar4 <= local_a) {
LAB_0a350e:
      return CONCAT11(uVar8,local_10);
    }
    sVar3 = (ushort)local_a * 10;
    sVar1 = *(short *)((uint3)(sVar3 + 0xc3ecU & 0x3fff) + 0xf0000);
    uVar7 = *(ushort *)((uint3)(sVar3 + 0xc3eeU & 0x3fff) + 0xf0000);
    uVar2 = sVar3 + 0xc3ee;
    if (((((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x400) != 0) ||
         ((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x200) != 0)) ||
        ((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x100) != 0)) &&
       ((uVar7 = *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000), (uVar7 & 0x40) == 0 && (sVar1 != 0)
        ))) {
      if ((*(ushort *)((uint3)(ushort)(sVar1 * 10) + 0x9231e) & 0xf) == 3) {
        if (sVar1 == 0x79) {
          uVar7 = v_obd_misf_cyl_conf;
        }
        else if (sVar1 == 0x7a) {
          uVar7 = DAT_00c64c;
        }
        else {
          uVar7 = DAT_00c64e;
        }
        if (((uVar7 & 0x1000) == 0) || (param_1 != DAT_0f0d24)) {
          if (((uVar7 & 0x2000) == 0) || (param_1 != DAT_0f0d22)) {
            local_b = 0;
            do {
              uVar6 = (ushort)local_b;
              if (((1 << uVar6 & uVar7) != 0) &&
                 (uVar6 = (ushort)local_b << 1, param_1 == *(short *)((uint3)local_b * 2 + 0xf0d1a))
                 ) {
                uVar8 = (undefined1)(uVar6 >> 8);
                local_10 = '\x01';
                break;
              }
              uVar8 = (undefined1)(uVar6 >> 8);
              local_b = local_b + 1;
            } while (local_b < 4);
          }
          else {
            uVar8 = (undefined1)((uVar7 & 0x2000) >> 8);
            local_10 = '\x01';
          }
        }
        else {
          uVar8 = (undefined1)((uVar7 & 0x1000) >> 8);
          local_10 = '\x01';
        }
      }
      else {
        local_c = 0;
        do {
          if ((*(ushort *)((uint3)(sVar3 + 0xc3eeU & 0x3fff) + 0xf0000) >> 0xc &
              1 << (ushort)local_c) == 0) {
            sVar5 = 0;
          }
          else {
            sVar5 = (ushort)local_c * 2;
            if (param_1 == *(short *)(*(short *)((uint3)(ushort)(sVar1 * 10) + 0x9231a) + sVar5)) {
              uVar8 = (undefined1)((ushort)sVar5 >> 8);
              local_10 = '\x01';
              break;
            }
          }
          uVar8 = (undefined1)((ushort)sVar5 >> 8);
          local_c = local_c + 1;
        } while (local_c < 4);
      }
      uVar7 = CONCAT11(uVar8,local_10);
      if (local_10 == '\x01') {
        uVar7 = *(byte *)((uint3)(param_3 & 0x3fff) + 0xf0000) + 2;
        if (uVar7 < (param_2 & 0xff)) {
          local_f = (byte)((ushort)*(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) >> 0xc) |
                    (byte)((*(ushort *)
                             ((uint3)(*(ushort *)((uint3)(ushort)(sVar1 * 10) + 0x9231c) & 0x3fff) +
                             0xf0000) >> 6 & 1) << 4);
          if ((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x100) == 0) {
            if (((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x200) != 0) ||
               ((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x400) != 0)) {
              local_f = local_f | 0x60;
            }
          }
          else {
            local_f = local_f | 0x20;
          }
          if ((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)(ushort)(sVar1 * 10) + 0x9231a)
                                                   + 0x10U & 0x3fff) + 0xf0000) & 0xf) + 0xf0cbe) &
              0xc) != 0) {
            local_f = local_f | 0x80;
          }
          *(undefined1 *)((uint3)(param_4 & 0x3fff) + 0xf0000) = DAT_00f5e1;
          *(undefined1 *)((uint3)(param_4 + 1 & 0x3fff) + 0xf0000) = DAT_00f5e0;
          uVar8 = (undefined1)(param_4 + 1 >> 8);
          *(byte *)((uint3)(param_4 + 2 & 0x3fff) + 0xf0000) = local_f;
          *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) + '\x03';
        }
        else {
          uVar8 = (undefined1)(uVar7 >> 8);
          local_10 = '\x02';
        }
        goto LAB_0a350e;
      }
    }
    uVar8 = (undefined1)(uVar7 >> 8);
    local_a = local_a + 1;
  } while( true );
}


/* ---- disassembly ----
0a32de  mov [-r0],r9
0a32e0  mov [-r0],r8
0a32e2  mov [-r0],r7
0a32e4  mov [-r0],r6
0a32e6  sub r0,#0x8
0a32ea  mov 0xf5e0,r12
0a32ee  movb RL4,#0x0
0a32f0  movb [r0],RL4
0a32f2  movb RL5,#0x0
0a32f4  movb [r0+#0x6],RL5
0a32f8  movb RL3,#0x0
0a32fa  movb [r14],RL3
0a32fc  jmpa cc_UC,0x0a3502
0a3300  LAB_0a3300: mov r6,#0xc3ea
0a3304  movb RL4,[r0+#0x6]
0a3308  movbz r4,RL4
0a330a  mov r5,r4
0a330c  shl r5,#0x2
0a330e  add r5,r4
0a3310  shl r5,#0x1
0a3312  add r6,r5
0a3314  mov r7,[r6+#0x2]
0a3318  mov r1,r6
0a331a  add r1,#0x4
0a331c  mov r4,[r1]
0a331e  mov [r0+#0x2],r4
0a3322  mov r2,r6
0a3324  add r2,#0x4
0a3326  mov r5,[r2]
0a3328  jb r5.0xa,0x0a333c
0a332c  mov r5,[r2]
0a332e  jb r5.0x9,0x0a333c
0a3332  mov r5,[r2]
0a3334  jb r5.0x8,0x0a333c
0a3338  jmpa cc_UC,0x0a34f8
0a333c  LAB_0a333c: mov r4,[r2]
0a333e  jnb r4.0x6,0x0a3346
0a3342  jmpa cc_UC,0x0a34f8
0a3346  LAB_0a3346: cmp r7,#0x0
0a3348  jmpa cc_EQ,0x0a34f8
0a334c  mov r4,r7
0a334e  shl r4,#0x2
0a3350  add r4,r7
0a3352  shl r4,#0x1
0a3354  mov r9,[r4+#0x631e]
0a3358  and r9,#0xf
0a335c  cmp r9,#0x3
0a335e  jmpr cc_EQ,0x0a33b6
0a3360  mov r4,[r1]
0a3362  mov [r0+#0x2],r4
0a3366  movb RL4,#0x0
0a3368  movb [r0+#0x4],RL4
0a336c  LAB_0a336c: mov r4,[r0+#0x2]
0a3370  shr r4,#0xc
0a3372  and r4,#0xf
0a3376  movb RL5,[r0+#0x4]
0a337a  movbz r5,RL5
0a337c  mov r3,#0x1
0a337e  shl r3,r5
0a3380  and r4,r3
0a3382  cmp r4,#0x0
0a3384  jmpr cc_EQ,0x0a33a6
0a3386  mov r4,r7
0a3388  shl r4,#0x2
0a338a  add r4,r7
0a338c  shl r4,#0x1
0a338e  mov r3,[r4+#0x631a]
0a3392  movb RL4,[r0+#0x4]
0a3396  movbz r4,RL4
0a3398  shl r4,#0x1
0a339a  add r3,r4
0a339c  cmp r12,[r3]
0a339e  jmpr cc_NE,0x0a33a6
0a33a0  movb RL4,#0x1
0a33a2  movb [r0],RL4
0a33a4  jmpr cc_UC,0x0a3438
0a33a6  LAB_0a33a6: movb RL4,[r0+#0x4]
0a33aa  addb RL4,#0x1
0a33ac  movb [r0+#0x4],RL4
0a33b0  cmpb RL4,#0x4
0a33b2  jmpr cc_C,0x0a336c
0a33b4  jmpr cc_UC,0x0a3438
0a33b6  LAB_0a33b6: cmp r7,#0x79
0a33ba  jmpr cc_NE,0x0a33c2
0a33bc  mov r8,0xc64a
0a33c0  jmpr cc_UC,0x0a33d2
0a33c2  LAB_0a33c2: cmp r7,#0x7a
0a33c6  jmpr cc_NE,0x0a33ce
0a33c8  mov r8,0xc64c
0a33cc  jmpr cc_UC,0x0a33d2
0a33ce  LAB_0a33ce: mov r8,0xc64e
0a33d2  LAB_0a33d2: mov r4,#0x1000
0a33d6  and r4,r8
0a33d8  cmp r4,#0x0
0a33da  jmpr cc_EQ,0x0a33e8
0a33dc  cmp r12,0xd24
0a33e0  jmpr cc_NE,0x0a33e8
0a33e2  movb RL4,#0x1
0a33e4  movb [r0],RL4
0a33e6  jmpr cc_UC,0x0a3438
0a33e8  LAB_0a33e8: mov r4,#0x2000
0a33ec  and r4,r8
0a33ee  cmp r4,#0x0
0a33f0  jmpr cc_EQ,0x0a33fe
0a33f2  cmp r12,0xd22
0a33f6  jmpr cc_NE,0x0a33fe
0a33f8  movb RL4,#0x1
0a33fa  movb [r0],RL4
0a33fc  jmpr cc_UC,0x0a3438
0a33fe  LAB_0a33fe: movb RL4,#0x0
0a3400  movb [r0+#0x5],RL4
0a3404  LAB_0a3404: movb RL4,[r0+#0x5]
0a3408  movbz r4,RL4
0a340a  mov r5,#0x1
0a340c  shl r5,r4
0a340e  and r5,r8
0a3410  cmp r5,#0x0
0a3412  jmpr cc_EQ,0x0a342a
0a3414  movb RL4,[r0+#0x5]
0a3418  movbz r4,RL4
0a341a  shl r4,#0x1
0a341c  mov r5,[r4+#0xd1a]
0a3420  cmp r12,r5
0a3422  jmpr cc_NE,0x0a342a
0a3424  movb RL4,#0x1
0a3426  movb [r0],RL4
0a3428  jmpr cc_UC,0x0a3438
0a342a  LAB_0a342a: movb RL4,[r0+#0x5]
0a342e  addb RL4,#0x1
0a3430  movb [r0+#0x5],RL4
0a3434  cmpb RL4,#0x4
0a3436  jmpr cc_C,0x0a3404
0a3438  LAB_0a3438: movb RL4,[r0]
0a343a  cmpb RL4,#0x1
0a343c  jmpr cc_NE,0x0a34f8
0a343e  movb RL5,[r14]
0a3440  movbz r4,RL5
0a3442  add r4,#0x2
0a3444  mov r5,r13
0a3446  movbz r5,RL5
0a3448  cmp r4,r5
0a344a  jmpr cc_SGE,0x0a34f2
0a344c  mov r4,[r2]
0a344e  shr r4,#0xc
0a3450  and r4,#0xf
0a3454  movb [r0+#0x1],RL4
0a3458  mov r4,r7
0a345a  shl r4,#0x2
0a345c  add r4,r7
0a345e  shl r4,#0x1
0a3460  mov r5,[r4+#0x631c]
0a3464  mov r4,[r5]
0a3466  shr r4,#0x6
0a3468  and r4,#0x1
0a346a  shl r4,#0x4
0a346c  movb RL5,[r0+#0x1]
0a3470  orb RL5,RL4
0a3472  movb [r0+#0x1],RL5
0a3476  mov r4,[r2]
0a3478  jnb r4.0x8,0x0a3486
0a347c  orb RL5,#0x20
0a3480  movb [r0+#0x1],RL5
0a3484  jmpr cc_UC,0x0a349e
0a3486  LAB_0a3486: mov r4,[r2]
0a3488  jb r4.0x9,0x0a3492
0a348c  mov r4,[r2]
0a348e  jnb r4.0xa,0x0a349e
0a3492  LAB_0a3492: movb RL4,[r0+#0x1]
0a3496  orb RL4,#0x60
0a349a  movb [r0+#0x1],RL4
0a349e  LAB_0a349e: mov r4,r7
0a34a0  shl r4,#0x2
0a34a2  add r4,r7
0a34a4  shl r4,#0x1
0a34a6  mov r5,[r4+#0x631a]
0a34aa  movb RL4,[r5+#0x10]
0a34ae  movbz r4,RL4
0a34b0  and r4,#0xf
0a34b4  movb RL5,[r4+#0xcbe]
0a34b8  movb [r0+#0x7],RL5
0a34bc  andb RL5,#0xc
0a34c0  cmpb RL5,#0x0
0a34c2  jmpr cc_EQ,0x0a34d0
0a34c4  movb RL4,[r0+#0x1]
0a34c8  orb RL4,#0x80
0a34cc  movb [r0+#0x1],RL4
0a34d0  LAB_0a34d0: mov r4,r15
0a34d2  add r15,#0x1
0a34d4  movb [r4],0xf5e1
0a34d8  mov r4,r15
0a34da  add r15,#0x1
0a34dc  movb [r4],0xf5e0
0a34e0  movb RL4,[r0+#0x1]
0a34e4  mov r5,r15
0a34e6  add r15,#0x1
0a34e8  movb [r5],RL4
0a34ea  movb RL4,[r14]
0a34ec  addb RL4,#0x3
0a34ee  movb [r14],RL4
0a34f0  jmpr cc_UC,0x0a350e
0a34f2  LAB_0a34f2: movb RL4,#0x2
0a34f4  movb [r0],RL4
0a34f6  jmpr cc_UC,0x0a350e
0a34f8  LAB_0a34f8: movb RL4,[r0+#0x6]
0a34fc  addb RL4,#0x1
0a34fe  movb [r0+#0x6],RL4
0a3502  LAB_0a3502: movb RL4,[r0+#0x6]
0a3506  cmpb RL4,0xc3d0
0a350a  jmpa cc_C,0x0a3300
0a350e  LAB_0a350e: movb RL4,[r0]
0a3510  add r0,#0x8
0a3514  mov r6,[r0+]
0a3516  mov r7,[r0+]
0a3518  mov r8,[r0+]
0a351a  mov r9,[r0+]
0a351c  rets
*/
