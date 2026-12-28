// can_drv_process @ 098d26  (1616 bytes)

/* CAN1 controller driver, state 0xF806: 0 off, 0x20 on. Code 0 = look at the interrupt notes 0xF7EE
   (bit 0 sent, 1 received, 2 bus-off, 3 bus-off over, 4 error warning; several at once: 3 first,
   then 0, 1, 4, 2) and run again until empty. Other codes: 0x28 start, 0x29 stop, 0x33 set the
   controller up again, 0x2A send, 0x32 bus state. Messages without their own hardware object share
   object 13 (0xEFD0) through 9 waiting slots of 14 bytes at 0xF80A (0xF80E: 0 waiting, 1 sending, 2
   free). Wrong codes count 0xCD54 (098d26) */

byte can_drv_process(ushort param_1)

{
  ushort *puVar1;
  char cVar2;
  ushort *puVar3;
  bool bVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  ushort uVar8;
  byte local_12;
  
  uVar7 = DAT_09340e;
  local_12 = 0;
  cVar2 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
  cVar5 = cVar2;
  if (cVar2 == '\0') {
    uVar8 = param_1 + 2;
    if ((*(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 4) != 0) {
      cVar5 = '\x1c';
    }
    if ((*(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 0x10) != 0) {
      cVar5 = '\x1b';
    }
    if ((*(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 2) != 0) {
      cVar5 = '\x1f';
    }
    if ((*(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 1) != 0) {
      cVar5 = '\x1e';
    }
    if ((*(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 8) != 0) {
      cVar5 = '\x1d';
    }
  }
  if (DAT_00f806 == 0) {
    if (cVar5 == '(') {
      DAT_00f806 = 0x20;
      can_hw_start();
      DAT_00cd53 = '\0';
      bVar6 = 0;
      do {
        (&DAT_00f80e)[(ushort)bVar6 * 0xe] = 2;
        bVar6 = bVar6 + 1;
      } while (bVar6 < 9);
      goto LAB_099352;
    }
  }
  else if (DAT_00f806 == 0x20) {
    if (cVar5 == ')') {
      DAT_00f806 = 0;
      can_hw_stop();
      goto LAB_099352;
    }
    if (cVar5 == '3') {
      can_hw_init();
      goto LAB_099352;
    }
    if (cVar5 == '*') {
      puVar1 = *(ushort **)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
      puVar3 = puVar1 + 3;
      if (*(char *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) == -1) {
        uVar7 = *(ushort *)((uint3)((ushort)(puVar1 + 1) & 0x3fff) + 0x70000);
        *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000) = 0xfaff;
        can_memcpy_thunk(uVar7 + 7,param_1 + 5,
                         *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000));
        uVar8 = uVar7 + 6;
        *(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 0xf;
        *(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) |
             *(char *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) << 4;
      }
      else {
        if ((*(ushort *)((uint3)(DAT_09340e & 0x3fff) + 0x70000) | 0xcfff) == 0xefff) {
          uVar7 = (ushort)*(byte *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) * 0xe;
          (&DAT_00f80e)[uVar7] = 0;
          if ((*(ushort *)
                ((uint3)(*(short *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) + 2U & 0x3fff) +
                0x70000) & 0x8000) == 0) {
            uVar8 = *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000);
            uVar8 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) &
                                      0x3fff) + 0x70000) << 0xd |
                    *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000) >> 3 |
                    *(short *)((uint3)(uVar8 + 2 & 0x3fff) + 0x70000) << 0xd;
          }
          else {
            uVar8 = *(ushort *)
                     ((uint3)(*(short *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) + 2U & 0x3fff)
                     + 0x70000);
            uVar8 = (uVar8 & 0x1fff) >> 5 | uVar8 << 0xb |
                    (*(ushort *)
                      ((uint3)(*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) & 0x3fff) +
                      0x70000) & 0xe000) >> 5;
          }
          *(ushort *)((int3)&DAT_00f80a + (uint3)uVar7) = uVar8;
          if ((*(ushort *)
                ((uint3)(*(short *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) + 2U & 0x3fff) +
                0x70000) & 0x8000) == 0) {
            uVar8 = 0;
          }
          else {
            uVar8 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) &
                                      0x3fff) + 0x70000) << 0xb |
                    (*(ushort *)
                      ((uint3)(*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) & 0x3fff) +
                      0x70000) & 0x1fff) >> 5;
          }
          *(ushort *)((int3)&DAT_00f80c + (uint3)uVar7) = uVar8;
          (&DAT_00f80f)[uVar7] =
               (*(char *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) << 2 | 2U |
               (byte)((ushort)*(undefined2 *)((uint3)(*puVar1 + 2 & 0x3fff) + 0x70000) >> 0xf)) << 2
          ;
          can_memcpy_thunk(uVar7 - 0x7f0,param_1 + 5,
                           *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000),0);
          goto LAB_099352;
        }
        (&DAT_00f80e)[(ushort)*(byte *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) * 0xe] = 1;
        *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000) = 0xfaff;
        can_memcpy_thunk(uVar7 + 7,param_1 + 5,
                         *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000));
        *(byte *)((uint3)(uVar7 + 6 & 0x3fff) + 0x70000) =
             (*(char *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) << 2 | 2U |
             (byte)((ushort)*(undefined2 *)
                             ((uint3)(*(short *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) + 2U &
                                     0x3fff) + 0x70000) >> 0xf)) << 2;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) + 2U & 0x3fff) +
              0x70000) & 0x8000) == 0) {
          uVar8 = *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000);
          uVar8 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) &
                                    0x3fff) + 0x70000) << 0xd |
                  *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000) >> 3 |
                  *(short *)((uint3)(uVar8 + 2 & 0x3fff) + 0x70000) << 0xd;
        }
        else {
          uVar8 = *(ushort *)
                   ((uint3)(*(short *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) + 2U & 0x3fff) +
                   0x70000);
          uVar8 = (uVar8 & 0x1fff) >> 5 | uVar8 << 0xb |
                  (*(ushort *)
                    ((uint3)(*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) & 0x3fff) +
                    0x70000) & 0xe000) >> 5;
        }
        *(ushort *)((uint3)(uVar7 + 2 & 0x3fff) + 0x70000) = uVar8;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) + 2U & 0x3fff) +
              0x70000) & 0x8000) == 0) {
          uVar8 = 0;
        }
        else {
          uVar8 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) &
                                    0x3fff) + 0x70000) << 0xb |
                  (*(ushort *)((uint3)(*puVar1 & 0x3fff) + 0x70000) & 0x1fff) >> 5;
        }
        *(ushort *)((uint3)(uVar7 + 4 & 0x3fff) + 0x70000) = uVar8;
      }
      *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000) = 0xe7ff;
      goto LAB_099352;
    }
    if (cVar5 == '2') {
      local_12 = can_drv_get_busstate(param_1);
      goto LAB_099352;
    }
    if (cVar5 == '\x1e') {
      if (DAT_00cd55 == '\x03') {
        DAT_00cd55 = '\0';
        DAT_00f802 = 0x22;
        DAT_00f803._1_1_ = 0;
        local_12 = can_drv_ctrl_sm(0xf802);
      }
      bVar6 = can_msgobj_int_ack(param_1 + 4);
      if (bVar6 == 0xc) {
        bVar6 = 0;
        cVar5 = DAT_00f80e;
        while ((cVar5 != '\x01' && (bVar6 = bVar6 + 1, bVar6 < 8))) {
          cVar5 = (&DAT_00f80e)[(ushort)bVar6 * 0xe];
        }
        uVar7 = (ushort)bVar6 * 0xe - 0x7f2;
        if (*(char *)((uint3)(uVar7 & 0x3fff) + 0x70000) == '\x01') {
          DAT_00f7f4 = 0x20;
          DAT_00f7f6 = *(short *)((uint3)bVar6 * 2 + 0x933fc);
          DAT_00f7f8 = 3;
          can_isotp(0xf7f4);
          *(undefined1 *)((uint3)(uVar7 & 0x3fff) + 0x70000) = 2;
        }
        uVar7 = DAT_09340e;
        bVar6 = 0;
        cVar5 = DAT_00f80e;
        while ((cVar5 != '\0' && (bVar6 = bVar6 + 1, bVar6 < 8))) {
          cVar5 = (&DAT_00f80e)[(ushort)bVar6 * 0xe];
        }
        uVar8 = (ushort)bVar6 * 0xe;
        if (*(char *)((uint3)(uVar8 - 0x7f2 & 0x3fff) + 0x70000) == '\0') {
          if ((*(ushort *)((uint3)(DAT_09340e & 0x3fff) + 0x70000) | 0xcfff) == 0xefff) {
            DAT_00cd53 = DAT_00cd53 + '\x01';
          }
          else {
            *(undefined1 *)((uint3)(uVar8 - 0x7f2 & 0x3fff) + 0x70000) = 1;
            *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000) = 0xfaff;
            *(undefined2 *)((uint3)(uVar7 + 2 & 0x3fff) + 0x70000) =
                 *(undefined2 *)((int3)&DAT_00f80a + (uint3)uVar8);
            *(undefined2 *)((uint3)(uVar7 + 4 & 0x3fff) + 0x70000) =
                 *(undefined2 *)((int3)&DAT_00f80c + (uint3)uVar8);
            *(undefined1 *)((uint3)(uVar7 + 6 & 0x3fff) + 0x70000) =
                 *(undefined1 *)((uint3)(uVar8 - 0x7f1 & 0x3fff) + 0x70000);
            can_memcpy_thunk(uVar7 + 7,uVar8 - 0x7f0,
                             (short)(*(byte *)((uint3)(uVar8 - 0x7f1 & 0x3fff) + 0x70000) & 0xf0) >>
                             4);
            *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000) = 0xe7ff;
          }
        }
      }
      else {
        DAT_00f7f4 = 0x20;
        DAT_00f7f6 = *(short *)((uint3)bVar6 * 2 + 0x933c4);
        DAT_00f7f8 = 3;
        can_isotp(0xf7f4);
      }
      CC7IC = CC7IC & 0xffbf;
      if (*(short *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) == 0) {
        *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) & 0xfe;
      }
    }
    else {
      if (cVar5 != '\x1f') {
        if (cVar5 == '\x1c') {
          CC7IC = CC7IC & 0xffbf;
          *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
               *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) & 0xfb;
          DAT_00cd55 = '\x03';
          DAT_00f803._1_1_ = 3;
        }
        else {
          if (cVar5 != '\x1b') {
            if (cVar5 == '\x1d') {
              CC7IC = CC7IC & 0xffbf;
              *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
                   *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) & 0xf7;
              CC7IC = CC7IC | 0x40;
              DAT_00f802 = 0x22;
              DAT_00f803._1_1_ = 1;
              local_12 = can_drv_ctrl_sm(0xf802);
              v_can_rx_flags = v_can_rx_flags & 0xfffb;
              goto LAB_099352;
            }
            goto LAB_09934e;
          }
          CC7IC = CC7IC & 0xffbf;
          *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
               *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) & 0xef;
          DAT_00f803._1_1_ = 2;
        }
        CC7IC = CC7IC | 0x40;
        DAT_00f802 = 0x22;
        local_12 = can_drv_ctrl_sm(0xf802);
        goto LAB_099352;
      }
      if (DAT_00cd55 == '\x03') {
        DAT_00cd55 = '\0';
        DAT_00f802 = 0x22;
        DAT_00f803._1_1_ = 0;
        local_12 = can_drv_ctrl_sm(0xf802);
      }
      DAT_00f7f4 = 0x21;
      bVar6 = can_msgobj_int_ack(param_1 + 6);
      DAT_00f7f6 = *(short *)((uint3)bVar6 * 2 + 0x933c4);
      bVar4 = false;
      if (bVar6 == 0xe) {
        DAT_00f7f8 = (undefined1)DAT_00f808;
        bVar4 = true;
        can_memcpy_thunk(0xf7f9,0xcd56,(undefined1)DAT_00f808);
      }
      else {
        uVar8 = *(ushort *)((uint3)(DAT_00f7f6 + 2U & 0x3fff) + 0x70000);
        DAT_00f7f8 = (undefined1)
                     ((short)(*(byte *)((uint3)(uVar8 + 6 & 0x3fff) + 0x70000) & 0xf0) >> 4);
        uVar7 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000);
        while ((uVar7 | 0xfcff) == 0xfeff) {
          *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x70000) = 0xfdff;
          can_memcpy_thunk(0xf7f9,uVar8 + 7,DAT_00f7f8);
          bVar4 = true;
          uVar7 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000);
        }
      }
      if (bVar4) {
        bVar6 = can_isotp(0xf7f4);
        local_12 = local_12 | bVar6;
      }
      CC7IC = CC7IC & 0xffbf;
      if (*(short *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) == 0) {
        *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) & 0xfd;
      }
    }
    CC7IC = CC7IC | 0x40;
    goto LAB_099352;
  }
LAB_09934e:
  DAT_00cd54 = DAT_00cd54 + '\x01';
LAB_099352:
  if ((cVar2 == '\0') && (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) != '\0')) {
    v_sched_evt_overrun =
         v_sched_evt_overrun & 0xdfff | v_sched_evt_overrun & 0x2000 | v_sched_evt_pend & 0x2000;
    v_sched_evt_pend = v_sched_evt_pend & 0xdfff | v_sched_evt_enable & 0x2000;
  }
  return local_12;
}


/* ---- disassembly ----
098d26  mov [-r0],r9
098d28  mov [-r0],r8
098d2a  mov [-r0],r7
098d2c  mov [-r0],r6
098d2e  sub r0,#0xa
098d32  mov r7,r12
098d34  movb RL1,#0x0
098d36  movb [r0],RL1
098d38  movb RL2,[r7]
098d3a  movb [r0+#0x1],RL2
098d3e  movb RL1,RL2
098d40  cmpb RL2,#0x0
098d42  jmpr cc_NE,0x098d7a
098d44  mov r12,r7
098d46  add r12,#0x2
098d48  movb RL3,[r12]
098d4a  jnb r3.0x2,0x098d52
098d4e  movb RL1,#0x1c
098d52  LAB_098d52: movb RL6,[r12]
098d54  jnb r6.0x4,0x098d5c
098d58  movb RL1,#0x1b
098d5c  LAB_098d5c: movb RL6,[r12]
098d5e  jnb r6.0x1,0x098d66
098d62  movb RL1,#0x1f
098d66  LAB_098d66: movb RL6,[r12]
098d68  jnb r6.0x0,0x098d70
098d6c  movb RL1,#0x1e
098d70  LAB_098d70: movb RL6,[r12]
098d72  jnb r6.0x3,0x098d7a
098d76  movb RL1,#0x1d
098d7a  LAB_098d7a: mov r8,0xf806
098d7e  jmpr cc_EQ,0x098d8a
098d80  cmp r8,#0x20
098d84  jmpr cc_EQ,0x098dc0
098d86  jmpa cc_UC,0x09934e
098d8a  LAB_098d8a: cmpb RL1,#0x28
098d8e  jmpa cc_NE,0x09934e
098d92  mov r8,#0x20
098d96  mov 0xf806,r8
098d9a  calls 0x099584
098d9e  movb 0xcd53,0xff1c
098da2  movb RL6,#0x0
098da4  LAB_098da4: movb RL1,#0x2
098da6  movbz r8,RL6
098da8  mov r9,r8
098daa  shl r9,#0x3
098dac  sub r9,r8
098dae  shl r9,#0x1
098db0  movb [r9+#0xf80e],RL1
098db4  addb RL6,#0x1
098db6  cmpb RL6,#0x9
098dba  jmpr cc_C,0x098da4
098dbc  jmpa cc_UC,0x099352
098dc0  LAB_098dc0: cmpb RL1,#0x29
098dc4  jmpr cc_EQ,0x098e06
098dc6  cmpb RL1,#0x33
098dca  jmpr cc_EQ,0x098e12
098dcc  cmpb RL1,#0x2a
098dd0  jmpr cc_EQ,0x098e1a
098dd2  cmpb RL1,#0x32
098dd6  jmpa cc_EQ,0x099078
098dda  cmpb RL1,#0x1e
098dde  jmpa cc_EQ,0x099084
098de2  cmpb RL1,#0x1f
098de6  jmpa cc_EQ,0x0991f4
098dea  cmpb RL1,#0x1c
098dee  jmpa cc_EQ,0x0992ce
098df2  cmpb RL1,#0x1b
098df6  jmpa cc_EQ,0x0992f4
098dfa  cmpb RL1,#0x1d
098dfe  jmpa cc_EQ,0x099320
098e02  jmpa cc_UC,0x09934e
098e06  LAB_098e06: mov 0xf806,0xff1c
098e0a  calls 0x09979a
098e0e  jmpa cc_UC,0x099352
098e12  LAB_098e12: calls 0x099592
098e16  jmpa cc_UC,0x099352
098e1a  LAB_098e1a: mov r9,[r7+#0x2]
098e1e  mov r12,r9
098e20  add r12,#0x6
098e22  movb RL6,[r12]
098e24  movbz r8,RL6
098e26  cmp r8,#0xff
098e2a  jmpa cc_EQ,0x099034
098e2e  mov r8,0xb40e
098e32  mov r6,[r8]
098e34  or r6,#0xcfff
098e38  cmp r6,#0xefff
098e3c  jmpa cc_NE,0x098f3a
098e40  movb RL6,[r12]
098e42  movb RL1,#0x0
098e44  movbz r6,RL6
098e46  mov r8,r6
098e48  shl r8,#0x3
098e4a  sub r8,r6
098e4c  shl r8,#0x1
098e4e  movb [r8+#0xf80e],RL1
098e52  mov r6,[r9]
098e54  mov r12,[r6+]
098e56  mov r13,[r6]
098e58  jnb r13.0xf,0x098e9a
098e5c  mov r6,[r9]
098e5e  mov r12,[r6+]
098e60  mov r13,[r6]
098e62  and r12,#0x0
098e64  and r13,#0x1fff
098e68  mov r12,r13
098e6a  mov r13,0xff1c
098e6e  mov [r0+#0x2],r12
098e72  mov [r0+#0x4],r13
098e76  shr r12,#0x5
098e78  mov r6,[r0+#0x2]
098e7c  shl r6,#0xb
098e7e  or r12,r6
098e80  mov r6,[r9]
098e82  mov r14,[r6+]
098e84  mov r15,[r6]
098e86  and r14,#0xe000
098e8a  and r15,#0x0
098e8c  mov r6,r15
098e8e  shr r14,#0x5
098e90  shr r15,#0x5
098e92  shl r6,#0xb
098e94  or r14,r6
098e96  or r12,r14
098e98  jmpr cc_UC,0x098eb4
098e9a  LAB_098e9a: mov r6,[r9]
098e9c  mov r12,[r6+]
098e9e  mov r13,[r6]
098ea0  shl r12,#0xd
098ea2  mov r6,[r9]
098ea4  mov r13,[r6+]
098ea6  mov r14,[r6]
098ea8  mov r6,r14
098eaa  shr r13,#0x3
098eac  shr r14,#0x3
098eae  shl r6,#0xd
098eb0  or r13,r6
098eb2  or r12,r13
098eb4  LAB_098eb4: mov [r8+#0xf80a],r12
098eb8  mov r6,[r9]
098eba  mov r12,[r6+]
098ebc  mov r13,[r6]
098ebe  jnb r13.0xf,0x098ee8
098ec2  mov r6,[r9]
098ec4  mov r12,[r6+]
098ec6  mov r13,[r6]
098ec8  and r12,#0x1fff
098ecc  shl r12,#0xb
098ece  mov r6,[r9]
098ed0  mov r13,[r6+]
098ed2  mov r14,[r6]
098ed4  and r13,#0x1fff
098ed8  and r14,#0x0
098eda  mov r6,r14
098edc  shr r13,#0x5
098ede  shr r14,#0x5
098ee0  shl r6,#0xb
098ee2  or r13,r6
098ee4  or r12,r13
098ee6  jmpr cc_UC,0x098eea
098ee8  LAB_098ee8: mov r12,#0x0
098eea  LAB_098eea: mov [r8+#0xf80c],r12
098eee  mov r12,r7
098ef0  add r12,#0x4
098ef2  movb RL6,[r12]
098ef4  movbz r6,RL6
098ef6  shl r6,#0x2
098ef8  bset r6.0x1
098efa  mov r13,r6
098efc  ashr r13,#0xf
098efe  mov r9,[r9]
098f00  mov r14,[r9+]
098f02  mov r15,[r9]
098f04  and r14,#0x0
098f06  and r15,#0x8000
098f0a  mov r14,r15
098f0c  shr r14,#0xf
098f0e  mov r15,0xff1c
098f12  or r6,r14
098f14  or r13,r15
098f16  add r6,r6
098f18  addc r13,r13
098f1a  add r6,r6
098f1c  addc r13,r13
098f1e  movb [r8+#0xf80f],RL6
098f22  mov r9,r12
098f24  mov r12,#0xf810
098f28  add r12,r8
098f2a  mov r13,r7
098f2c  add r13,#0x5
098f2e  movb RL6,[r9]
098f30  movbz r14,RL6
098f32  calls 0x0997ca
098f36  jmpa cc_UC,0x099352
098f3a  LAB_098f3a: movb RL6,[r12]
098f3c  movb RL1,#0x1
098f3e  movbz r6,RL6
098f40  mov r12,r6
098f42  shl r12,#0x3
098f44  sub r12,r6
098f46  shl r12,#0x1
098f48  movb [r12+#0xf80e],RL1
098f4c  mov r6,#0xfaff
098f50  mov [r8],r6
098f52  mov r12,r8
098f54  add r12,#0x7
098f56  mov r13,r7
098f58  add r13,#0x5
098f5a  movb RL2,[r7+#0x4]
098f5e  movbz r14,RL2
098f60  calls 0x0997ca
098f64  movb RL6,[r7+#0x4]
098f68  movbz r6,RL6
098f6a  shl r6,#0x2
098f6c  bset r6.0x1
098f6e  mov r12,r6
098f70  ashr r12,#0xf
098f72  mov r13,[r9]
098f74  mov r14,[r13+]
098f76  mov r15,[r13]
098f78  and r14,#0x0
098f7a  and r15,#0x8000
098f7e  mov r14,r15
098f80  shr r14,#0xf
098f82  mov r15,0xff1c
098f86  or r6,r14
098f88  or r12,r15
098f8a  add r6,r6
098f8c  addc r12,r12
098f8e  add r6,r6
098f90  addc r12,r12
098f92  movb [r8+#0x6],RL6
098f96  mov r6,[r9]
098f98  mov r12,[r6+]
098f9a  mov r13,[r6]
098f9c  jnb r13.0xf,0x098fde
098fa0  mov r6,[r9]
098fa2  mov r12,[r6+]
098fa4  mov r13,[r6]
098fa6  and r12,#0x0
098fa8  and r13,#0x1fff
098fac  mov r12,r13
098fae  mov r13,0xff1c
098fb2  mov [r0+#0x6],r12
098fb6  mov [r0+#0x8],r13
098fba  shr r12,#0x5
098fbc  mov r6,[r0+#0x6]
098fc0  shl r6,#0xb
098fc2  or r12,r6
098fc4  mov r6,[r9]
098fc6  mov r14,[r6+]
098fc8  mov r15,[r6]
098fca  and r14,#0xe000
098fce  and r15,#0x0
098fd0  mov r6,r15
098fd2  shr r14,#0x5
098fd4  shr r15,#0x5
098fd6  shl r6,#0xb
098fd8  or r14,r6
098fda  or r12,r14
098fdc  jmpr cc_UC,0x098ff8
098fde  LAB_098fde: mov r6,[r9]
098fe0  mov r12,[r6+]
098fe2  mov r13,[r6]
098fe4  shl r12,#0xd
098fe6  mov r6,[r9]
098fe8  mov r13,[r6+]
098fea  mov r14,[r6]
098fec  mov r6,r14
098fee  shr r13,#0x3
098ff0  shr r14,#0x3
098ff2  shl r6,#0xd
098ff4  or r13,r6
098ff6  or r12,r13
098ff8  LAB_098ff8: mov [r8+#0x2],r12
098ffc  mov r6,[r9]
098ffe  mov r12,[r6+]
099000  mov r13,[r6]
099002  jnb r13.0xf,0x09902c
099006  mov r6,[r9]
099008  mov r12,[r6+]
09900a  mov r13,[r6]
09900c  and r12,#0x1fff
099010  shl r12,#0xb
099012  mov r9,[r9]
099014  mov r6,[r9+]
099016  mov r13,[r9]
099018  and r6,#0x1fff
09901c  and r13,#0x0
09901e  mov r9,r13
099020  shr r6,#0x5
099022  shr r13,#0x5
099024  shl r9,#0xb
099026  or r6,r9
099028  or r12,r6
09902a  jmpr cc_UC,0x09902e
09902c  LAB_09902c: mov r12,#0x0
09902e  LAB_09902e: mov [r8+#0x4],r12
099032  jmpr cc_UC,0x09906e
099034  LAB_099034: mov r8,[r9+#0x2]
099038  mov r9,#0xfaff
09903c  mov [r8],r9
09903e  mov r12,r8
099040  add r12,#0x7
099042  mov r13,r7
099044  add r13,#0x5
099046  movb RL6,[r7+#0x4]
09904a  movbz r14,RL6
09904c  calls 0x0997ca
099050  mov r12,r8
099052  add r12,#0x6
099054  movb RL6,[r12]
099056  andb RL6,#0xf
09905a  movb [r12],RL6
09905c  movb RL6,[r7+#0x4]
099060  movbz r6,RL6
099062  shl r6,#0x4
099064  andb RL6,#0xf0
099068  movb RL1,[r12]
09906a  orb RL1,RL6
09906c  movb [r12],RL1
09906e  LAB_09906e: mov r9,#0xe7ff
099072  mov [r8],r9
099074  jmpa cc_UC,0x099352
099078  LAB_099078: mov r12,r7
09907a  calls 0x0997ae
09907e  movb [r0],RL4
099080  jmpa cc_UC,0x099352
099084  LAB_099084: movb RL6,0xcd55
099088  cmpb RL6,#0x3
09908a  jmpr cc_NE,0x0990a6
09908c  movb 0xcd55,0xff1c
099090  movb RL6,#0x22
099094  movb 0xf802,RL6
099098  movb 0xf804,0xff1c
09909c  mov r12,#0xf802
0990a0  calls 0x099822
0990a4  movb [r0],RL4
0990a6  LAB_0990a6: mov r12,r7
0990a8  add r12,#0x4
0990aa  calls 0x09954e
0990ae  movb RL6,RL4
0990b0  movbz r8,RL6
0990b2  cmp r8,#0xc
0990b6  jmpa cc_NE,0x0991b8
0990ba  movb RL6,#0x0
0990bc  movb RL1,0xf80e
0990c0  cmpb RL1,#0x1
0990c2  jmpr cc_EQ,0x0990e0
0990c4  LAB_0990c4: addb RL6,#0x1
0990c6  movbz r8,RL6
0990c8  cmp r8,#0x8
0990cc  jmpr cc_SGE,0x0990e0
0990ce  movbz r8,RL6
0990d0  mov r9,r8
0990d2  shl r9,#0x3
0990d4  sub r9,r8
0990d6  shl r9,#0x1
0990d8  movb RL1,[r9+#0xf80e]
0990dc  cmpb RL1,#0x1
0990de  jmpr cc_NE,0x0990c4
0990e0  LAB_0990e0: mov r12,#0xf80e
0990e4  movbz r8,RL6
0990e6  mov r9,r8
0990e8  shl r9,#0x3
0990ea  sub r9,r8
0990ec  shl r9,#0x1
0990ee  add r12,r9
0990f0  movb RL1,[r12]
0990f2  cmpb RL1,#0x1
0990f4  jmpr cc_NE,0x099120
0990f6  movb RL1,#0x20
0990fa  movb 0xf7f4,RL1
0990fe  movbz r8,RL6
099100  shl r8,#0x1
099102  mov r9,[r8+#0xb3fc]
099106  mov 0xf7f6,r9
09910a  movb RL6,#0x3
09910c  movb 0xf7f8,RL6
099110  mov r8,r12
099112  mov r12,#0xf7f4
099116  calls 0x098546
09911a  mov r12,r8
09911c  movb RL6,#0x2
09911e  movb [r12],RL6
099120  LAB_099120: movb RL6,#0x0
099122  movb RL1,0xf80e
099126  jmpr cc_EQ,0x099142
099128  LAB_099128: addb RL6,#0x1
09912a  movbz r8,RL6
09912c  cmp r8,#0x8
099130  jmpr cc_SGE,0x099142
099132  movbz r8,RL6
099134  mov r9,r8
099136  shl r9,#0x3
099138  sub r9,r8
09913a  shl r9,#0x1
09913c  movb RL1,[r9+#0xf80e]
099140  jmpr cc_NE,0x099128
099142  LAB_099142: mov r13,#0xf80e
099146  movbz r8,RL6
099148  mov r12,r8
09914a  shl r12,#0x3
09914c  sub r12,r8
09914e  shl r12,#0x1
099150  add r13,r12
099152  movb RL6,[r13]
099154  jmpa cc_NE,0x0991da
099158  mov r8,0xb40e
09915c  mov r9,[r8]
09915e  or r9,#0xcfff
099162  cmp r9,#0xefff
099166  jmpr cc_NE,0x09916e
099168  subb 0xcd53,0xff1e
09916c  jmpr cc_UC,0x0991da
09916e  LAB_09916e: movb RL6,#0x1
099170  movb [r13],RL6
099172  mov r9,#0xfaff
099176  mov [r8],r9
099178  mov r13,[r12+#0xf80a]
09917c  mov [r8+#0x2],r13
099180  mov r13,[r12+#0xf80c]
099184  mov [r8+#0x4],r13
099188  mov r13,#0xf80f
09918c  add r13,r12
09918e  movb RL1,[r13]
099190  movb [r8+#0x6],RL1
099194  mov r14,r12
099196  mov r12,r8
099198  add r12,#0x7
09919a  mov r15,r13
09919c  mov r13,#0xf810
0991a0  add r13,r14
0991a2  movb RL1,[r15]
0991a4  movbz r14,RL1
0991a6  and r14,#0xf0
0991aa  ashr r14,#0x4
0991ac  calls 0x0997ca
0991b0  mov r9,#0xe7ff
0991b4  mov [r8],r9
0991b6  jmpr cc_UC,0x0991da
0991b8  LAB_0991b8: movb RL1,#0x20
0991bc  movb 0xf7f4,RL1
0991c0  movbz r8,RL6
0991c2  shl r8,#0x1
0991c4  mov r9,[r8+#0xb3c4]
0991c8  mov 0xf7f6,r9
0991cc  movb RL6,#0x3
0991ce  movb 0xf7f8,RL6
0991d2  mov r12,#0xf7f4
0991d6  calls 0x098546
0991da  LAB_0991da: extr #0x1
0991dc  bclr 0xff86.0x6
0991de  mov r8,[r7+#0x4]
0991e2  jmpa cc_NE,0x0992c6
0991e6  mov r8,r7
0991e8  add r8,#0x2
0991ea  movb RL6,[r8]
0991ec  bclr r6.0x0
0991ee  movb [r8],RL6
0991f0  jmpa cc_UC,0x0992c6
0991f4  LAB_0991f4: movb RL6,0xcd55
0991f8  cmpb RL6,#0x3
0991fa  jmpr cc_NE,0x099216
0991fc  movb 0xcd55,0xff1c
099200  movb RL6,#0x22
099204  movb 0xf802,RL6
099208  movb 0xf804,0xff1c
09920c  mov r12,#0xf802
099210  calls 0x099822
099214  movb [r0],RL4
099216  LAB_099216: movb RL6,#0x21
09921a  movb 0xf7f4,RL6
09921e  mov r12,r7
099220  add r12,#0x6
099222  calls 0x09954e
099226  movb RL6,RL4
099228  movbz r8,RL6
09922a  shl r8,#0x1
09922c  mov r9,[r8+#0xb3c4]
099230  mov 0xf7f6,r9
099234  movb RL1,#0x0
099236  cmpb RL6,#0xe
09923a  jmpr cc_EQ,0x099284
09923c  mov r8,[r9+#0x2]
099240  movb RL6,[r8+#0x6]
099244  and r6,#0xf0
099248  ashr r6,#0x4
09924a  movb 0xf7f8,RL6
09924e  mov r12,[r8]
099250  or r12,#0xfcff
099254  cmp r12,#0xfeff
099258  jmpr cc_NE,0x0992a0
09925a  LAB_09925a: movb RL1,#0x1
09925c  mov r9,#0xfdff
099260  mov [r8],r9
099262  mov r6,r1
099264  mov r12,#0xf7f9
099268  mov r13,r8
09926a  add r13,#0x7
09926c  movbz r14,0xf7f8
099270  calls 0x0997ca
099274  mov r1,r6
099276  mov r9,[r8]
099278  or r9,#0xfcff
09927c  cmp r9,#0xfeff
099280  jmpr cc_EQ,0x09925a
099282  jmpr cc_UC,0x0992a0
099284  LAB_099284: movb RL1,#0x1
099286  movb RL6,0xf808
09928a  movb 0xf7f8,RL6
09928e  mov r8,r1
099290  mov r12,#0xf7f9
099294  mov r13,#0xcd56
099298  movbz r14,RL6
09929a  calls 0x0997ca
09929e  mov r1,r8
0992a0  LAB_0992a0: cmpb RL1,#0x0
0992a2  jmpr cc_EQ,0x0992b2
0992a4  mov r12,#0xf7f4
0992a8  calls 0x098546
0992ac  movb RL6,[r0]
0992ae  orb RL6,RL4
0992b0  movb [r0],RL6
0992b2  LAB_0992b2: extr #0x1
0992b4  bclr 0xff86.0x6
0992b6  mov r8,[r7+#0x6]
0992ba  jmpr cc_NE,0x0992c6
0992bc  mov r8,r7
0992be  add r8,#0x2
0992c0  movb RL6,[r8]
0992c2  bclr r6.0x1
0992c4  movb [r8],RL6
0992c6  LAB_0992c6: extr #0x1
0992c8  bset 0xff86.0x6
0992ca  jmpa cc_UC,0x099352
0992ce  LAB_0992ce: extr #0x1
0992d0  bclr 0xff86.0x6
0992d2  mov r8,r7
0992d4  add r8,#0x2
0992d6  movb RL6,[r8]
0992d8  bclr r6.0x2
0992da  movb [r8],RL6
0992dc  extr #0x1
0992de  bset 0xff86.0x6
0992e0  movb RL6,#0x3
0992e2  movb 0xcd55,RL6
0992e6  movb RL1,#0x22
0992ea  movb 0xf802,RL1
0992ee  movb 0xf804,RL6
0992f2  jmpr cc_UC,0x099314
0992f4  LAB_0992f4: extr #0x1
0992f6  bclr 0xff86.0x6
0992f8  mov r8,r7
0992fa  add r8,#0x2
0992fc  movb RL6,[r8]
0992fe  bclr r6.0x4
099300  movb [r8],RL6
099302  extr #0x1
099304  bset 0xff86.0x6
099306  movb RL6,#0x22
09930a  movb 0xf802,RL6
09930e  movb RL1,#0x2
099310  movb 0xf804,RL1
099314  LAB_099314: mov r12,#0xf802
099318  calls 0x099822
09931c  movb [r0],RL4
09931e  jmpr cc_UC,0x099352
099320  LAB_099320: extr #0x1
099322  bclr 0xff86.0x6
099324  mov r8,r7
099326  add r8,#0x2
099328  movb RL6,[r8]
09932a  bclr r6.0x3
09932c  movb [r8],RL6
09932e  extr #0x1
099330  bset 0xff86.0x6
099332  movb RL6,#0x22
099336  movb 0xf802,RL6
09933a  movb RL1,#0x1
09933c  movb 0xf804,RL1
099340  mov r12,#0xf802
099344  calls 0x099822
099348  movb [r0],RL4
09934a  bclr 0xfd38.0x2
09934c  jmpr cc_UC,0x099352
09934e  LAB_09934e: subb 0xcd54,0xff1e
099352  LAB_099352: movb RL6,[r0+#0x1]
099356  jmpr cc_NE,0x099366
099358  movb RL1,[r7+#0x2]
09935c  jmpr cc_EQ,0x099366
09935e  bor 0xfdf8.0xd,0xfdf4.0xd
099362  bmov 0xfdf4.0xd,0xfdf6.0xd
099366  LAB_099366: movb RL4,[r0]
099368  add r0,#0xa
09936c  mov r6,[r0+]
09936e  mov r7,[r0+]
099370  mov r8,[r0+]
099372  mov r9,[r0+]
099374  rets
*/
