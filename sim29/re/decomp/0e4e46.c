// can_drv_process @ 0e4e46  (1910 bytes)

/* CAN1 controller driver (state v_can_drv_state 0xF9F2: 0 off, 0x20 on): code 0 processes ISR flags
   0xF9DA (tx/rx/bus-off/warn) and re-raises event bit 2; 0x28 start, 0x29 stop, 0x2A tx (MO1 mux
   queue + MO13), 0x32 status (S75 098d26) */

byte can_drv_process(ushort param_1)

{
  short sVar1;
  char cVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  bool bVar5;
  byte bVar6;
  byte bVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  char local_e;
  
  uVar8 = DAT_0906f4;
  bVar6 = 0;
  cVar2 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  local_e = cVar2;
  if (cVar2 == '\0') {
    uVar9 = param_1 + 2;
    if ((*(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 4) != 0) {
      local_e = '\x1c';
    }
    if ((*(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 0x10) != 0) {
      local_e = '\x1b';
    }
    if ((*(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 2) != 0) {
      local_e = '\x1f';
    }
    if ((*(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 1) != 0) {
      local_e = '\x1e';
    }
    if ((*(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 8) != 0) {
      local_e = '\x1d';
    }
  }
  sVar1 = v_can_drv_state;
  if (sVar1 == 0) {
    if (local_e == '(') {
      v_can_drv_state = 0x20;
      can_hw_start();
      DAT_00f576 = 0;
      bVar7 = 0;
      do {
        (&DAT_00f9fa)[(ushort)bVar7 * 0xe] = 2;
        bVar7 = bVar7 + 1;
      } while (bVar7 < 0xc);
    }
    else {
      DAT_00f577 = DAT_00f577 + '\x01';
    }
  }
  else if (sVar1 == 0x20) {
    if (local_e == ')') {
      v_can_drv_state = 0;
      can_hw_stop();
    }
    else if (local_e == '2') {
      can_hw_init();
    }
    else if (local_e == '*') {
      uVar9 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
      if (*(char *)((uint3)(uVar9 + 6 & 0x3fff) + 0xf0000) == -1) {
        uVar8 = *(ushort *)((uint3)(uVar9 + 2 & 0x3fff) + 0xf0000);
        *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0xfaff;
        can_memcpy_thunk(uVar8 + 7,param_1 + 5,
                         *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000));
        uVar9 = uVar8 + 6;
        *(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000) =
             *(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 0xf;
        *(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000) =
             *(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000) |
             *(char *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000) << 4;
        *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0xe7ff;
      }
      else if ((*(ushort *)((uint3)(DAT_0906f4 & 0x3fff) + 0xf0000) | 0xcfff) == 0xefff) {
        bVar7 = *(byte *)((uint3)(uVar9 + 6 & 0x3fff) + 0xf0000);
        (&DAT_00f9fa)[(ushort)bVar7 * 0xe] = 0;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + 2U & 0x3fff) + 0xf0000) &
            0x8000) == 0) {
          uVar8 = *(ushort *)((uint3)(uVar9 & 0x3fff) + 0xf0000);
          uVar8 = *(short *)((uint3)(*(ushort *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 0x3fff) +
                            0xf0000) << 0xd |
                  *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) >> 3 |
                  *(short *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) << 0xd;
        }
        else {
          uVar8 = (*(ushort *)
                    ((uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + 2U & 0x3fff) + 0xf0000)
                  & 0x1fff) >> 5 |
                  *(short *)((uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
                            0xf0000) << 0xb |
                  (*(ushort *)
                    ((uint3)(*(ushort *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) &
                  0xe000) >> 5;
        }
        *(ushort *)((int3)&DAT_00f9f6 + (uint3)((ushort)bVar7 * 0xe)) = uVar8;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + 2U & 0x3fff) + 0xf0000) &
            0x8000) == 0) {
          uVar8 = 0;
        }
        else {
          uVar8 = *(short *)((uint3)(*(ushort *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 0x3fff) +
                            0xf0000) << 0xb |
                  (*(ushort *)
                    ((uint3)(*(ushort *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) &
                  0x1fff) >> 5;
        }
        *(ushort *)((int3)&DAT_00f9f8 + (uint3)((ushort)bVar7 * 0xe)) = uVar8;
        (&DAT_00f9fb)[(ushort)bVar7 * 0xe] =
             (*(char *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000) << 2 | 2U |
             (byte)((ushort)*(undefined2 *)
                             ((uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
                             0xf0000) >> 0xf)) << 2;
        can_memcpy_thunk((ushort)bVar7 * 0xe + -0x604,param_1 + 5,
                         *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000));
      }
      else {
        (&DAT_00f9fa)[(ushort)*(byte *)((uint3)(uVar9 + 6 & 0x3fff) + 0xf0000) * 0xe] = 1;
        *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0xfaff;
        can_memcpy_thunk(uVar8 + 7,param_1 + 5,
                         *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000));
        *(byte *)((uint3)(uVar8 + 6 & 0x3fff) + 0xf0000) =
             (*(char *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000) << 2 | 2U |
             (byte)((ushort)*(undefined2 *)
                             ((uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
                             0xf0000) >> 0xf)) << 2;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + 2U & 0x3fff) + 0xf0000) &
            0x8000) == 0) {
          uVar10 = *(ushort *)((uint3)(uVar9 & 0x3fff) + 0xf0000);
          uVar10 = *(short *)((uint3)(*(ushort *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 0x3fff) +
                             0xf0000) << 0xd |
                   *(ushort *)((uint3)(uVar10 & 0x3fff) + 0xf0000) >> 3 |
                   *(short *)((uint3)(uVar10 + 2 & 0x3fff) + 0xf0000) << 0xd;
        }
        else {
          uVar10 = (*(ushort *)
                     ((uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + 2U & 0x3fff) + 0xf0000
                     ) & 0x1fff) >> 5 |
                   *(short *)((uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
                             0xf0000) << 0xb |
                   (*(ushort *)
                     ((uint3)(*(ushort *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) &
                   0xe000) >> 5;
        }
        *(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) = uVar10;
        if ((*(ushort *)
              ((uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + 2U & 0x3fff) + 0xf0000) &
            0x8000) == 0) {
          uVar9 = 0;
        }
        else {
          uVar9 = *(short *)((uint3)(*(ushort *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 0x3fff) +
                            0xf0000) << 0xb |
                  (*(ushort *)
                    ((uint3)(*(ushort *)((uint3)(uVar9 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) &
                  0x1fff) >> 5;
        }
        *(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) = uVar9;
        *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0xe7ff;
      }
    }
    else if (local_e == '3') {
      bVar6 = can_hw_bus_status(param_1);
    }
    else if (local_e == '\x1e') {
      if (DAT_00f578 == '\x03') {
        DAT_00f578 = '\0';
        DAT_00f9ee = 0x22;
        DAT_00f9f0 = 0;
        bVar6 = can_nm_sm(0xf9ee);
      }
      bVar7 = can_msgobj_int_ack(param_1 + 4);
      if (bVar7 == 0) {
        bVar7 = 0;
        while ((bVar7 < 0xb && ((&DAT_00f9fa)[(ushort)bVar7 * 0xe] != '\x01'))) {
          bVar7 = bVar7 + 1;
        }
        if (*(char *)((uint3)((ushort)bVar7 * 0xe - 0x606 & 0x3fff) + 0xf0000) == '\x01') {
          DAT_00f9e0 = 0x20;
          DAT_00f9e2 = *(undefined2 *)((uint3)bVar7 * 2 + 0x906dc);
          DAT_00f9e4 = 3;
          can_isotp(0xf9e0);
          (&DAT_00f9fa)[(ushort)bVar7 * 0xe] = 2;
        }
        uVar8 = DAT_0906f4;
        bVar7 = 0;
        while ((bVar7 < 0xb && ((&DAT_00f9fa)[(ushort)bVar7 * 0xe] != '\0'))) {
          bVar7 = bVar7 + 1;
        }
        uVar9 = (ushort)bVar7 * 0xe - 0x606;
        if ((*(char *)((uint3)(uVar9 & 0x3fff) + 0xf0000) == '\0') &&
           ((*(ushort *)((uint3)(DAT_0906f4 & 0x3fff) + 0xf0000) | 0xcfff) != 0xefff)) {
          *(undefined1 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 1;
          *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0xfaff;
          *(undefined2 *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) =
               *(undefined2 *)((int3)&DAT_00f9f6 + (uint3)((ushort)bVar7 * 0xe));
          *(undefined2 *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) =
               *(undefined2 *)((int3)&DAT_00f9f8 + (uint3)((ushort)bVar7 * 0xe));
          *(undefined1 *)((uint3)(uVar8 + 6 & 0x3fff) + 0xf0000) =
               *(undefined1 *)((uint3)((ushort)bVar7 * 0xe - 0x605 & 0x3fff) + 0xf0000);
          can_memcpy_thunk(uVar8 + 7,(ushort)bVar7 * 0xe + -0x604,
                           (short)((byte)(&DAT_00f9fb)[(ushort)bVar7 * 0xe] & 0xf0) >> 4);
          *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0xe7ff;
        }
      }
      else {
        DAT_00f9e0 = 0x20;
        DAT_00f9e2 = *(undefined2 *)((uint3)bVar7 * 2 + 0x9069a);
        DAT_00f9e4 = 3;
        can_isotp(0xf9e0);
      }
      uVar8 = CC7IC;
      CC7IC = uVar8 & 0xffbf;
      if (*(short *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000) == 0) {
        *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) =
             *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0xfe;
      }
      uVar8 = CC7IC;
      CC7IC = uVar8 | 0x40;
    }
    else if (local_e == '\x1f') {
      if (DAT_00f578 == '\x03') {
        DAT_00f578 = '\0';
        DAT_00f9ee = 0x22;
        DAT_00f9f0 = 0;
        bVar6 = can_nm_sm(0xf9ee);
      }
      DAT_00f9e0 = 0x21;
      bVar7 = can_msgobj_int_ack(param_1 + 6);
      sVar1 = *(short *)((uint3)bVar7 * 2 + 0x9069a);
      DAT_00f9e2 = sVar1;
      bVar5 = false;
      if (bVar7 == 0xe) {
        bVar7 = DAT_00f9f4._0_1_;
        DAT_00f9e4 = bVar7;
        if (bVar7 < 9) {
          bVar5 = true;
          can_memcpy_thunk(0xf9e5,0xf579,bVar7);
        }
      }
      else {
        uVar8 = *(ushort *)((uint3)(sVar1 + 2U & 0x3fff) + 0xf0000);
        DAT_00f9e4 = (char)((short)(*(byte *)((uint3)(uVar8 + 6 & 0x3fff) + 0xf0000) & 0xf0) >> 4);
        while ((*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) | 0xfcff) == 0xfeff) {
          bVar7 = DAT_00f9e4;
          if (bVar7 < 9) {
            bVar5 = true;
            *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0xfdff;
            uVar3 = DAT_00f9e4;
            can_memcpy_thunk(0xf9e5,uVar8 + 7,uVar3);
          }
        }
      }
      if (bVar5) {
        bVar7 = can_isotp(0xf9e0);
        bVar6 = bVar6 | bVar7;
      }
      uVar8 = CC7IC;
      CC7IC = uVar8 & 0xffbf;
      if (*(short *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000) == 0) {
        *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) =
             *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0xfd;
      }
      uVar8 = CC7IC;
      CC7IC = uVar8 | 0x40;
    }
    else if (local_e == '\x1c') {
      uVar8 = CC7IC;
      CC7IC = uVar8 & 0xffbf;
      *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0xfb;
      uVar8 = CC7IC;
      CC7IC = uVar8 | 0x40;
      DAT_00f578 = '\x03';
      DAT_00f9ee = 0x22;
      DAT_00f9f0 = 3;
      bVar6 = can_nm_sm(0xf9ee);
    }
    else if (local_e == '\x1b') {
      uVar8 = CC7IC;
      CC7IC = uVar8 & 0xffbf;
      *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0xef;
      uVar8 = CC7IC;
      CC7IC = uVar8 | 0x40;
      DAT_00f9ee = 0x22;
      DAT_00f9f0 = 2;
      bVar6 = can_nm_sm(0xf9ee);
    }
    else if (local_e == '\x1d') {
      uVar8 = CC7IC;
      CC7IC = uVar8 & 0xffbf;
      *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0xf7;
      uVar8 = CC7IC;
      CC7IC = uVar8 | 0x40;
      DAT_00f9ee = 0x22;
      DAT_00f9f0 = 1;
      bVar6 = can_nm_sm(0xf9ee);
    }
    else {
      DAT_00f577 = DAT_00f577 + '\x01';
    }
  }
  else {
    DAT_00f577 = DAT_00f577 + '\x01';
  }
  if ((cVar2 == '\0') && (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) != '\0')) {
    uVar9 = v_sched_evt_ovf;
    uVar8 = v_os_event_pend;
    uVar10 = v_sched_evt_ovf;
    v_sched_evt_ovf = uVar10 & 0xfffb | uVar9 & 4 | uVar8 & 4;
    uVar4 = v_os_event_pend;
    uVar9 = v_sched_evt_en;
    uVar8 = v_os_event_pend;
    v_os_event_pend = uVar8 & 0xfffb | uVar9 & 4;
  }
  return bVar6;
}


/* ---- disassembly ----
0e4e46  mov [-r0],r12
0e4e48  mov [-r0],r9
0e4e4a  mov [-r0],r8
0e4e4c  mov [-r0],r7
0e4e4e  mov [-r0],r6
0e4e50  sub r0,#0x4
0e4e52  movb RL7,#0x0
0e4e54  movb RL4,[r12]
0e4e56  movb [r0+#0x2],RL4
0e4e5a  movb [r0],RL4
0e4e5c  movb RL5,[r0+#0x2]
0e4e60  cmpb RL5,#0x0
0e4e62  jmpr cc_NE,0x0e4ebc
0e4e64  mov r1,r12
0e4e66  add r1,#0x2
0e4e68  movb RL3,[r1]
0e4e6a  movbz r4,RL3
0e4e6c  and r4,#0x4
0e4e6e  cmp r4,#0x0
0e4e70  jmpr cc_EQ,0x0e4e78
0e4e72  movb RL4,#0x1c
0e4e76  movb [r0],RL4
0e4e78  LAB_0e4e78: movb RL4,[r1]
0e4e7a  movbz r4,RL4
0e4e7c  and r4,#0x10
0e4e80  cmp r4,#0x0
0e4e82  jmpr cc_EQ,0x0e4e8a
0e4e84  movb RL4,#0x1b
0e4e88  movb [r0],RL4
0e4e8a  LAB_0e4e8a: movb RL4,[r1]
0e4e8c  movbz r4,RL4
0e4e8e  and r4,#0x2
0e4e90  cmp r4,#0x0
0e4e92  jmpr cc_EQ,0x0e4e9a
0e4e94  movb RL4,#0x1f
0e4e98  movb [r0],RL4
0e4e9a  LAB_0e4e9a: movb RL4,[r1]
0e4e9c  movbz r4,RL4
0e4e9e  and r4,#0x1
0e4ea0  cmp r4,#0x0
0e4ea2  jmpr cc_EQ,0x0e4eaa
0e4ea4  movb RL4,#0x1e
0e4ea8  movb [r0],RL4
0e4eaa  LAB_0e4eaa: movb RL4,[r1]
0e4eac  movbz r4,RL4
0e4eae  and r4,#0x8
0e4eb2  cmp r4,#0x0
0e4eb4  jmpr cc_EQ,0x0e4ebc
0e4eb6  movb RL4,#0x1d
0e4eba  movb [r0],RL4
0e4ebc  LAB_0e4ebc: mov r4,0xf9f2
0e4ec0  cmp r4,#0x0
0e4ec2  jmpr cc_EQ,0x0e4ece
0e4ec4  cmp r4,#0x20
0e4ec8  jmpr cc_EQ,0x0e4f0c
0e4eca  jmpa cc_UC,0x0e558c
0e4ece  LAB_0e4ece: movb RL4,[r0]
0e4ed0  cmpb RL4,#0x28
0e4ed4  jmpr cc_NE,0x0e4f04
0e4ed6  mov r4,#0x20
0e4eda  mov 0xf9f2,r4
0e4ede  calls 0x0e57b0
0e4ee2  movb 0xf576,0xff1c
0e4ee6  movb RL6,#0x0
0e4ee8  LAB_0e4ee8: movb RL4,#0x2
0e4eea  movbz r5,RL6
0e4eec  mov r2,r5
0e4eee  shl r2,#0x3
0e4ef0  sub r2,r5
0e4ef2  shl r2,#0x1
0e4ef4  movb [r2+#0xf9fa],RL4
0e4ef8  addb RL6,#0x1
0e4efa  cmpb RL6,#0xc
0e4efe  jmpr cc_C,0x0e4ee8
0e4f00  jmpa cc_UC,0x0e5590
0e4f04  LAB_0e4f04: subb 0xf577,0xff1e
0e4f08  jmpa cc_UC,0x0e5590
0e4f0c  LAB_0e4f0c: movb RL4,[r0]
0e4f0e  cmpb RL4,#0x29
0e4f12  jmpr cc_EQ,0x0e4f54
0e4f14  cmpb RL4,#0x32
0e4f18  jmpr cc_EQ,0x0e4f60
0e4f1a  cmpb RL4,#0x2a
0e4f1e  jmpr cc_EQ,0x0e4f68
0e4f20  cmpb RL4,#0x33
0e4f24  jmpa cc_EQ,0x0e5256
0e4f28  cmpb RL4,#0x1e
0e4f2c  jmpa cc_EQ,0x0e5264
0e4f30  cmpb RL4,#0x1f
0e4f34  jmpa cc_EQ,0x0e5404
0e4f38  cmpb RL4,#0x1c
0e4f3c  jmpa cc_EQ,0x0e54f0
0e4f40  cmpb RL4,#0x1b
0e4f44  jmpa cc_EQ,0x0e5526
0e4f48  cmpb RL4,#0x1d
0e4f4c  jmpa cc_EQ,0x0e5556
0e4f50  jmpa cc_UC,0x0e5586
0e4f54  LAB_0e4f54: mov 0xf9f2,0xff1c
0e4f58  calls 0x0e5a04
0e4f5c  jmpa cc_UC,0x0e5590
0e4f60  LAB_0e4f60: calls 0x0e57c0
0e4f64  jmpa cc_UC,0x0e5590
0e4f68  LAB_0e4f68: mov r4,[r0+#0xc]
0e4f6c  mov r9,[r4+#0x2]
0e4f70  mov r5,r9
0e4f72  add r5,#0x6
0e4f74  movb RL4,[r5]
0e4f76  movbz r4,RL4
0e4f78  cmp r4,#0xff
0e4f7c  jmpa cc_EQ,0x0e5208
0e4f80  mov r8,0x46f4
0e4f84  mov r4,[r8]
0e4f86  or r4,#0xcfff
0e4f8a  cmp r4,#0xefff
0e4f8e  jmpa cc_NE,0x0e50da
0e4f92  movb RL6,[r9+#0x6]
0e4f96  movb RL4,#0x0
0e4f98  movbz r5,RL6
0e4f9a  mov r2,r5
0e4f9c  shl r2,#0x3
0e4f9e  sub r2,r5
0e4fa0  shl r2,#0x1
0e4fa2  movb [r2+#0xf9fa],RL4
0e4fa6  mov r4,[r9]
0e4fa8  mov r10,[r4+]
0e4faa  mov r11,[r4]
0e4fac  and r10,#0x0
0e4fae  and r11,#0x8000
0e4fb2  mov r4,r10
0e4fb4  or r4,r11
0e4fb6  jmpr cc_EQ,0x0e4fba
0e4fb8  jmpr cc_UC,0x0e4fd6
0e4fba  LAB_0e4fba: mov r4,[r9]
0e4fbc  mov r10,[r4+]
0e4fbe  mov r11,[r4]
0e4fc0  shl r10,#0xd
0e4fc2  mov r4,[r9]
0e4fc4  mov r2,[r4+]
0e4fc6  mov r3,[r4]
0e4fc8  mov r4,r3
0e4fca  shr r2,#0x3
0e4fcc  shr r3,#0x3
0e4fce  shl r4,#0xd
0e4fd0  or r2,r4
0e4fd2  or r10,r2
0e4fd4  jmpr cc_UC,0x0e5018
0e4fd6  LAB_0e4fd6: mov r4,[r9]
0e4fd8  mov r10,[r4+]
0e4fda  mov r11,[r4]
0e4fdc  and r10,#0x0
0e4fde  and r11,#0x1fff
0e4fe2  mov r10,r11
0e4fe4  mov r11,0xff1c
0e4fe8  shr r10,#0x5
0e4fea  mov r4,[r9]
0e4fec  mov r2,[r4+]
0e4fee  mov r3,[r4]
0e4ff0  and r2,#0x0
0e4ff2  and r3,#0x1fff
0e4ff6  mov r2,r3
0e4ff8  mov r3,0xff1c
0e4ffc  shl r2,#0xb
0e4ffe  or r10,r2
0e5000  mov r4,[r9]
0e5002  mov r2,[r4+]
0e5004  mov r3,[r4]
0e5006  and r2,#0xe000
0e500a  and r3,#0x0
0e500c  mov r4,r3
0e500e  shr r2,#0x5
0e5010  shr r3,#0x5
0e5012  shl r4,#0xb
0e5014  or r2,r4
0e5016  or r10,r2
0e5018  LAB_0e5018: movbz r4,RL6
0e501a  mov r5,r4
0e501c  shl r5,#0x3
0e501e  sub r5,r4
0e5020  shl r5,#0x1
0e5022  mov [r5+#0xf9f6],r10
0e5026  mov r4,[r9]
0e5028  mov r10,[r4+]
0e502a  mov r11,[r4]
0e502c  and r10,#0x0
0e502e  and r11,#0x8000
0e5032  mov r4,r10
0e5034  or r4,r11
0e5036  jmpr cc_EQ,0x0e503a
0e5038  jmpr cc_UC,0x0e503e
0e503a  LAB_0e503a: mov r4,#0x0
0e503c  jmpr cc_UC,0x0e5064
0e503e  LAB_0e503e: mov r4,[r9]
0e5040  mov r10,[r4+]
0e5042  mov r11,[r4]
0e5044  mov r4,r10
0e5046  and r4,#0x1fff
0e504a  shl r4,#0xb
0e504c  mov r5,[r9]
0e504e  mov r10,[r5+]
0e5050  mov r11,[r5]
0e5052  and r10,#0x1fff
0e5056  and r11,#0x0
0e5058  mov r5,r11
0e505a  shr r10,#0x5
0e505c  shr r11,#0x5
0e505e  shl r5,#0xb
0e5060  or r10,r5
0e5062  or r4,r10
0e5064  LAB_0e5064: movbz r5,RL6
0e5066  mov r2,r5
0e5068  shl r2,#0x3
0e506a  sub r2,r5
0e506c  shl r2,#0x1
0e506e  mov [r2+#0xf9f8],r4
0e5072  mov r4,[r0+#0xc]
0e5076  add r4,#0x4
0e5078  movb RL5,[r4]
0e507a  movbz r4,RL5
0e507c  shl r4,#0x2
0e507e  or r4,#0x2
0e5080  mov r5,r4
0e5082  ashr r5,#0xf
0e5084  mov r2,[r9]
0e5086  mov r10,[r2+]
0e5088  mov r11,[r2]
0e508a  and r10,#0x0
0e508c  and r11,#0x8000
0e5090  mov r10,r11
0e5092  shr r10,#0xf
0e5094  mov r11,0xff1c
0e5098  or r4,r10
0e509a  or r5,r11
0e509c  add r4,r4
0e509e  addc r5,r5
0e50a0  add r4,r4
0e50a2  addc r5,r5
0e50a4  movbz r5,RL6
0e50a6  mov r2,r5
0e50a8  shl r2,#0x3
0e50aa  sub r2,r5
0e50ac  shl r2,#0x1
0e50ae  movb [r2+#0xf9fb],RL4
0e50b2  mov r12,#0xf9fc
0e50b6  movbz r4,RL6
0e50b8  mov r5,r4
0e50ba  shl r5,#0x3
0e50bc  sub r5,r4
0e50be  shl r5,#0x1
0e50c0  add r12,r5
0e50c2  mov r13,[r0+#0xc]
0e50c6  add r13,#0x5
0e50c8  mov r4,[r0+#0xc]
0e50cc  movb RL5,[r4+#0x4]
0e50d0  movbz r14,RL5
0e50d2  calls 0x0e5a40
0e50d6  jmpa cc_UC,0x0e5590
0e50da  LAB_0e50da: movb RL6,[r9+#0x6]
0e50de  movb RL4,#0x1
0e50e0  movbz r5,RL6
0e50e2  mov r2,r5
0e50e4  shl r2,#0x3
0e50e6  sub r2,r5
0e50e8  shl r2,#0x1
0e50ea  movb [r2+#0xf9fa],RL4
0e50ee  mov r4,#0xfaff
0e50f2  mov [r8],r4
0e50f4  mov r12,r8
0e50f6  add r12,#0x7
0e50f8  mov r13,[r0+#0xc]
0e50fc  add r13,#0x5
0e50fe  mov r4,[r0+#0xc]
0e5102  add r4,#0x4
0e5104  movb RL5,[r4]
0e5106  movbz r14,RL5
0e5108  calls 0x0e5a40
0e510c  mov r4,[r0+#0xc]
0e5110  movb RL5,[r4+#0x4]
0e5114  movbz r5,RL5
0e5116  shl r5,#0x2
0e5118  or r5,#0x2
0e511a  mov r10,r5
0e511c  mov r11,r10
0e511e  ashr r11,#0xf
0e5120  mov r5,[r9]
0e5122  mov r2,[r5+]
0e5124  mov r3,[r5]
0e5126  and r2,#0x0
0e5128  and r3,#0x8000
0e512c  mov r2,r3
0e512e  shr r2,#0xf
0e5130  mov r3,0xff1c
0e5134  or r10,r2
0e5136  or r11,r3
0e5138  add r10,r10
0e513a  addc r11,r11
0e513c  add r10,r10
0e513e  addc r11,r11
0e5140  mov r4,r10
0e5142  movb [r8+#0x6],RL4
0e5146  mov r4,[r9]
0e5148  mov r10,[r4+]
0e514a  mov r11,[r4]
0e514c  and r10,#0x0
0e514e  and r11,#0x8000
0e5152  mov r4,r10
0e5154  or r4,r11
0e5156  jmpr cc_EQ,0x0e515a
0e5158  jmpr cc_UC,0x0e5176
0e515a  LAB_0e515a: mov r4,[r9]
0e515c  mov r10,[r4+]
0e515e  mov r11,[r4]
0e5160  shl r10,#0xd
0e5162  mov r4,[r9]
0e5164  mov r2,[r4+]
0e5166  mov r3,[r4]
0e5168  mov r4,r3
0e516a  shr r2,#0x3
0e516c  shr r3,#0x3
0e516e  shl r4,#0xd
0e5170  or r2,r4
0e5172  or r10,r2
0e5174  jmpr cc_UC,0x0e51b8
0e5176  LAB_0e5176: mov r4,[r9]
0e5178  mov r10,[r4+]
0e517a  mov r11,[r4]
0e517c  and r10,#0x0
0e517e  and r11,#0x1fff
0e5182  mov r10,r11
0e5184  mov r11,0xff1c
0e5188  shr r10,#0x5
0e518a  mov r4,[r9]
0e518c  mov r2,[r4+]
0e518e  mov r3,[r4]
0e5190  and r2,#0x0
0e5192  and r3,#0x1fff
0e5196  mov r2,r3
0e5198  mov r3,0xff1c
0e519c  shl r2,#0xb
0e519e  or r10,r2
0e51a0  mov r4,[r9]
0e51a2  mov r2,[r4+]
0e51a4  mov r3,[r4]
0e51a6  and r2,#0xe000
0e51aa  and r3,#0x0
0e51ac  mov r4,r3
0e51ae  shr r2,#0x5
0e51b0  shr r3,#0x5
0e51b2  shl r4,#0xb
0e51b4  or r2,r4
0e51b6  or r10,r2
0e51b8  LAB_0e51b8: mov [r8+#0x2],r10
0e51bc  mov r4,[r9]
0e51be  mov r10,[r4+]
0e51c0  mov r11,[r4]
0e51c2  and r10,#0x0
0e51c4  and r11,#0x8000
0e51c8  mov r4,r10
0e51ca  or r4,r11
0e51cc  jmpr cc_EQ,0x0e51d0
0e51ce  jmpr cc_UC,0x0e51d4
0e51d0  LAB_0e51d0: mov r4,#0x0
0e51d2  jmpr cc_UC,0x0e51fa
0e51d4  LAB_0e51d4: mov r4,[r9]
0e51d6  mov r10,[r4+]
0e51d8  mov r11,[r4]
0e51da  mov r4,r10
0e51dc  and r4,#0x1fff
0e51e0  shl r4,#0xb
0e51e2  mov r5,[r9]
0e51e4  mov r10,[r5+]
0e51e6  mov r11,[r5]
0e51e8  and r10,#0x1fff
0e51ec  and r11,#0x0
0e51ee  mov r5,r11
0e51f0  shr r10,#0x5
0e51f2  shr r11,#0x5
0e51f4  shl r5,#0xb
0e51f6  or r10,r5
0e51f8  or r4,r10
0e51fa  LAB_0e51fa: mov [r8+#0x4],r4
0e51fe  mov r4,#0xe7ff
0e5202  mov [r8],r4
0e5204  jmpa cc_UC,0x0e5590
0e5208  LAB_0e5208: mov r8,[r9+#0x2]
0e520c  mov r4,#0xfaff
0e5210  mov [r8],r4
0e5212  mov r12,r8
0e5214  add r12,#0x7
0e5216  mov r13,[r0+#0xc]
0e521a  add r13,#0x5
0e521c  mov r4,[r0+#0xc]
0e5220  add r4,#0x4
0e5222  movb RL5,[r4]
0e5224  movbz r14,RL5
0e5226  calls 0x0e5a40
0e522a  mov r1,r8
0e522c  add r1,#0x6
0e522e  movb RL4,[r1]
0e5230  andb RL4,#0xf
0e5234  movb [r1],RL4
0e5236  mov r4,[r0+#0xc]
0e523a  movb RL5,[r4+#0x4]
0e523e  movbz r5,RL5
0e5240  shl r5,#0x4
0e5242  andb RL5,#0xf0
0e5246  movb RL4,[r1]
0e5248  orb RL4,RL5
0e524a  movb [r1],RL4
0e524c  mov r5,#0xe7ff
0e5250  mov [r8],r5
0e5252  jmpa cc_UC,0x0e5590
0e5256  LAB_0e5256: mov r12,[r0+#0xc]
0e525a  calls 0x0e5a20
0e525e  movb RL7,RL4
0e5260  jmpa cc_UC,0x0e5590
0e5264  LAB_0e5264: movb RL4,0xf578
0e5268  cmpb RL4,#0x3
0e526a  jmpr cc_NE,0x0e5286
0e526c  movb 0xf578,0xff1c
0e5270  movb RL4,#0x22
0e5274  movb 0xf9ee,RL4
0e5278  movb 0xf9f0,0xff1c
0e527c  mov r12,#0xf9ee
0e5280  calls 0x0e5ac2
0e5284  movb RL7,RL4
0e5286  LAB_0e5286: mov r12,[r0+#0xc]
0e528a  add r12,#0x4
0e528c  calls 0x0e576c
0e5290  movb RL6,RL4
0e5292  cmpb RL6,#0x0
0e5294  jmpa cc_NE,0x0e53c0
0e5298  movb RL6,#0x0
0e529a  jmpr cc_UC,0x0e529e
0e529c  LAB_0e529c: addb RL6,#0x1
0e529e  LAB_0e529e: movbz r4,RL6
0e52a0  cmp r4,#0xb
0e52a4  jmpr cc_SGE,0x0e52b8
0e52a6  movbz r4,RL6
0e52a8  mov r5,r4
0e52aa  shl r5,#0x3
0e52ac  sub r5,r4
0e52ae  shl r5,#0x1
0e52b0  movb RL4,[r5+#0xf9fa]
0e52b4  cmpb RL4,#0x1
0e52b6  jmpr cc_NE,0x0e529c
0e52b8  LAB_0e52b8: mov r4,#0xf9fa
0e52bc  movbz r5,RL6
0e52be  mov r2,r5
0e52c0  shl r2,#0x3
0e52c2  sub r2,r5
0e52c4  shl r2,#0x1
0e52c6  add r4,r2
0e52c8  movb RL5,[r4]
0e52ca  cmpb RL5,#0x1
0e52cc  jmpr cc_NE,0x0e5300
0e52ce  movb RL4,#0x20
0e52d2  movb 0xf9e0,RL4
0e52d6  movbz r4,RL6
0e52d8  shl r4,#0x1
0e52da  mov r5,[r4+#0x46dc]
0e52de  mov 0xf9e2,r5
0e52e2  movb RL4,#0x3
0e52e4  movb 0xf9e4,RL4
0e52e8  mov r12,#0xf9e0
0e52ec  calls 0x0e463a
0e52f0  movb RL4,#0x2
0e52f2  movbz r5,RL6
0e52f4  mov r2,r5
0e52f6  shl r2,#0x3
0e52f8  sub r2,r5
0e52fa  shl r2,#0x1
0e52fc  movb [r2+#0xf9fa],RL4
0e5300  LAB_0e5300: movb RL6,#0x0
0e5302  jmpr cc_UC,0x0e5306
0e5304  LAB_0e5304: addb RL6,#0x1
0e5306  LAB_0e5306: movbz r4,RL6
0e5308  cmp r4,#0xb
0e530c  jmpr cc_SGE,0x0e5320
0e530e  movbz r4,RL6
0e5310  mov r5,r4
0e5312  shl r5,#0x3
0e5314  sub r5,r4
0e5316  shl r5,#0x1
0e5318  movb RL4,[r5+#0xf9fa]
0e531c  cmpb RL4,#0x0
0e531e  jmpr cc_NE,0x0e5304
0e5320  LAB_0e5320: mov r1,#0xf9fa
0e5324  movbz r4,RL6
0e5326  mov r5,r4
0e5328  shl r5,#0x3
0e532a  sub r5,r4
0e532c  shl r5,#0x1
0e532e  add r1,r5
0e5330  movb RL4,[r1]
0e5332  cmpb RL4,#0x0
0e5334  jmpr cc_NE,0x0e53e2
0e5336  mov r8,0x46f4
0e533a  mov r4,[r8]
0e533c  or r4,#0xcfff
0e5340  cmp r4,#0xefff
0e5344  jmpr cc_EQ,0x0e53e2
0e5346  movb RL4,#0x1
0e5348  movb [r1],RL4
0e534a  mov r4,#0xfaff
0e534e  mov [r8],r4
0e5350  movbz r4,RL6
0e5352  mov r5,r4
0e5354  shl r5,#0x3
0e5356  sub r5,r4
0e5358  shl r5,#0x1
0e535a  mov r4,[r5+#0xf9f6]
0e535e  mov [r8+#0x2],r4
0e5362  movbz r4,RL6
0e5364  mov r5,r4
0e5366  shl r5,#0x3
0e5368  sub r5,r4
0e536a  shl r5,#0x1
0e536c  mov r4,[r5+#0xf9f8]
0e5370  mov [r8+#0x4],r4
0e5374  mov r4,#0xf9fb
0e5378  movbz r5,RL6
0e537a  mov r2,r5
0e537c  shl r2,#0x3
0e537e  sub r2,r5
0e5380  shl r2,#0x1
0e5382  add r4,r2
0e5384  movb RL5,[r4]
0e5386  movb [r8+#0x6],RL5
0e538a  mov r12,r8
0e538c  add r12,#0x7
0e538e  mov r13,#0xf9fc
0e5392  movbz r4,RL6
0e5394  mov r5,r4
0e5396  shl r5,#0x3
0e5398  sub r5,r4
0e539a  shl r5,#0x1
0e539c  add r13,r5
0e539e  movbz r4,RL6
0e53a0  mov r5,r4
0e53a2  shl r5,#0x3
0e53a4  sub r5,r4
0e53a6  shl r5,#0x1
0e53a8  movb RL4,[r5+#0xf9fb]
0e53ac  movbz r14,RL4
0e53ae  and r14,#0xf0
0e53b2  ashr r14,#0x4
0e53b4  calls 0x0e5a40
0e53b8  mov r4,#0xe7ff
0e53bc  mov [r8],r4
0e53be  jmpr cc_UC,0x0e53e2
0e53c0  LAB_0e53c0: movb RL4,#0x20
0e53c4  movb 0xf9e0,RL4
0e53c8  movbz r4,RL6
0e53ca  shl r4,#0x1
0e53cc  mov r5,[r4+#0x469a]
0e53d0  mov 0xf9e2,r5
0e53d4  movb RL4,#0x3
0e53d6  movb 0xf9e4,RL4
0e53da  mov r12,#0xf9e0
0e53de  calls 0x0e463a
0e53e2  LAB_0e53e2: extr #0x1
0e53e4  bclr 0xff86.0x6
0e53e6  mov r4,[r0+#0xc]
0e53ea  mov r5,[r4+#0x4]
0e53ee  cmp r5,#0x0
0e53f0  jmpr cc_NE,0x0e53fc
0e53f2  add r4,#0x2
0e53f4  movb RL5,[r4]
0e53f6  andb RL5,#0xfe
0e53fa  movb [r4],RL5
0e53fc  LAB_0e53fc: extr #0x1
0e53fe  bset 0xff86.0x6
0e5400  jmpa cc_UC,0x0e5590
0e5404  LAB_0e5404: movb RL4,0xf578
0e5408  cmpb RL4,#0x3
0e540a  jmpr cc_NE,0x0e5426
0e540c  movb 0xf578,0xff1c
0e5410  movb RL4,#0x22
0e5414  movb 0xf9ee,RL4
0e5418  movb 0xf9f0,0xff1c
0e541c  mov r12,#0xf9ee
0e5420  calls 0x0e5ac2
0e5424  movb RL7,RL4
0e5426  LAB_0e5426: movb RL4,#0x21
0e542a  movb 0xf9e0,RL4
0e542e  mov r12,[r0+#0xc]
0e5432  add r12,#0x6
0e5434  calls 0x0e576c
0e5438  movb RL6,RL4
0e543a  movbz r4,RL6
0e543c  shl r4,#0x1
0e543e  mov r9,[r4+#0x469a]
0e5442  mov 0xf9e2,r9
0e5446  movb RL4,#0x0
0e5448  movb [r0+#0x1],RL4
0e544c  cmpb RL6,#0xe
0e5450  jmpr cc_EQ,0x0e549c
0e5452  mov r8,[r9+#0x2]
0e5456  movb RL5,[r8+#0x6]
0e545a  movbz r4,RL5
0e545c  and r4,#0xf0
0e5460  ashr r4,#0x4
0e5462  movb 0xf9e4,RL4
0e5466  jmpr cc_UC,0x0e548e
0e5468  LAB_0e5468: movb RL4,0xf9e4
0e546c  cmpb RL4,#0x8
0e5470  jmpr cc_UGT,0x0e548e
0e5472  movb RL5,#0x1
0e5474  movb [r0+#0x1],RL5
0e5478  mov r4,#0xfdff
0e547c  mov [r8],r4
0e547e  mov r12,#0xf9e5
0e5482  mov r13,r8
0e5484  add r13,#0x7
0e5486  movbz r14,0xf9e4
0e548a  calls 0x0e5a40
0e548e  LAB_0e548e: mov r4,[r8]
0e5490  or r4,#0xfcff
0e5494  cmp r4,#0xfeff
0e5498  jmpr cc_EQ,0x0e5468
0e549a  jmpr cc_UC,0x0e54be
0e549c  LAB_0e549c: movb RL4,0xf9f4
0e54a0  movb 0xf9e4,RL4
0e54a4  cmpb RL4,#0x8
0e54a8  jmpr cc_UGT,0x0e54be
0e54aa  movb RL5,#0x1
0e54ac  movb [r0+#0x1],RL5
0e54b0  mov r12,#0xf9e5
0e54b4  mov r13,#0xf579
0e54b8  movbz r14,RL4
0e54ba  calls 0x0e5a40
0e54be  LAB_0e54be: movb RL4,[r0+#0x1]
0e54c2  cmpb RL4,#0x0
0e54c4  jmpr cc_EQ,0x0e54d0
0e54c6  mov r12,#0xf9e0
0e54ca  calls 0x0e463a
0e54ce  orb RL7,RL4
0e54d0  LAB_0e54d0: extr #0x1
0e54d2  bclr 0xff86.0x6
0e54d4  mov r4,[r0+#0xc]
0e54d8  mov r5,[r4+#0x6]
0e54dc  cmp r5,#0x0
0e54de  jmpr cc_NE,0x0e54ea
0e54e0  add r4,#0x2
0e54e2  movb RL5,[r4]
0e54e4  andb RL5,#0xfd
0e54e8  movb [r4],RL5
0e54ea  LAB_0e54ea: extr #0x1
0e54ec  bset 0xff86.0x6
0e54ee  jmpr cc_UC,0x0e5590
0e54f0  LAB_0e54f0: extr #0x1
0e54f2  bclr 0xff86.0x6
0e54f4  mov r4,[r0+#0xc]
0e54f8  add r4,#0x2
0e54fa  movb RL5,[r4]
0e54fc  andb RL5,#0xfb
0e5500  movb [r4],RL5
0e5502  extr #0x1
0e5504  bset 0xff86.0x6
0e5506  movb RL4,#0x3
0e5508  movb 0xf578,RL4
0e550c  movb RL5,#0x22
0e5510  movb 0xf9ee,RL5
0e5514  movb RL3,#0x3
0e5516  movb 0xf9f0,RL3
0e551a  mov r12,#0xf9ee
0e551e  calls 0x0e5ac2
0e5522  movb RL7,RL4
0e5524  jmpr cc_UC,0x0e5590
0e5526  LAB_0e5526: extr #0x1
0e5528  bclr 0xff86.0x6
0e552a  mov r4,[r0+#0xc]
0e552e  add r4,#0x2
0e5530  movb RL5,[r4]
0e5532  andb RL5,#0xef
0e5536  movb [r4],RL5
0e5538  extr #0x1
0e553a  bset 0xff86.0x6
0e553c  movb RL4,#0x22
0e5540  movb 0xf9ee,RL4
0e5544  movb RL5,#0x2
0e5546  movb 0xf9f0,RL5
0e554a  mov r12,#0xf9ee
0e554e  calls 0x0e5ac2
0e5552  movb RL7,RL4
0e5554  jmpr cc_UC,0x0e5590
0e5556  LAB_0e5556: extr #0x1
0e5558  bclr 0xff86.0x6
0e555a  mov r4,[r0+#0xc]
0e555e  add r4,#0x2
0e5560  movb RL5,[r4]
0e5562  andb RL5,#0xf7
0e5566  movb [r4],RL5
0e5568  extr #0x1
0e556a  bset 0xff86.0x6
0e556c  movb RL4,#0x22
0e5570  movb 0xf9ee,RL4
0e5574  movb RL5,#0x1
0e5576  movb 0xf9f0,RL5
0e557a  mov r12,#0xf9ee
0e557e  calls 0x0e5ac2
0e5582  movb RL7,RL4
0e5584  jmpr cc_UC,0x0e5590
0e5586  LAB_0e5586: subb 0xf577,0xff1e
0e558a  jmpr cc_UC,0x0e5590
0e558c  LAB_0e558c: subb 0xf577,0xff1e
0e5590  LAB_0e5590: movb RL4,[r0+#0x2]
0e5594  cmpb RL4,#0x0
0e5596  jmpr cc_NE,0x0e55ac
0e5598  mov r4,[r0+#0xc]
0e559c  movb RL5,[r4+#0x2]
0e55a0  cmpb RL5,#0x0
0e55a2  jmpr cc_EQ,0x0e55ac
0e55a4  bor 0xfd04.0x2,0xfd00.0x2
0e55a8  bmov 0xfd00.0x2,0xfd02.0x2
0e55ac  LAB_0e55ac: movb RL4,RL7
0e55ae  add r0,#0x4
0e55b0  mov r6,[r0+]
0e55b2  mov r7,[r0+]
0e55b4  mov r8,[r0+]
0e55b6  mov r9,[r0+]
0e55b8  add r0,#0x2
0e55ba  rets
*/
