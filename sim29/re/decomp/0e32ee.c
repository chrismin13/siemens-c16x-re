// can2_drv_api @ 0e32ee  (578 bytes)

/* CAN2 message layer (state v_can2_drv_state 0xE54A: 0 off, 0x20 on; msg states 0xE3FB[5]): codes
   0x17 on, 0x18 off, 0x26 queued tx, 0x27 direct tx, 0x28 read rx, 0x29 status, 0x0F rx cb, 0x10 tx
   cb; table 0x9031C (S75 09b834) */

undefined1 can2_drv_api(ushort param_1)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  undefined1 uVar6;
  
  uVar6 = 0;
  sVar1 = v_can2_drv_state;
  if (sVar1 == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) == '\x17') {
      v_can2_drv_state = 0x20;
    }
    else {
      cVar2 = DAT_00e3fa;
      DAT_00e3fa = cVar2 + '\x01';
    }
  }
  else if (sVar1 == 0x20) {
    cVar2 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
    if (cVar2 == '\x18') {
      can2_msgstate_clear();
    }
    else if (cVar2 == '&') {
      DAT_00e538 = 0x13;
      DAT_00e53a = *(undefined2 *)
                    ((uint3)((ushort)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) * 0xc) +
                    0x90326);
      DAT_00e53c = *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000);
      param_1 = param_1 + 4;
      DAT_00e53e = *(undefined2 *)((uint3)(param_1 & 0x3fff) + 0xf0000);
      if (*(char *)((uint3)(*(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) + 2U & 0x3fff) + 0xf0000
                   ) == '\x01') {
        uVar5 = DAT_00e53a;
        *(undefined2 *)
         ((uint3)(*(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) + 0xcU & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
        *(undefined2 *)
         ((uint3)(*(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) + 0xeU & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(uVar5 + 2 & 0x3fff) + 0xf0000);
      }
      uVar6 = can2_hw_request(0xe538);
    }
    else if (cVar2 == '\'') {
      uVar5 = (ushort)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
      (&DAT_00e3fb)[uVar5] = 4;
      DAT_00e538 = 0x12;
      DAT_00e53a = *(undefined2 *)((uint3)(uVar5 * 0xc) + 0x90326);
      DAT_00e53c = *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000);
      can2_memcpy_thunk(0xe53d,param_1 + 4,*(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000))
      ;
      uVar6 = can2_hw_request(0xe538);
    }
    else if (cVar2 == '(') {
      uVar5 = (ushort)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
      if (*(char *)((uint3)(uVar5 + 0xe3fb & 0x3fff) + 0xf0000) == '\0') {
        cVar2 = DAT_00e3fa;
        DAT_00e3fa = cVar2 + '\x01';
      }
      else {
        *(undefined1 *)((uint3)(uVar5 + 0xe3fb & 0x3fff) + 0xf0000) = 2;
        uVar4 = uVar5 * 10 + 0xe54c;
        *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
        can2_memcpy_thunk(param_1 + 4,uVar5 * 10 + -0x1ab3,
                          *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000));
      }
    }
    else if (cVar2 == ')') {
      *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) =
           (&DAT_00e3fb)[*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000)];
    }
    else if (cVar2 == '\x10') {
      bVar3 = *(byte *)((uint3)(*(ushort *)
                                 ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 6U &
                                         0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
      (&DAT_00e3fb)[bVar3] = *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
      sVar1 = *(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 6U & 0x3fff)
                        + 0xf0000);
      if (*(short *)((uint3)(sVar1 + 4U & 0x3fff) + 0xf0000) != 0 ||
          *(short *)((uint3)(sVar1 + 6U & 0x3fff) + 0xf0000) != 0) {
        DAT_00e546 = 0x15;
        DAT_00e548 = bVar3;
        can2_mode_sm_b(0xe546);
      }
    }
    else if (cVar2 == '\x0f') {
      bVar3 = *(byte *)((uint3)(*(ushort *)
                                 ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 6U &
                                         0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
      uVar4 = (ushort)bVar3;
      uVar5 = uVar4 * 10 + 0xe54c;
      *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
      can2_memcpy_thunk(uVar4 * 10 + -0x1ab3,param_1 + 5,
                        *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0xf0000));
      (&DAT_00e3fb)[uVar4] = 1;
      sVar1 = *(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 6U & 0x3fff)
                        + 0xf0000);
      if (*(short *)((uint3)(sVar1 + 4U & 0x3fff) + 0xf0000) != 0 ||
          *(short *)((uint3)(sVar1 + 6U & 0x3fff) + 0xf0000) != 0) {
        DAT_00e546 = 0x14;
        DAT_00e548 = bVar3;
        can2_mode_sm_b(0xe546);
      }
    }
    else {
      cVar2 = DAT_00e3fa;
      DAT_00e3fa = cVar2 + '\x01';
    }
  }
  else {
    cVar2 = DAT_00e3fa;
    DAT_00e3fa = cVar2 + '\x01';
  }
  return uVar6;
}


/* ---- disassembly ----
0e32ee  mov [-r0],r9
0e32f0  mov [-r0],r8
0e32f2  mov [-r0],r7
0e32f4  mov [-r0],r6
0e32f6  mov r8,r12
0e32f8  movb RL6,#0x0
0e32fa  mov r4,0xe54a
0e32fe  cmp r4,#0x0
0e3300  jmpr cc_EQ,0x0e330c
0e3302  cmp r4,#0x20
0e3306  jmpr cc_EQ,0x0e332a
0e3308  jmpa cc_UC,0x0e3520
0e330c  LAB_0e330c: movb RL4,[r8]
0e330e  cmpb RL4,#0x17
0e3312  jmpr cc_EQ,0x0e3316
0e3314  jmpr cc_UC,0x0e3322
0e3316  LAB_0e3316: mov r4,#0x20
0e331a  mov 0xe54a,r4
0e331e  jmpa cc_UC,0x0e3524
0e3322  LAB_0e3322: subb 0xe3fa,0xff1e
0e3326  jmpa cc_UC,0x0e3524
0e332a  LAB_0e332a: movb RL4,[r8]
0e332c  cmpb RL4,#0x18
0e3330  jmpr cc_EQ,0x0e3360
0e3332  cmpb RL4,#0x26
0e3336  jmpr cc_EQ,0x0e3368
0e3338  cmpb RL4,#0x27
0e333c  jmpr cc_EQ,0x0e33c6
0e333e  cmpb RL4,#0x28
0e3342  jmpr cc_EQ,0x0e3410
0e3344  cmpb RL4,#0x29
0e3348  jmpa cc_EQ,0x0e345c
0e334c  cmpb RL4,#0x10
0e3350  jmpa cc_EQ,0x0e346c
0e3354  cmpb RL4,#0xf
0e3358  jmpa cc_EQ,0x0e34ac
0e335c  jmpa cc_UC,0x0e351a
0e3360  LAB_0e3360: calls 0x0e3ae2
0e3364  jmpa cc_UC,0x0e3524
0e3368  LAB_0e3368: movb RL4,#0x13
0e336c  movb 0xe538,RL4
0e3370  movb RL5,[r8+#0x2]
0e3374  movbz r4,RL5
0e3376  mov r5,r4
0e3378  shl r5,#0x2
0e337a  sub r5,r4
0e337c  shl r5,#0x2
0e337e  mov r4,[r5+#0x4326]
0e3382  mov 0xe53a,r4
0e3386  movb RL4,[r8+#0x3]
0e338a  movb 0xe53c,RL4
0e338e  mov r7,r8
0e3390  add r7,#0x4
0e3392  mov r4,[r7]
0e3394  mov 0xe53e,r4
0e3398  mov r5,[r7]
0e339a  movb RL4,[r5+#0x2]
0e339e  cmpb RL4,#0x1
0e33a0  jmpr cc_NE,0x0e33b8
0e33a2  mov r4,0xe53a
0e33a6  mov r5,[r4]
0e33a8  mov r2,[r7]
0e33aa  mov [r2+#0xc],r5
0e33ae  mov r5,[r4+#0x2]
0e33b2  mov r2,[r7]
0e33b4  mov [r2+#0xe],r5
0e33b8  LAB_0e33b8: mov r12,#0xe538
0e33bc  calls 0x0e38e2
0e33c0  movb RL6,RL4
0e33c2  jmpa cc_UC,0x0e3524
0e33c6  LAB_0e33c6: movb RL4,[r8+#0x2]
0e33ca  movbz r9,RL4
0e33cc  movb RL4,#0x4
0e33ce  movb [r9+#0xe3fb],RL4
0e33d2  movb RL4,#0x12
0e33d6  movb 0xe538,RL4
0e33da  mov r4,r9
0e33dc  shl r4,#0x2
0e33de  sub r4,r9
0e33e0  shl r4,#0x2
0e33e2  mov r5,[r4+#0x4326]
0e33e6  mov 0xe53a,r5
0e33ea  mov r7,r8
0e33ec  add r7,#0x3
0e33ee  movb 0xe53c,[r7]
0e33f2  mov r12,#0xe53d
0e33f6  mov r13,r8
0e33f8  add r13,#0x4
0e33fa  movb RL4,[r7]
0e33fc  movbz r14,RL4
0e33fe  calls 0x0e3afc
0e3402  mov r12,#0xe538
0e3406  calls 0x0e38e2
0e340a  movb RL6,RL4
0e340c  jmpa cc_UC,0x0e3524
0e3410  LAB_0e3410: movb RL4,[r8+#0x2]
0e3414  movbz r9,RL4
0e3416  mov r7,#0xe3fb
0e341a  add r7,r9
0e341c  movb RL4,[r7]
0e341e  cmpb RL4,#0x0
0e3420  jmpr cc_EQ,0x0e3456
0e3422  movb RL4,#0x2
0e3424  movb [r7],RL4
0e3426  mov r7,#0xe54c
0e342a  mov r4,r9
0e342c  shl r4,#0x2
0e342e  add r4,r9
0e3430  shl r4,#0x1
0e3432  add r7,r4
0e3434  movb RL4,[r7]
0e3436  movb [r8+#0x3],RL4
0e343a  mov r12,r8
0e343c  add r12,#0x4
0e343e  mov r13,#0xe54d
0e3442  mov r4,r9
0e3444  shl r4,#0x2
0e3446  add r4,r9
0e3448  shl r4,#0x1
0e344a  add r13,r4
0e344c  movb RL4,[r7]
0e344e  movbz r14,RL4
0e3450  calls 0x0e3afc
0e3454  jmpr cc_UC,0x0e3524
0e3456  LAB_0e3456: subb 0xe3fa,0xff1e
0e345a  jmpr cc_UC,0x0e3524
0e345c  LAB_0e345c: movb RL4,[r8+#0x2]
0e3460  movbz r4,RL4
0e3462  movb RL5,[r4+#0xe3fb]
0e3466  movb [r8+#0x3],RL5
0e346a  jmpr cc_UC,0x0e3524
0e346c  LAB_0e346c: mov r7,r8
0e346e  add r7,#0x2
0e3470  mov r4,[r7]
0e3472  mov r5,[r4+#0x6]
0e3476  movb RL4,[r5]
0e3478  movbz r9,RL4
0e347a  movb RL4,[r8+#0x4]
0e347e  movb [r9+#0xe3fb],RL4
0e3482  mov r4,[r7]
0e3484  mov r5,[r4+#0x6]
0e3488  add r5,#0x4
0e348a  mov r10,[r5+]
0e348c  mov r11,[r5]
0e348e  mov r4,r10
0e3490  or r4,r11
0e3492  jmpr cc_EQ,0x0e3524
0e3494  movb RL4,#0x15
0e3498  movb 0xe546,RL4
0e349c  mov r5,r9
0e349e  movb 0xe548,RL5
0e34a2  mov r12,#0xe546
0e34a6  calls 0x0e3cb4
0e34aa  jmpr cc_UC,0x0e3524
0e34ac  LAB_0e34ac: mov r7,r8
0e34ae  add r7,#0x2
0e34b0  mov r4,[r7]
0e34b2  mov r5,[r4+#0x6]
0e34b6  movb RL4,[r5]
0e34b8  movbz r9,RL4
0e34ba  movb RL4,[r8+#0x4]
0e34be  mov r7,#0xe54c
0e34c2  mov r5,r9
0e34c4  shl r5,#0x2
0e34c6  add r5,r9
0e34c8  shl r5,#0x1
0e34ca  add r7,r5
0e34cc  movb [r7],RL4
0e34ce  mov r12,#0xe54d
0e34d2  mov r4,r9
0e34d4  shl r4,#0x2
0e34d6  add r4,r9
0e34d8  shl r4,#0x1
0e34da  add r12,r4
0e34dc  mov r13,r8
0e34de  add r13,#0x5
0e34e0  movb RL4,[r7]
0e34e2  movbz r14,RL4
0e34e4  calls 0x0e3afc
0e34e8  movb RL4,#0x1
0e34ea  movb [r9+#0xe3fb],RL4
0e34ee  mov r4,[r8+#0x2]
0e34f2  mov r5,[r4+#0x6]
0e34f6  add r5,#0x4
0e34f8  mov r10,[r5+]
0e34fa  mov r11,[r5]
0e34fc  mov r4,r10
0e34fe  or r4,r11
0e3500  jmpr cc_EQ,0x0e3524
0e3502  movb RL4,#0x14
0e3506  movb 0xe546,RL4
0e350a  mov r5,r9
0e350c  movb 0xe548,RL5
0e3510  mov r12,#0xe546
0e3514  calls 0x0e3cb4
0e3518  jmpr cc_UC,0x0e3524
0e351a  LAB_0e351a: subb 0xe3fa,0xff1e
0e351e  jmpr cc_UC,0x0e3524
0e3520  LAB_0e3520: subb 0xe3fa,0xff1e
0e3524  LAB_0e3524: movb RL4,RL6
0e3526  mov r6,[r0+]
0e3528  mov r7,[r0+]
0e352a  mov r8,[r0+]
0e352c  mov r9,[r0+]
0e352e  rets
*/
