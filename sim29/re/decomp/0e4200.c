// can_api_request @ 0e4200  (1082 bytes)

/* CAN1 upper API front door (state v_can_api_state 0xFB3C: 0 off, 0x20 on): 0x0F open (clears 26
   msg states 0xF582, loads 3 RX timeouts from 0x906D2, opens ISO-TP, enables event bit 2),
   TX/RX/timeout dispatch (S75 0981f2) */

undefined2 can_api_request(ushort param_1)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  uVar5 = 0;
  sVar1 = v_can_api_state;
  if (sVar1 == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) == '\x0f') {
      uVar6 = 0;
      do {
        *(undefined1 *)((uint3)uVar6 + 0xf582) = 0;
        bVar4 = (char)uVar6 + 1;
        uVar6 = (ushort)bVar4;
      } while (bVar4 < 0x1a);
      uVar6 = 0;
      do {
        *(undefined1 *)((uint3)uVar6 + 0xf59c) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)(uVar6 << 1) + 0x906d2) & 0x3fff) + 0xf0000)
        ;
        bVar4 = (char)uVar6 + 1;
        uVar6 = (ushort)bVar4;
      } while (bVar4 < 3);
      DAT_00fb22 = 0x2b;
      uVar5 = can_isotp(0xfb22);
      v_can_api_state = 0x20;
      uVar6 = v_sched_evt_en;
      v_sched_evt_en = uVar6 | 4;
    }
    else {
      DAT_00f59f = DAT_00f59f + '\x01';
    }
  }
  else if (sVar1 == 0x20) {
    cVar2 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
    if (cVar2 == '\x10') {
      DAT_00fb22 = 0x2c;
      uVar5 = can_isotp(0xfb22);
      v_can_api_state = 0;
    }
    else if (cVar2 == '\x14') {
      bVar4 = *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
      if ((*(char *)((uint3)bVar4 + 0x906b8) != -1) && (*(char *)((uint3)bVar4 + 0xf582) == '\x04'))
      {
        DAT_00fb38 = 0x2f;
        DAT_00fb3a = bVar4;
        DAT_00fb3b = *(char *)((uint3)bVar4 + 0x906b8);
        can_nm_sm(0xfb38);
      }
      *(undefined1 *)((uint3)bVar4 + 0xf582) = 4;
      DAT_00fb22 = 0x2e;
      DAT_00fb24 = *(undefined2 *)((uint3)((ushort)bVar4 * 0x12) + 0x904d6);
      DAT_00fb26 = *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000);
      can_memcpy_thunk(0xfb27,param_1 + 4,*(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000));
      uVar5 = can_isotp(0xfb22);
    }
    else if (cVar2 == '\x15') {
      DAT_00fb22 = 0x2d;
      uVar5 = can_isotp(0xfb22);
    }
    else if (cVar2 == '\x12') {
      bVar4 = *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
      if (*(char *)((uint3)(bVar4 - 0xa7e & 0x3fff) + 0xf0000) == '\0') {
        DAT_00f59f = DAT_00f59f + '\x01';
      }
      else {
        *(undefined1 *)((uint3)(bVar4 - 0xa7e & 0x3fff) + 0xf0000) = 2;
        *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)((ushort)bVar4 * 10 - 0x560 & 0x3fff) + 0xf0000);
        can_memcpy_thunk(param_1 + 4,(ushort)bVar4 * 10 + -0x55f,(&UNK_00faa0)[(ushort)bVar4 * 10]);
      }
    }
    else if (cVar2 != '\x13') {
      if (cVar2 == '\x11') {
        *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 0xf582);
      }
      else if (cVar2 == '&') {
        bVar4 = *(byte *)((uint3)(*(ushort *)
                                   ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 4U
                                           & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)bVar4 + 0xf582) =
             *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
        if (*(char *)((uint3)bVar4 + 0x906b8) != -1) {
          DAT_00fb38 = 0x30;
          DAT_00fb3a = bVar4;
          DAT_00fb3b = *(char *)((uint3)bVar4 + 0x906b8);
          uVar5 = can_nm_sm(0xfb38);
        }
        sVar1 = *(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 4U & 0x3fff
                                  ) + 0xf0000);
        if (*(short *)((uint3)(sVar1 + 10U & 0x3fff) + 0xf0000) != 0 ||
            *(short *)((uint3)(sVar1 + 0xcU & 0x3fff) + 0xf0000) != 0) {
          DAT_00fb30 = 0xb;
          DAT_00fb32 = bVar4;
          uVar5 = can1_app_event_cb(0xfb30);
        }
      }
      else if (cVar2 == '#') {
        DAT_00fb30 = 0xe;
        DAT_00fb32 = *(undefined1 *)
                      ((uint3)(*(ushort *)
                                ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 4U &
                                        0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
        uVar5 = can1_app_event_cb(0xfb30);
      }
      else if (cVar2 == '\'') {
        bVar4 = *(byte *)((uint3)(*(ushort *)
                                   ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 4U
                                           & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)((ushort)bVar4 * 10 - 0x560 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
        can_memcpy_thunk((ushort)bVar4 * 10 + -0x55f,param_1 + 5,(&UNK_00faa0)[(ushort)bVar4 * 10]);
        *(undefined1 *)((uint3)bVar4 + 0xf582) = 1;
        bVar3 = *(byte *)((uint3)bVar4 + 0x906b8);
        if (bVar3 != 0xff) {
          *(undefined1 *)((uint3)bVar3 + 0xf59c) =
               *(undefined1 *)((uint3)(*(ushort *)((uint3)bVar3 * 2 + 0x906d2) & 0x3fff) + 0xf0000);
          DAT_00fb38 = 0x30;
          DAT_00fb3a = bVar4;
          DAT_00fb3b = bVar3;
          uVar5 = can_nm_sm(0xfb38);
        }
        sVar1 = *(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 4U & 0x3fff
                                  ) + 0xf0000);
        if (*(short *)((uint3)(sVar1 + 6U & 0x3fff) + 0xf0000) != 0 ||
            *(short *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000) != 0) {
          DAT_00fb30 = 10;
          DAT_00fb32 = bVar4;
          uVar5 = can1_app_event_cb(0xfb30);
        }
      }
      else if (cVar2 == '$') {
        DAT_00fb30 = 0xc;
        DAT_00fb32 = *(undefined1 *)
                      ((uint3)(*(ushort *)
                                ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 4U &
                                        0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
        uVar5 = can1_app_event_cb(0xfb30);
      }
      else if (cVar2 == '%') {
        sVar1 = *(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 4U & 0x3fff
                                  ) + 0xf0000);
        if (*(short *)((uint3)(sVar1 + 6U & 0x3fff) + 0xf0000) != 0 ||
            *(short *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000) != 0) {
          DAT_00fb30 = 0xd;
          DAT_00fb32 = *(undefined1 *)
                        ((uint3)(*(ushort *)
                                  ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) + 4U
                                          & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
          uVar5 = can1_app_event_cb(0xfb30);
        }
      }
      else if (cVar2 == '1') {
        bVar4 = *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
        *(char *)((uint3)bVar4 + 0xf59c) =
             *(char *)((uint3)(*(ushort *)((uint3)bVar4 * 2 + 0x906d2) & 0x3fff) + 0xf0000) + -1;
        DAT_00fb38 = 0x2f;
        DAT_00fb3a = *(undefined1 *)((uint3)bVar4 + 0x906d8);
        DAT_00fb3b = bVar4;
        uVar5 = can_nm_sm(0xfb38);
      }
      else {
        DAT_00f59f = DAT_00f59f + '\x01';
      }
    }
  }
  else {
    DAT_00f59f = DAT_00f59f + '\x01';
  }
  return uVar5;
}


/* ---- disassembly ----
0e4200  mov [-r0],r12
0e4202  mov [-r0],r9
0e4204  mov [-r0],r8
0e4206  mov [-r0],r7
0e4208  mov [-r0],r6
0e420a  mov r8,#0x0
0e420c  mov r4,0xfb3c
0e4210  cmp r4,#0x0
0e4212  jmpr cc_EQ,0x0e421e
0e4214  cmp r4,#0x20
0e4218  jmpr cc_EQ,0x0e4290
0e421a  jmpa cc_UC,0x0e4628
0e421e  LAB_0e421e: mov r4,[r0+#0x8]
0e4222  movb RL5,[r4]
0e4224  cmpb RL5,#0xf
0e4228  jmpr cc_EQ,0x0e422c
0e422a  jmpr cc_UC,0x0e4288
0e422c  LAB_0e422c: mov r9,#0x0
0e422e  LAB_0e422e: movb RL4,#0x0
0e4230  mov r5,r9
0e4232  movbz r5,RL5
0e4234  movb [r5+#0xf582],RL4
0e4238  mov r4,r9
0e423a  addb RL4,#0x1
0e423c  mov r9,r4
0e423e  mov r4,r9
0e4240  cmpb RL4,#0x1a
0e4244  jmpr cc_C,0x0e422e
0e4246  mov r9,#0x0
0e4248  LAB_0e4248: mov r4,r9
0e424a  movbz r4,RL4
0e424c  shl r4,#0x1
0e424e  mov r5,[r4+#0x46d2]
0e4252  movb RL4,[r5]
0e4254  mov r5,r9
0e4256  movbz r5,RL5
0e4258  movb [r5+#0xf59c],RL4
0e425c  mov r4,r9
0e425e  addb RL4,#0x1
0e4260  mov r9,r4
0e4262  mov r4,r9
0e4264  cmpb RL4,#0x3
0e4266  jmpr cc_C,0x0e4248
0e4268  movb RL4,#0x2b
0e426c  movb 0xfb22,RL4
0e4270  mov r12,#0xfb22
0e4274  calls 0x0e463a
0e4278  mov r8,r4
0e427a  mov r4,#0x20
0e427e  mov 0xfb3c,r4
0e4282  bset 0xfd02.0x2
0e4284  jmpa cc_UC,0x0e462c
0e4288  LAB_0e4288: subb 0xf59f,0xff1e
0e428c  jmpa cc_UC,0x0e462c
0e4290  LAB_0e4290: mov r4,[r0+#0x8]
0e4294  movb RL5,[r4]
0e4296  cmpb RL5,#0x10
0e429a  jmpr cc_EQ,0x0e42f4
0e429c  cmpb RL5,#0x14
0e42a0  jmpr cc_EQ,0x0e430e
0e42a2  cmpb RL5,#0x15
0e42a6  jmpr cc_EQ,0x0e4398
0e42a8  cmpb RL5,#0x12
0e42ac  jmpa cc_EQ,0x0e43ae
0e42b0  cmpb RL5,#0x13
0e42b4  jmpa cc_EQ,0x0e462c
0e42b8  cmpb RL5,#0x11
0e42bc  jmpa cc_EQ,0x0e4416
0e42c0  cmpb RL5,#0x26
0e42c4  jmpa cc_EQ,0x0e4430
0e42c8  cmpb RL5,#0x23
0e42cc  jmpa cc_EQ,0x0e44a8
0e42d0  cmpb RL5,#0x27
0e42d4  jmpa cc_EQ,0x0e44ce
0e42d8  cmpb RL5,#0x24
0e42dc  jmpa cc_EQ,0x0e458c
0e42e0  cmpb RL5,#0x25
0e42e4  jmpa cc_EQ,0x0e45b0
0e42e8  cmpb RL5,#0x31
0e42ec  jmpa cc_EQ,0x0e45e6
0e42f0  jmpa cc_UC,0x0e4622
0e42f4  LAB_0e42f4: movb RL4,#0x2c
0e42f8  movb 0xfb22,RL4
0e42fc  mov r12,#0xfb22
0e4300  calls 0x0e463a
0e4304  mov r8,r4
0e4306  mov 0xfb3c,0xff1c
0e430a  jmpa cc_UC,0x0e462c
0e430e  LAB_0e430e: mov r4,[r0+#0x8]
0e4312  movb RL6,[r4+#0x2]
0e4316  movbz r5,RL6
0e4318  movb RL7,[r5+#0x46b8]
0e431c  movbz r5,RL7
0e431e  cmp r5,#0xff
0e4322  jmpr cc_EQ,0x0e4346
0e4324  movbz r5,RL6
0e4326  movb RL4,[r5+#0xf582]
0e432a  cmpb RL4,#0x4
0e432c  jmpr cc_NE,0x0e4346
0e432e  movb RL4,#0x2f
0e4332  movb 0xfb38,RL4
0e4336  movb 0xfb3a,RL6
0e433a  movb 0xfb3b,RL7
0e433e  mov r12,#0xfb38
0e4342  calls 0x0e5ac2
0e4346  LAB_0e4346: movb RL4,#0x4
0e4348  movbz r5,RL6
0e434a  movb [r5+#0xf582],RL4
0e434e  movb RL4,#0x2e
0e4352  movb 0xfb22,RL4
0e4356  movbz r4,RL6
0e4358  mov r5,r4
0e435a  shl r5,#0x3
0e435c  add r5,r4
0e435e  shl r5,#0x1
0e4360  mov r4,[r5+#0x44d6]
0e4364  mov 0xfb24,r4
0e4368  mov r5,[r0+#0x8]
0e436c  add r5,#0x3
0e436e  movb 0xfb26,[r5]
0e4372  mov r12,#0xfb27
0e4376  mov r13,[r0+#0x8]
0e437a  add r13,#0x4
0e437c  mov r5,[r0+#0x8]
0e4380  movb RL4,[r5+#0x3]
0e4384  movbz r14,RL4
0e4386  calls 0x0e5a40
0e438a  mov r12,#0xfb22
0e438e  calls 0x0e463a
0e4392  mov r8,r4
0e4394  jmpa cc_UC,0x0e462c
0e4398  LAB_0e4398: movb RL4,#0x2d
0e439c  movb 0xfb22,RL4
0e43a0  mov r12,#0xfb22
0e43a4  calls 0x0e463a
0e43a8  mov r8,r4
0e43aa  jmpa cc_UC,0x0e462c
0e43ae  LAB_0e43ae: mov r4,[r0+#0x8]
0e43b2  movb RL6,[r4+#0x2]
0e43b6  mov r1,#0xf582
0e43ba  movbz r5,RL6
0e43bc  add r1,r5
0e43be  movb RL4,[r1]
0e43c0  cmpb RL4,#0x0
0e43c2  jmpr cc_EQ,0x0e440e
0e43c4  movb RL4,#0x2
0e43c6  movb [r1],RL4
0e43c8  mov r4,#0xfaa0
0e43cc  movbz r5,RL6
0e43ce  mov r2,r5
0e43d0  shl r2,#0x2
0e43d2  add r2,r5
0e43d4  shl r2,#0x1
0e43d6  add r4,r2
0e43d8  movb RL5,[r4]
0e43da  mov r4,[r0+#0x8]
0e43de  movb [r4+#0x3],RL5
0e43e2  mov r12,r4
0e43e4  add r12,#0x4
0e43e6  mov r13,#0xfaa1
0e43ea  movbz r5,RL6
0e43ec  mov r2,r5
0e43ee  shl r2,#0x2
0e43f0  add r2,r5
0e43f2  shl r2,#0x1
0e43f4  add r13,r2
0e43f6  movbz r5,RL6
0e43f8  mov r2,r5
0e43fa  shl r2,#0x2
0e43fc  add r2,r5
0e43fe  shl r2,#0x1
0e4400  movb RL4,[r2+#0xfaa0]
0e4404  movbz r14,RL4
0e4406  calls 0x0e5a40
0e440a  jmpa cc_UC,0x0e462c
0e440e  LAB_0e440e: subb 0xf59f,0xff1e
0e4412  jmpa cc_UC,0x0e462c
0e4416  LAB_0e4416: mov r4,[r0+#0x8]
0e441a  movb RL5,[r4+#0x2]
0e441e  movbz r5,RL5
0e4420  movb RL4,[r5+#0xf582]
0e4424  mov r5,[r0+#0x8]
0e4428  movb [r5+#0x3],RL4
0e442c  jmpa cc_UC,0x0e462c
0e4430  LAB_0e4430: mov r4,[r0+#0x8]
0e4434  add r4,#0x2
0e4436  mov r5,[r4]
0e4438  mov r4,[r5+#0x4]
0e443c  movb RL6,[r4]
0e443e  movbz r4,RL6
0e4440  movb RL7,[r4+#0x46b8]
0e4444  mov r4,[r0+#0x8]
0e4448  movb RL5,[r4+#0x4]
0e444c  movbz r2,RL6
0e444e  movb [r2+#0xf582],RL5
0e4452  movbz r5,RL7
0e4454  cmp r5,#0xff
0e4458  jmpr cc_EQ,0x0e4474
0e445a  movb RL4,#0x30
0e445e  movb 0xfb38,RL4
0e4462  movb 0xfb3a,RL6
0e4466  movb 0xfb3b,RL7
0e446a  mov r12,#0xfb38
0e446e  calls 0x0e5ac2
0e4472  mov r8,r4
0e4474  LAB_0e4474: mov r4,[r0+#0x8]
0e4478  mov r5,[r4+#0x2]
0e447c  mov r2,[r5+#0x4]
0e4480  add r2,#0xa
0e4484  mov r4,[r2+]
0e4486  mov r5,[r2]
0e4488  mov r2,r4
0e448a  or r2,r5
0e448c  jmpa cc_EQ,0x0e462c
0e4490  movb RL4,#0xb
0e4492  movb 0xfb30,RL4
0e4496  movb 0xfb32,RL6
0e449a  mov r12,#0xfb30
0e449e  calls 0x0a0fd0
0e44a2  mov r8,r4
0e44a4  jmpa cc_UC,0x0e462c
0e44a8  LAB_0e44a8: mov r4,[r0+#0x8]
0e44ac  mov r5,[r4+#0x2]
0e44b0  mov r2,[r5+#0x4]
0e44b4  movb RL6,[r2]
0e44b6  movb RL4,#0xe
0e44b8  movb 0xfb30,RL4
0e44bc  movb 0xfb32,RL6
0e44c0  mov r12,#0xfb30
0e44c4  calls 0x0a0fd0
0e44c8  mov r8,r4
0e44ca  jmpa cc_UC,0x0e462c
0e44ce  LAB_0e44ce: mov r4,[r0+#0x8]
0e44d2  add r4,#0x2
0e44d4  mov r5,[r4]
0e44d6  mov r4,[r5+#0x4]
0e44da  movb RL6,[r4]
0e44dc  mov r4,[r0+#0x8]
0e44e0  movb RL5,[r4+#0x4]
0e44e4  mov r2,#0xfaa0
0e44e8  movbz r3,RL6
0e44ea  mov r1,r3
0e44ec  shl r1,#0x2
0e44ee  add r1,r3
0e44f0  shl r1,#0x1
0e44f2  add r2,r1
0e44f4  movb [r2],RL5
0e44f6  mov r12,#0xfaa1
0e44fa  movbz r5,RL6
0e44fc  mov r2,r5
0e44fe  shl r2,#0x2
0e4500  add r2,r5
0e4502  shl r2,#0x1
0e4504  add r12,r2
0e4506  mov r13,r4
0e4508  add r13,#0x5
0e450a  movbz r5,RL6
0e450c  mov r2,r5
0e450e  shl r2,#0x2
0e4510  add r2,r5
0e4512  shl r2,#0x1
0e4514  movb RL4,[r2+#0xfaa0]
0e4518  movbz r14,RL4
0e451a  calls 0x0e5a40
0e451e  movb RL4,#0x1
0e4520  movbz r5,RL6
0e4522  movb [r5+#0xf582],RL4
0e4526  movbz r4,RL6
0e4528  movb RL7,[r4+#0x46b8]
0e452c  movbz r4,RL7
0e452e  cmp r4,#0xff
0e4532  jmpr cc_EQ,0x0e455e
0e4534  movbz r4,RL7
0e4536  shl r4,#0x1
0e4538  mov r5,[r4+#0x46d2]
0e453c  movb RL4,[r5]
0e453e  movbz r5,RL7
0e4540  movb [r5+#0xf59c],RL4
0e4544  movb RL4,#0x30
0e4548  movb 0xfb38,RL4
0e454c  movb 0xfb3a,RL6
0e4550  movb 0xfb3b,RL7
0e4554  mov r12,#0xfb38
0e4558  calls 0x0e5ac2
0e455c  mov r8,r4
0e455e  LAB_0e455e: mov r4,[r0+#0x8]
0e4562  mov r5,[r4+#0x2]
0e4566  mov r2,[r5+#0x4]
0e456a  add r2,#0x6
0e456c  mov r4,[r2+]
0e456e  mov r5,[r2]
0e4570  mov r2,r4
0e4572  or r2,r5
0e4574  jmpr cc_EQ,0x0e462c
0e4576  movb RL4,#0xa
0e4578  movb 0xfb30,RL4
0e457c  movb 0xfb32,RL6
0e4580  mov r12,#0xfb30
0e4584  calls 0x0a0fd0
0e4588  mov r8,r4
0e458a  jmpr cc_UC,0x0e462c
0e458c  LAB_0e458c: mov r4,[r0+#0x8]
0e4590  mov r5,[r4+#0x2]
0e4594  mov r2,[r5+#0x4]
0e4598  movb RL6,[r2]
0e459a  movb RL4,#0xc
0e459c  movb 0xfb30,RL4
0e45a0  movb 0xfb32,RL6
0e45a4  mov r12,#0xfb30
0e45a8  calls 0x0a0fd0
0e45ac  mov r8,r4
0e45ae  jmpr cc_UC,0x0e462c
0e45b0  LAB_0e45b0: mov r1,[r0+#0x8]
0e45b4  add r1,#0x2
0e45b6  mov r4,[r1]
0e45b8  mov r5,[r4+#0x4]
0e45bc  movb RL6,[r5]
0e45be  mov r4,[r1]
0e45c0  mov r5,[r4+#0x4]
0e45c4  add r5,#0x6
0e45c6  mov r10,[r5+]
0e45c8  mov r11,[r5]
0e45ca  mov r4,r10
0e45cc  or r4,r11
0e45ce  jmpr cc_EQ,0x0e462c
0e45d0  movb RL4,#0xd
0e45d2  movb 0xfb30,RL4
0e45d6  movb 0xfb32,RL6
0e45da  mov r12,#0xfb30
0e45de  calls 0x0a0fd0
0e45e2  mov r8,r4
0e45e4  jmpr cc_UC,0x0e462c
0e45e6  LAB_0e45e6: mov r4,[r0+#0x8]
0e45ea  movb RL7,[r4+#0x2]
0e45ee  movbz r5,RL7
0e45f0  shl r5,#0x1
0e45f2  mov r2,[r5+#0x46d2]
0e45f6  movb RL4,[r2]
0e45f8  subb RL4,#0x1
0e45fa  movbz r5,RL7
0e45fc  movb [r5+#0xf59c],RL4
0e4600  movb RL4,#0x2f
0e4604  movb 0xfb38,RL4
0e4608  movbz r4,RL7
0e460a  movb RL5,[r4+#0x46d8]
0e460e  movb 0xfb3a,RL5
0e4612  movb 0xfb3b,RL7
0e4616  mov r12,#0xfb38
0e461a  calls 0x0e5ac2
0e461e  mov r8,r4
0e4620  jmpr cc_UC,0x0e462c
0e4622  LAB_0e4622: subb 0xf59f,0xff1e
0e4626  jmpr cc_UC,0x0e462c
0e4628  LAB_0e4628: subb 0xf59f,0xff1e
0e462c  LAB_0e462c: mov r4,r8
0e462e  mov r6,[r0+]
0e4630  mov r7,[r0+]
0e4632  mov r8,[r0+]
0e4634  mov r9,[r0+]
0e4636  add r0,#0x2
0e4638  rets
*/
