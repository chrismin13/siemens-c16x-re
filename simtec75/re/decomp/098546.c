// can_isotp @ 098546  (2016 bytes)

/* WARNING: Removing unreachable block (ram,0x098d14) */
/* ISO 15765-2 (long diagnostic messages over CAN), state 0xF3FA: 0 idle, 1 receiving, 2 waiting for
   flow control, 3 message complete and in the hands of the diagnosis, 4 single frame sent, 5 first
   frame sent, 6 sending consecutive frames. Codes: 0x2B open, 0x2C close, 0x2E plain frame, 0x2D
   send a message (up to 0xFFF bytes), 0x20 frame sent, 0x21 frame received. Buffer starts at
   0xC200, room 0xF40E; pause between frames from the tester (0xF404 ms, 0xF405 in 5 ms steps),
   block size 0xF406; gives up after about 1 s without an answer (0xF606 = 0x65 x 10 ms, 0xF414 >
   1000 ms); filler byte 0x55 (098546) */

undefined1 can_isotp(ushort param_1)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  undefined4 uVar4;
  char in_RL1;
  short sVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  ushort uVar9;
  ushort uVar10;
  undefined4 uVar11;
  undefined1 local_a;
  
  uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
  local_a = 0;
  if (v_isotp_open == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == '+') {
      can_isotp_reset();
      DAT_00f8ee = 0x28;
      local_a = can_drv_process(0xf8ee);
      uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
      v_isotp_open = 0x20;
      goto LAB_098d1c;
    }
  }
  else if (v_isotp_open == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
    if (cVar1 == ',') {
      DAT_00f8ee = 0x29;
      local_a = can_drv_process(0xf8ee);
      uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
      v_isotp_open = 0;
      goto LAB_098d1c;
    }
    if (cVar1 != '.') {
      if (cVar1 != '-') {
        if (cVar1 == ' ') {
          if ((*(byte *)((uint3)(*(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) +
                                                              0x70000) + 4U & 0x3fff) + 0x70000) +
                                 1U & 0x3fff) + 0x70000) & 4) != 0) {
            if (v_isotp_txstate == 1) {
              if (DAT_00f414 < 0x3e9) {
LAB_098c24:
                DAT_00f414 = 0;
                v_isotp_timer = 0x65;
                goto LAB_098d1c;
              }
            }
            else if (v_isotp_txstate == 6) {
              if (DAT_00f414 < 0x3e9) {
                v_isotp_timer = 0;
                if (v_isotp_remain != 0) {
                  if ((DAT_00f406 <= DAT_00f408) && (DAT_00f406 != 0)) {
                    DAT_00f414 = 0;
                    v_isotp_timer = 0x65;
                    v_isotp_txstate = 2;
                    goto LAB_098d1c;
                  }
                  if (DAT_00f405 != 0) {
                    DAT_00f414 = 0;
                    v_swtmr_5ms = (ushort)DAT_00f405;
                    goto LAB_098d1c;
                  }
LAB_098bfc:
                  DAT_00f400 = (short)((uint)uVar4 >> 0x10);
                  DAT_00f3fe = (ushort)uVar4;
                  v_isotp_timer = 0;
                  DAT_00f414 = (ushort)DAT_00f404;
                  can_isotp_send_cf();
                  uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
                  goto LAB_098d1c;
                }
LAB_0987b2:
                v_isotp_timer = 0;
                v_isotp_txstate = 0;
                DAT_00f7f4 = 0x23;
                goto LAB_098d04;
              }
            }
            else if (v_isotp_txstate == 4) {
              if (DAT_00f414 < 0x3e9) goto LAB_0987b2;
            }
            else {
              if (v_isotp_txstate != 5) goto LAB_098d1c;
              if (DAT_00f414 < 0x3e9) {
                v_isotp_txstate = 2;
                DAT_00f414 = 0;
                v_isotp_timer = 0x65;
                DAT_00fd00 = DAT_00fd00 | 0xc;
                DAT_00f3fd = 0;
                goto LAB_098d1c;
              }
            }
LAB_098c34:
            can_isotp_reset();
            uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
            goto LAB_098d1c;
          }
          DAT_00f7f4 = 0x26;
        }
        else {
          if (cVar1 != '!') goto LAB_098d18;
          param_1 = param_1 + 2;
          if ((*(byte *)((uint3)(*(short *)((uint3)(*(short *)((uint3)(param_1 & 0x3fff) + 0x70000)
                                                    + 4U & 0x3fff) + 0x70000) + 1U & 0x3fff) +
                        0x70000) & 4) == 0) {
            DAT_00f7f4 = 0x27;
          }
          else {
            if ((DAT_00fd00 & 1) != 0) goto LAB_098d1c;
            uVar11 = can_arb_to_id(*(undefined2 *)
                                    ((uint3)(*(short *)((uint3)(*(short *)((uint3)(param_1 & 0x3fff)
                                                                          + 0x70000) + 2U & 0x3fff)
                                                       + 0x70000) + 2U & 0x3fff) + 0x70000),
                                   *(undefined2 *)
                                    ((uint3)(*(short *)((uint3)(*(short *)((uint3)(param_1 & 0x3fff)
                                                                          + 0x70000) + 2U & 0x3fff)
                                                       + 0x70000) + 4U & 0x3fff) + 0x70000),
                                   *(undefined2 *)
                                    ((uint3)(*(ushort *)
                                              ((uint3)(*(short *)((uint3)(param_1 & 0x3fff) +
                                                                 0x70000) + 2U & 0x3fff) + 0x70000)
                                            & 0x3fff) + 0x70000));
            uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
            sVar5 = (short)((uint)uVar11 >> 0x10);
            uVar9 = (ushort)uVar11;
            bVar7 = *(byte *)((uint3)(*(short *)((uint3)(*(short *)((uint3)(param_1 & 0x3fff) +
                                                                   0x70000) + 4U & 0x3fff) + 0x70000
                                                ) + 1U & 0x3fff) + 0x70000);
            bVar2 = false;
            bVar3 = true;
            if ((bVar7 & 0x10) != 0) {
              bVar2 = DAT_00f416 < 1;
              bVar3 = false;
              if ((v_isotp_txstate == 0) ||
                 ((sVar5 - DAT_00f400 == (ushort)(uVar9 < DAT_00f3fe) && uVar9 == DAT_00f3fe &&
                  (((bVar7 & 8) == 0 || (DAT_00f3fd == 0)))))) {
                bVar3 = true;
              }
            }
            if ((((v_isotp_txstate == 0) || (v_isotp_txstate == 1)) || (v_isotp_txstate == 2)) &&
               (bVar3)) {
              bVar2 = true;
              if ((bVar7 & 8) == 0) {
                bVar6 = 0;
                bVar8 = 0;
                in_RL1 = (char)((short)(DAT_00f7f9 & 0xf0) >> 4);
                bVar7 = bVar6;
                if (((sVar5 - DAT_00f400 == (ushort)(uVar9 < DAT_00f3fe) && uVar9 == DAT_00f3fe) ||
                    (bVar7 = bVar8, in_RL1 == '\0')) ||
                   ((in_RL1 == '\x01' ||
                    ((in_RL1 == '\x03' && (bVar6 = bVar8, (DAT_00fd00 & 8) != 0)))))) {
LAB_09891a:
                  bVar2 = false;
                  bVar6 = bVar7;
                }
              }
              else {
                bVar6 = 1;
                bVar7 = 0;
                do {
                  if (*(byte *)((uint3)bVar7 + 0x93430) == DAT_00f7f9) {
                    in_RL1 = (char)((short)(DAT_00f7fa & 0xf0) >> 4);
                    if ((((DAT_00f7f9 == DAT_00f3fd) || (in_RL1 == '\0')) || (in_RL1 == '\x01')) ||
                       ((in_RL1 == '\x03' && ((DAT_00fd00 & 8) != 0)))) {
                      DAT_00f3fd = DAT_00f7f9;
                      bVar7 = bVar6;
                      goto LAB_09891a;
                    }
                    break;
                  }
                  bVar7 = bVar7 + 1;
                } while (bVar7 < 2);
              }
              if (bVar2) goto LAB_098d1c;
              if (in_RL1 != '\0') {
                if (in_RL1 == '\x01') {
                  if ((v_isotp_txstate != 2) &&
                     (uVar10 = ((&DAT_00f7f9)[(ushort)bVar6] & 0xf) << 8 |
                               (ushort)(&DAT_00f7fa)[(ushort)bVar6], 7 - bVar6 < uVar10)) {
                    DAT_00f40a = v_isotp_buf_ptr;
                    bVar7 = bVar6 + 2;
                    v_isotp_remain = uVar10;
                    DAT_00f410 = uVar10;
                    if ((bVar7 < 8) && ((ushort)bVar7 - (bVar6 + 2) < DAT_00f40e)) {
                      do {
                        uVar10 = DAT_00f40a & 0x3fff;
                        DAT_00f40a = DAT_00f40a + 1;
                        *(byte *)((uint3)uVar10 + 0x70000) = (&DAT_00f7f9)[bVar7];
                        bVar7 = bVar7 + 1;
                        if (7 < bVar7) break;
                      } while ((ushort)bVar7 - (bVar6 + 2) < DAT_00f40e);
                    }
                    if (DAT_00f40e < DAT_00f410) {
                      DAT_00fd00 = DAT_00fd00 | 2;
                    }
                    else {
                      DAT_00fd00 = DAT_00fd00 & 0xfffd;
                    }
                    v_isotp_remain = v_isotp_remain - (6 - (ushort)bVar6);
                    v_isotp_txstate = 1;
                    DAT_00f402 = 1;
                    DAT_00f403 = '\0';
                    DAT_00f7f4 = 0x24;
                    DAT_00f3fe = uVar9;
                    DAT_00f400 = sVar5;
                    local_a = can_api_request(0xf7f4);
                    can_isotp_send_fc();
                    uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
                  }
                  goto LAB_098d1c;
                }
                if (in_RL1 == '\x02') {
                  if (v_isotp_txstate != 1) goto LAB_098d1c;
                  if (DAT_00f414 < 0x3e9) {
                    DAT_00f414 = 0;
                    v_isotp_timer = 0x65;
                    if (((&DAT_00f7f9)[bVar6] & 0xf) == DAT_00f402) {
                      bVar7 = 1;
                      uVar9 = v_isotp_remain;
                      if (7 - bVar6 < v_isotp_remain) {
                        uVar9 = 7 - bVar6;
                      }
                      if (uVar9 != 0) {
                        do {
                          if (((DAT_00fd00 & 2) == 0) ||
                             (bVar7 + DAT_00f410 <= DAT_00f40e + v_isotp_remain)) {
                            uVar9 = DAT_00f40a & 0x3fff;
                            DAT_00f40a = DAT_00f40a + 1;
                            *(byte *)((uint3)uVar9 + 0x70000) =
                                 (&DAT_00f7f9)[(ushort)bVar7 + (ushort)bVar6];
                          }
                          bVar7 = bVar7 + 1;
                          uVar9 = 7 - bVar6;
                          if (v_isotp_remain <= uVar9) {
                            uVar9 = v_isotp_remain;
                          }
                        } while (bVar7 <= uVar9);
                      }
                      uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
                      uVar9 = 7 - bVar6;
                      if (v_isotp_remain <= uVar9) {
                        uVar9 = v_isotp_remain;
                      }
                      v_isotp_remain = v_isotp_remain - uVar9;
                      if (v_isotp_remain != 0) {
                        DAT_00f402 = DAT_00f402 + 1 & 0xf;
                        DAT_00f403 = DAT_00f403 + '\x01';
                        if (DAT_00f403 == '\0') {
                          can_isotp_send_fc();
                          uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
                          DAT_00f403 = '\0';
                        }
                        goto LAB_098d1c;
                      }
                      v_isotp_timer = 0;
                      uVar11 = uVar4;
                      goto LAB_098c4a;
                    }
                  }
                }
                else {
                  if ((in_RL1 != '\x03') || (v_isotp_txstate != 2)) goto LAB_098d1c;
                  if ((&DAT_00f7f9)[bVar6] == '0') {
                    if (DAT_00f414 < 0x3e9) {
                      if ((DAT_00fd00 & 8) != 0) {
                        DAT_00fd00 = DAT_00fd00 & 0xfff7;
                        uVar4 = uVar11;
                      }
                      if ((DAT_00fd00 & 4) != 0) {
                        DAT_00f406 = (&DAT_00f7f4)[bVar6 + 6];
                        DAT_00f404 = (&DAT_00f7f4)[bVar6 + 7];
                        DAT_00f405 = (byte)((DAT_00f404 + 4) / 5);
                        DAT_00fd00 = DAT_00fd00 & 0xfffb;
                      }
                      DAT_00f408 = 0;
                      v_isotp_txstate = 6;
                      goto LAB_098bfc;
                    }
                  }
                  else {
                    if ((&DAT_00f7f9)[bVar6] != '1') goto LAB_098d1c;
                    if (DAT_00f414 < 0x3e9) {
                      if ((DAT_00fd00 & 8) != 0) {
                        DAT_00fd00 = DAT_00fd00 & 0xfff7;
                        uVar4 = uVar11;
                      }
                      goto LAB_098c24;
                    }
                  }
                }
                goto LAB_098c34;
              }
              if (v_isotp_txstate == 2) goto LAB_098d1c;
              bVar7 = (&DAT_00f7f9)[bVar6];
              uVar9 = bVar7 & 0xf;
              if (((bVar7 & 0xf) == 0) || (7 - bVar6 < uVar9)) goto LAB_098d1c;
              DAT_00f40a = v_isotp_buf_ptr;
              bVar8 = 1;
              DAT_00f410 = uVar9;
              if (((bVar7 & 0xf) != 0) && (DAT_00f40e != 0)) {
                do {
                  uVar9 = DAT_00f40a & 0x3fff;
                  DAT_00f40a = DAT_00f40a + 1;
                  *(byte *)((uint3)uVar9 + 0x70000) = (&DAT_00f7f9)[(ushort)bVar8 + (ushort)bVar6];
                  bVar8 = bVar8 + 1;
                  if (DAT_00f410 < bVar8) break;
                } while (bVar8 <= DAT_00f40e);
              }
              if (DAT_00f40e < DAT_00f410) {
                DAT_00fd00 = DAT_00fd00 | 2;
              }
              else {
                DAT_00fd00 = DAT_00fd00 & 0xfffd;
              }
LAB_098c4a:
              DAT_00f3fd = 0;
              v_isotp_txstate = 3;
              uVar4 = uVar11;
            }
            else {
              if (!bVar2) goto LAB_098d1c;
              bVar6 = 0;
              bVar2 = false;
              if ((bVar7 & 8) != 0) {
                bVar2 = true;
                bVar7 = 0;
                do {
                  if (*(byte *)((uint3)bVar7 + 0x93430) == DAT_00f7f9) {
                    bVar2 = false;
                    bVar6 = 1;
                    break;
                  }
                  bVar7 = bVar7 + 1;
                  bVar6 = 1;
                } while (bVar7 < 2);
              }
              if (((bVar2) ||
                  ((char)((short)(*(byte *)((uint3)(bVar6 - 0x807 & 0x3fff) + 0x70000) & 0xf0) >> 4)
                   != '\0')) ||
                 ((bVar7 = *(byte *)((uint3)(bVar6 - 0x807 & 0x3fff) + 0x70000), uVar9 = bVar7 & 0xf
                  , (bVar7 & 0xf) == 0 || ((7 - bVar6 < uVar9 || (DAT_073420 != '\0'))))))
              goto LAB_098d1c;
              DAT_073420 = '\x01';
              DAT_00f416 = DAT_00f416 + 1;
              DAT_00f418 = (undefined1)uVar9;
              if (7 < uVar9) {
                uVar9 = 7;
              }
              uVar10 = 0;
              if (uVar9 != 0) {
                do {
                  *(undefined1 *)((uint3)uVar10 + 0xf419) = (&DAT_00f7f4)[uVar10 + bVar6 + 6];
                  uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
                  uVar10 = uVar10 + 1;
                } while (uVar10 < uVar9);
              }
            }
            DAT_00f7f4 = 0x25;
          }
        }
LAB_098d04:
        DAT_00f400 = (short)((uint)uVar4 >> 0x10);
        DAT_00f3fe = (ushort)uVar4;
        local_a = can_api_request(0xf7f4);
        uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
        goto LAB_098d1c;
      }
      if (((DAT_00fd00 & 1) != 0) ||
         (((v_isotp_txstate != 3 && (v_isotp_txstate != 6)) || (v_isotp_txstate != 3))))
      goto LAB_098d1c;
      DAT_00f44a = *(byte *)((uint3)(*(ushort *)
                                      ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) +
                                               4U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
      bVar7 = (byte)DAT_00f410;
      if (DAT_00f410 < 8) {
        bVar6 = 0;
        DAT_00f8f3 = bVar7;
        if (DAT_00f410 != 0) {
          do {
            uVar9 = v_isotp_buf_ptr & 0x3fff;
            v_isotp_buf_ptr = v_isotp_buf_ptr + 1;
            (&DAT_00f8ee)[bVar6 + 6] = *(undefined1 *)((uint3)uVar9 + 0x70000);
            bVar6 = bVar6 + 1;
          } while (bVar6 < DAT_00f410);
        }
        bVar7 = (byte)DAT_00f410;
        if ((DAT_00f410 & 0xff) < 7) {
          do {
            (&DAT_00f8ee)[bVar7 + 6] = 0x55;
            bVar7 = bVar7 + 1;
          } while (bVar7 < 7);
        }
        DAT_00f8f0 = *(undefined2 *)((uint3)DAT_00f44a * 0x10 + 0x93282);
        v_isotp_txstate = 4;
      }
      else {
        v_isotp_remain = DAT_00f410;
        if (0xfff < DAT_00f410) goto LAB_098d1c;
        DAT_00f8f3 = (byte)(DAT_00f410 >> 8) & 0xf | 0x10;
        bVar6 = 0;
        DAT_00f8f4 = bVar7;
        do {
          uVar9 = v_isotp_buf_ptr & 0x3fff;
          v_isotp_buf_ptr = v_isotp_buf_ptr + 1;
          (&DAT_00f8ee)[bVar6 + 7] = *(undefined1 *)((uint3)uVar9 + 0x70000);
          v_isotp_remain = v_isotp_remain - 1;
          bVar6 = bVar6 + 1;
        } while (bVar6 < 6);
        DAT_00f8f0 = *(undefined2 *)((uint3)DAT_00f44a * 0x10 + 0x93282);
        v_isotp_sn = 1;
        DAT_00f408 = 0;
        v_isotp_txstate = 5;
      }
      DAT_00f8f2 = 8;
      DAT_00f414 = 0;
      v_isotp_timer = 0x65;
    }
    DAT_00f8ee = 0x2a;
    local_a = can_drv_process(0xf8ee);
    uVar4 = CONCAT22(DAT_00f400,DAT_00f3fe);
    goto LAB_098d1c;
  }
LAB_098d18:
  DAT_00cd5e = DAT_00cd5e + '\x01';
LAB_098d1c:
  DAT_00f400 = (short)((uint)uVar4 >> 0x10);
  DAT_00f3fe = (ushort)uVar4;
  return local_a;
}


/* ---- disassembly ----
098546  mov [-r0],r7
098548  mov [-r0],r6
09854a  sub r0,#0x6
09854c  movb RL2,#0x0
09854e  movb [r0],RL2
098550  mov r13,0xf888
098554  jmpr cc_EQ,0x098560
098556  cmp r13,#0x20
09855a  jmpr cc_EQ,0x09858c
09855c  jmpa cc_UC,0x098d18
098560  LAB_098560: movb RL6,[r12]
098562  cmpb RL6,#0x2b
098566  jmpa cc_NE,0x098d18
09856a  calls 0x0994da
09856e  movb RL6,#0x28
098572  movb 0xf8ee,RL6
098576  mov r12,#0xf8ee
09857a  calls 0x098d26
09857e  movb [r0],RL4
098580  mov r6,#0x20
098584  mov 0xf888,r6
098588  jmpa cc_UC,0x098d1c
09858c  LAB_09858c: movb RL6,[r12]
09858e  cmpb RL6,#0x2c
098592  jmpr cc_EQ,0x0985b4
098594  cmpb RL6,#0x2e
098598  jmpr cc_EQ,0x0985ce
09859a  cmpb RL6,#0x2d
09859e  jmpr cc_EQ,0x0985da
0985a0  cmpb RL6,#0x20
0985a4  jmpa cc_EQ,0x098700
0985a8  cmpb RL6,#0x21
0985ac  jmpa cc_EQ,0x0987e8
0985b0  jmpa cc_UC,0x098d18
0985b4  LAB_0985b4: movb RL6,#0x29
0985b8  movb 0xf8ee,RL6
0985bc  mov r12,#0xf8ee
0985c0  calls 0x098d26
0985c4  movb [r0],RL4
0985c6  mov 0xf888,0xff1c
0985ca  jmpa cc_UC,0x098d1c
0985ce  LAB_0985ce: movb RL6,#0x2a
0985d2  movb 0xf8ee,RL6
0985d6  jmpa cc_UC,0x0986f2
0985da  LAB_0985da: jnb 0xfd00.0x0,0x0985e2
0985de  jmpa cc_UC,0x098d1c
0985e2  LAB_0985e2: mov r6,0xf3fa
0985e6  cmp r6,#0x3
0985e8  jmpr cc_EQ,0x0985f0
0985ea  cmp r6,#0x6
0985ec  jmpa cc_NE,0x098d1c
0985f0  LAB_0985f0: mov r6,0xf3fa
0985f4  cmp r6,#0x3
0985f6  jmpa cc_NE,0x098d1c
0985fa  mov r6,[r12+#0x2]
0985fe  mov r7,[r6+#0x4]
098602  movb 0xf44a,[r7]
098606  mov r6,0xf410
09860a  cmp r6,#0x7
09860c  jmpr cc_UGT,0x098672
09860e  movb 0xf8f3,RL6
098612  movb RL6,#0x0
098614  mov r7,#0x0
098616  cmp r7,0xf410
09861a  caseD_87: jmpr cc_NC,0x098638
09861c  LAB_09861c: mov r12,0xf40c
098620  movb RL7,[r12+]
098622  mov 0xf40c,r12
098626  movbz r13,RL6
098628  add r13,#0x6
09862a  movb [r13+#0xf8ee],RL7
09862e  addb RL6,#0x1
098630  movbz r7,RL6
098632  cmp r7,0xf410
098636  jmpr cc_C,0x09861c
098638  LAB_098638: movb RL6,0xf410
09863c  movbz r7,RL6
09863e  cmp r7,#0x7
098640  jmpr cc_SGE,0x098656
098642  LAB_098642: movb RL7,#0x55
098646  movbz r12,RL6
098648  add r12,#0x6
09864a  movb [r12+#0xf8ee],RL7
09864e  addb RL6,#0x1
098650  movbz r12,RL6
098652  cmp r12,#0x7
098654  jmpr cc_SLT,0x098642
098656  LAB_098656: movb RL6,#0x8
098658  movb 0xf8f2,RL6
09865c  movbz r7,0xf44a
098660  shl r7,#0x4
098662  mov r12,[r7+#0xb282]
098666  mov 0xf8f0,r12
09866a  mov r7,#0x4
09866c  mov 0xf3fa,r7
098670  jmpr cc_UC,0x0986de
098672  LAB_098672: mov r6,0xf410
098676  mov 0xf3f8,r6
09867a  cmp r6,#0xfff
09867e  jmpa cc_UGT,0x098d1c
098682  shr r6,#0x8
098684  and r6,#0xf
098688  bset r6.0x4
09868a  movb 0xf8f3,RL6
09868e  mov r7,0xf410
098692  and r7,#0xff
098696  movb 0xf8f4,RL7
09869a  movb RL6,#0x0
09869c  LAB_09869c: mov r12,0xf40c
0986a0  movb RL7,[r12+]
0986a2  mov 0xf40c,r12
0986a6  movbz r13,RL6
0986a8  add r13,#0x7
0986aa  movb [r13+#0xf8ee],RL7
0986ae  add 0xf3f8,0xff1e
0986b2  addb RL6,#0x1
0986b4  movbz r7,RL6
0986b6  cmp r7,#0x6
0986b8  jmpr cc_SLT,0x09869c
0986ba  movb RL6,#0x8
0986bc  movb 0xf8f2,RL6
0986c0  movbz r7,0xf44a
0986c4  shl r7,#0x4
0986c6  mov r12,[r7+#0xb282]
0986ca  mov 0xf8f0,r12
0986ce  movb RL7,#0x1
0986d0  movb 0xf407,RL7
0986d4  movb 0xf408,0xff1c
0986d8  mov r13,#0x5
0986da  mov 0xf3fa,r13
0986de  LAB_0986de: movb RL6,#0x2a
0986e2  movb 0xf8ee,RL6
0986e6  mov 0xf414,0xff1c
0986ea  mov r7,#0x65
0986ee  mov 0xf606,r7
0986f2  LAB_0986f2: mov r12,#0xf8ee
0986f6  calls 0x098d26
0986fa  movb [r0],RL4
0986fc  jmpa cc_UC,0x098d1c
098700  LAB_098700: mov r6,[r12+#0x2]
098704  mov r7,[r6+#0x4]
098708  movb RL6,[r7+#0x1]
09870c  jb r6.0x2,0x09871c
098710  movb RL6,#0x26
098714  movb 0xf7f4,RL6
098718  jmpa cc_UC,0x098d04
09871c  LAB_09871c: mov r6,0xf3fa
098720  cmp r6,#0x1
098722  jmpr cc_EQ,0x098736
098724  cmp r6,#0x6
098726  jmpr cc_EQ,0x098746
098728  cmp r6,#0x4
09872a  jmpr cc_EQ,0x09879e
09872c  cmp r6,#0x5
09872e  jmpa cc_EQ,0x0987be
098732  jmpa cc_UC,0x098d1c
098736  LAB_098736: mov r6,0xf414
09873a  cmp r6,#0x3e8
09873e  jmpa cc_UGT,0x098c34
098742  jmpa cc_UC,0x098c24
098746  LAB_098746: mov r6,0xf414
09874a  cmp r6,#0x3e8
09874e  jmpa cc_UGT,0x098c34
098752  mov 0xf606,0xff1c
098756  mov r7,0xf3f8
09875a  jmpr cc_EQ,0x098798
09875c  movb RL1,0xf408
098760  cmpb RL1,0xf406
098764  jmpr cc_C,0x09876c
098766  movb RL2,0xf406
09876a  jmpr cc_NE,0x098782
09876c  LAB_09876c: movb RL6,0xf405
098770  jmpa cc_EQ,0x098bfc
098774  mov 0xf414,0xff1c
098778  movbz r7,RL6
09877a  mov 0xf5ee,r7
09877e  jmpa cc_UC,0x098d1c
098782  LAB_098782: mov 0xf414,0xff1c
098786  mov r6,#0x65
09878a  mov 0xf606,r6
09878e  mov r7,#0x2
098790  mov 0xf3fa,r7
098794  jmpa cc_UC,0x098d1c
098798  LAB_098798: mov 0xf3fa,0xff1c
09879c  jmpr cc_UC,0x0987b2
09879e  LAB_09879e: mov r6,0xf414
0987a2  cmp r6,#0x3e8
0987a6  jmpa cc_UGT,0x098c34
0987aa  mov 0xf3fa,0xff1c
0987ae  mov 0xf606,0xff1c
0987b2  LAB_0987b2: movb RL6,#0x23
0987b6  movb 0xf7f4,RL6
0987ba  jmpa cc_UC,0x098d04
0987be  LAB_0987be: mov r6,0xf414
0987c2  cmp r6,#0x3e8
0987c6  jmpa cc_UGT,0x098c34
0987ca  mov r7,#0x2
0987cc  mov 0xf3fa,r7
0987d0  mov 0xf414,0xff1c
0987d4  mov r6,#0x65
0987d8  mov 0xf606,r6
0987dc  bset 0xfd00.0x2
0987de  bset 0xfd00.0x3
0987e0  movb 0xf3fd,0xff1c
0987e4  jmpa cc_UC,0x098d1c
0987e8  LAB_0987e8: mov r15,r12
0987ea  add r15,#0x2
0987ec  mov r6,[r15]
0987ee  mov r7,[r6+#0x4]
0987f2  movb RL6,[r7+#0x1]
0987f6  jb r6.0x2,0x098806
0987fa  movb RL6,#0x27
0987fe  movb 0xf7f4,RL6
098802  jmpa cc_UC,0x098d04
098806  LAB_098806: jnb 0xfd00.0x0,0x09880e
09880a  jmpa cc_UC,0x098d1c
09880e  LAB_09880e: mov r6,r1
098810  mov r7,r15
098812  mov r12,[r7]
098814  mov r15,[r12+#0x2]
098818  caseD_75: mov r12,[r15+#0x2]
09881c  mov r15,[r7]
09881e  mov r1,[r15+#0x2]
098822  mov r13,[r1+#0x4]
098826  mov r15,[r7]
098828  mov r1,[r15+#0x2]
09882c  mov r14,[r1]
09882e  calls 0x0997d6
098832  mov r13,r4
098834  mov r14,r5
098836  mov r15,r7
098838  mov r1,r6
09883a  mov r6,[r15]
09883c  mov r7,[r6+#0x4]
098840  movb RL3,[r7+#0x1]
098844  movb RL2,#0x4
098846  jnb r3.0x4,0x09888c
09884a  movb RL2,#0x1
09884c  mov r6,0xf416
098850  cmp r6,#0x1
098852  jmpr cc_SGE,0x098856
098854  movb RL2,#0x3
098856  LAB_098856: mov r6,0xf3fa
09885a  jmpr cc_EQ,0x09888a
09885c  mov r7,r13
09885e  mov r12,r14
098860  sub r7,0xf3fe
098864  subc r12,0xf400
098868  jmpr cc_NE,0x09888c
09886a  jnb r3.0x3,0x09888a
09886e  mov r7,r3
098870  mov r12,r2
098872  mov r15,r1
098874  movb RL1,0xf3fd
098878  jmpr cc_NE,0x09887e
09887a  mov r6,#0x1
09887c  jmpr cc_UC,0x098880
09887e  LAB_09887e: mov r6,#0x0
098880  LAB_098880: mov r1,r15
098882  mov r2,r12
098884  mov r3,r7
098886  cmp r6,#0x0
098888  jmpr cc_EQ,0x09888c
09888a  LAB_09888a: bset r2.0x2
09888c  LAB_09888c: mov r6,0xf3fa
098890  jmpr cc_EQ,0x09889c
098892  cmp r6,#0x1
098894  jmpr cc_EQ,0x09889c
098896  cmp r6,#0x2
098898  jmpa cc_NE,0x098c54
09889c  LAB_09889c: jb r2.0x2,0x0988a4
0988a0  jmpa cc_UC,0x098c54
0988a4  LAB_0988a4: movb RL2,#0x1
0988a6  jnb r3.0x3,0x0988ee
0988aa  movb RL7,#0x1
0988ac  movb RL3,0xf7f9
0988b0  movb RL6,#0x0
0988b2  LAB_0988b2: movbz r12,RL6
0988b4  movb RL4,[r12+#0xb430]
0988b8  cmpb RL4,RL3
0988ba  jmpr cc_NE,0x0988e6
0988bc  movbz r6,RL7
0988be  movb RL4,[r6+#0xf7f9]
0988c2  and r4,#0xf0
0988c6  ashr r4,#0x4
0988c8  movb RL1,RL4
0988ca  cmpb RL3,0xf3fd
0988ce  jmpr cc_EQ,0x0988e0
0988d0  cmpb RL1,#0x0
0988d2  jmpr cc_EQ,0x0988e0
0988d4  cmpb RL1,#0x1
0988d6  jmpr cc_EQ,0x0988e0
0988d8  cmpb RL1,#0x3
0988da  jmpr cc_NE,0x09891c
0988dc  jnb 0xfd00.0x3,0x09891c
0988e0  LAB_0988e0: movb 0xf3fd,RL3
0988e4  jmpr cc_UC,0x09891a
0988e6  LAB_0988e6: addb RL6,#0x1
0988e8  cmpb RL6,#0x2
0988ea  jmpr cc_C,0x0988b2
0988ec  jmpr cc_UC,0x09891c
0988ee  LAB_0988ee: movb RL7,#0x0
0988f0  movb RL6,0xf7f9
0988f4  and r6,#0xf0
0988f8  ashr r6,#0x4
0988fa  movb RL1,RL6
0988fc  mov r6,r13
0988fe  mov r12,r14
098900  sub r6,0xf3fe
098904  subc r12,0xf400
098908  jmpr cc_EQ,0x09891a
09890a  cmpb RL1,#0x0
09890c  jmpr cc_EQ,0x09891a
09890e  cmpb RL1,#0x1
098910  jmpr cc_EQ,0x09891a
098912  cmpb RL1,#0x3
098914  jmpr cc_NE,0x09891c
098916  jnb 0xfd00.0x3,0x09891c
09891a  LAB_09891a: movb RL2,#0x0
09891c  LAB_09891c: cmpb RL2,#0x0
09891e  jmpa cc_NE,0x098d1c
098922  cmpb RL1,#0x0
098924  jmpr cc_EQ,0x09893c
098926  cmpb RL1,#0x1
098928  jmpa cc_EQ,0x0989c0
09892c  cmpb RL1,#0x2
09892e  jmpa cc_EQ,0x098a88
098932  cmpb RL1,#0x3
098934  jmpa cc_EQ,0x098b82
098938  jmpa cc_UC,0x098d1c
09893c  LAB_09893c: mov r6,0xf3fa
098940  cmp r6,#0x2
098942  jmpa cc_EQ,0x098d1c
098946  movbz r15,RL7
098948  movb RL1,[r15+#0xf7f9]
09894c  movbz r12,RL1
09894e  and r12,#0xf
098952  cmp r12,#0x0
098954  jmpa cc_ULE,0x098d1c
098958  movbz r15,RL7
09895a  mov r1,#0x7
09895c  sub r1,r15
09895e  cmp r1,r12
098960  jmpa cc_C,0x098d1c
098964  mov 0xf410,r12
098968  mov r15,0xf40c
09896c  mov 0xf40a,r15
098970  movb RL6,#0x1
098972  movbz r1,RL6
098974  cmp r1,0xf410
098978  jmpr cc_UGT,0x0989ae
09897a  movbz r1,RL6
09897c  cmp r1,0xf40e
098980  jmpr cc_UGT,0x0989ae
098982  LAB_098982: movbz r12,RL6
098984  movbz r15,RL7
098986  add r12,r15
098988  movb RL1,[r12+#0xf7f9]
09898c  mov r12,0xf40a
098990  mov r15,0xf40a
098994  add r15,#0x1
098996  mov 0xf40a,r15
09899a  movb [r12],RL1
09899c  addb RL6,#0x1
09899e  movbz r12,RL6
0989a0  cmp r12,0xf410
0989a4  jmpr cc_UGT,0x0989ae
0989a6  movbz r12,RL6
0989a8  cmp r12,0xf40e
0989ac  jmpr cc_ULE,0x098982
0989ae  LAB_0989ae: mov r6,0xf40e
0989b2  cmp r6,0xf410
0989b6  jmpa cc_NC,0x098c3c
0989ba  bset 0xfd00.0x1
0989bc  jmpa cc_UC,0x098c3e
0989c0  LAB_0989c0: mov r6,0xf3fa
0989c4  cmp r6,#0x2
0989c6  jmpa cc_EQ,0x098d1c
0989ca  movbz r15,RL7
0989cc  movb RL1,[r15+#0xf7f9]
0989d0  movbz r12,RL1
0989d2  and r12,#0xf
0989d6  shl r12,#0x8
0989d8  movb RL1,[r15+#0xf7fa]
0989dc  movbz r15,RL1
0989de  or r12,r15
0989e0  movbz r15,RL7
0989e2  mov r1,#0x7
0989e4  sub r1,r15
0989e6  cmp r1,r12
0989e8  jmpa cc_NC,0x098d1c
0989ec  mov 0xf410,r12
0989f0  mov 0xf3f8,r12
0989f4  mov r15,0xf40c
0989f8  mov 0xf40a,r15
0989fc  movb RL6,RL7
0989fe  addb RL6,#0x2
098a00  cmpb RL6,#0x8
098a04  jmpr cc_NC,0x098a3c
098a06  movbz r12,RL7
098a08  add r12,#0x2
098a0a  movbz r1,RL6
098a0c  sub r1,r12
098a0e  cmp r1,0xf40e
098a12  jmpr cc_NC,0x098a3c
098a14  LAB_098a14: movbz r15,RL6
098a16  movb RL1,[r15+#0xf7f9]
098a1a  mov r15,0xf40a
098a1e  mov r2,0xf40a
098a22  add r2,#0x1
098a24  mov 0xf40a,r2
098a28  movb [r15],RL1
098a2a  addb RL6,#0x1
098a2c  cmpb RL6,#0x8
098a30  jmpr cc_NC,0x098a3c
098a32  movbz r15,RL6
098a34  sub r15,r12
098a36  cmp r15,0xf40e
098a3a  jmpr cc_C,0x098a14
098a3c  LAB_098a3c: mov r6,0xf40e
098a40  cmp r6,0xf410
098a44  jmpr cc_NC,0x098a4a
098a46  bset 0xfd00.0x1
098a48  jmpr cc_UC,0x098a4c
098a4a  LAB_098a4a: bclr 0xfd00.0x1
098a4c  LAB_098a4c: movbz r6,RL7
098a4e  mov r7,#0x6
098a50  sub r7,r6
098a52  sub 0xf3f8,r7
098a56  mov r6,#0x1
098a58  mov 0xf3fa,r6
098a5c  movb RL7,#0x1
098a5e  movb 0xf402,RL7
098a62  mov 0xf3fe,r13
098a66  mov 0xf400,r14
098a6a  movb 0xf403,0xff1c
098a6e  movb RL1,#0x24
098a72  movb 0xf7f4,RL1
098a76  mov r12,#0xf7f4
098a7a  calls 0x0981f2
098a7e  movb [r0],RL4
098a80  calls 0x099376
098a84  jmpa cc_UC,0x098d1c
098a88  LAB_098a88: mov r6,0xf3fa
098a8c  cmp r6,#0x1
098a8e  jmpa cc_NE,0x098d1c
098a92  mov r12,0xf414
098a96  cmp r12,#0x3e8
098a9a  jmpa cc_UGT,0x098c34
098a9e  mov 0xf414,0xff1c
098aa2  mov r12,#0x65
098aa6  mov 0xf606,r12
098aaa  movbz r13,RL7
098aac  movb RL1,[r13+#0xf7f9]
098ab0  andb RL1,#0xf
098ab4  cmpb RL1,0xf402
098ab8  jmpa cc_NE,0x098c34
098abc  movb RL6,#0x1
098abe  movbz r13,RL7
098ac0  mov r14,#0x7
098ac2  sub r14,r13
098ac4  cmp r14,0xf3f8
098ac8  jmpr cc_NC,0x098ad2
098aca  movbz r12,RL7
098acc  mov r13,#0x7
098ace  sub r13,r12
098ad0  jmpr cc_UC,0x098ad6
098ad2  LAB_098ad2: mov r13,0xf3f8
098ad6  LAB_098ad6: movbz r12,RL6
098ad8  cmp r13,r12
098ada  jmpr cc_C,0x098b2e
098adc  LAB_098adc: jnb 0xfd00.0x1,0x098af2
098ae0  mov r12,0xf40e
098ae4  add r12,0xf3f8
098ae8  movbz r13,RL6
098aea  add r13,0xf410
098aee  cmp r12,r13
098af0  jmpr cc_C,0x098b0c
098af2  LAB_098af2: movbz r12,RL6
098af4  movbz r13,RL7
098af6  add r12,r13
098af8  movb RL1,[r12+#0xf7f9]
098afc  mov r12,0xf40a
098b00  mov r13,0xf40a
098b04  add r13,#0x1
098b06  mov 0xf40a,r13
098b0a  movb [r12],RL1
098b0c  LAB_098b0c: addb RL6,#0x1
098b0e  movbz r12,RL7
098b10  mov r13,#0x7
098b12  sub r13,r12
098b14  mov [r0+#0x4],r13
098b18  cmp r13,0xf3f8
098b1c  jmpr cc_NC,0x098b24
098b1e  mov r12,[r0+#0x4]
098b22  jmpr cc_UC,0x098b28
098b24  LAB_098b24: mov r12,0xf3f8
098b28  LAB_098b28: movbz r13,RL6
098b2a  cmp r12,r13
098b2c  jmpr cc_NC,0x098adc
098b2e  LAB_098b2e: movbz r6,RL7
098b30  mov r7,#0x7
098b32  sub r7,r6
098b34  mov [r0+#0x2],r7
098b38  cmp r7,0xf3f8
098b3c  jmpr cc_NC,0x098b44
098b3e  mov r6,[r0+#0x2]
098b42  jmpr cc_UC,0x098b48
098b44  LAB_098b44: mov r6,0xf3f8
098b48  LAB_098b48: sub 0xf3f8,r6
098b4c  mov r6,0xf3f8
098b50  cmp r6,#0x0
098b52  jmpr cc_ULE,0x098b76
098b54  subb 0xf402,0xff1e
098b58  movb RL7,#0xf
098b5a  andb 0xf402,RL7
098b5e  subb 0xf403,0xff1e
098b62  movb RL1,0xf403
098b66  jmpa cc_NE,0x098d1c
098b6a  calls 0x099376
098b6e  movb 0xf403,0xff1c
098b72  jmpa cc_UC,0x098d1c
098b76  LAB_098b76: movb 0xf3fd,0xff1c
098b7a  mov 0xf606,0xff1c
098b7e  jmpa cc_UC,0x098c4a
098b82  LAB_098b82: mov r6,0xf3fa
098b86  cmp r6,#0x2
098b88  jmpa cc_NE,0x098d1c
098b8c  movbz r12,RL7
098b8e  movb RL1,[r12+#0xf7f9]
098b92  cmpb RL1,#0x30
098b96  jmpr cc_EQ,0x098ba2
098b98  cmpb RL1,#0x31
098b9c  jmpr cc_EQ,0x098c0c
098b9e  jmpa cc_UC,0x098d1c
098ba2  LAB_098ba2: mov r6,0xf414
098ba6  cmp r6,#0x3e8
098baa  jmpa cc_UGT,0x098c34
098bae  jnb 0xfd00.0x3,0x098bbc
098bb2  mov 0xf3fe,r13
098bb6  mov 0xf400,r14
098bba  bclr 0xfd00.0x3
098bbc  LAB_098bbc: mov 0xf606,0xff1c
098bc0  jnb 0xfd00.0x2,0x098bf2
098bc4  movbz r6,RL7
098bc6  add r6,#0x6
098bc8  movb RL1,[r6+#0xf7f4]
098bcc  movb 0xf406,RL1
098bd0  movbz r6,RL7
098bd2  add r6,#0x7
098bd4  movb RL7,[r6+#0xf7f4]
098bd8  movb 0xf404,RL7
098bdc  movbz r6,RL7
098bde  add r6,#0x4
098be0  mov r12,#0x5
098be2  mov 0xfe0e,r6
098be6  div r12
098be8  mov r6,0xfe0e
098bec  movb 0xf405,RL6
098bf0  bclr 0xfd00.0x2
098bf2  LAB_098bf2: movb 0xf408,0xff1c
098bf6  mov r6,#0x6
098bf8  mov 0xf3fa,r6
098bfc  LAB_098bfc: movbz r6,0xf404
098c00  mov 0xf414,r6
098c04  calls 0x0993fa
098c08  jmpa cc_UC,0x098d1c
098c0c  LAB_098c0c: mov r6,0xf414
098c10  cmp r6,#0x3e8
098c14  jmpr cc_UGT,0x098c34
098c16  jnb 0xfd00.0x3,0x098c24
098c1a  mov 0xf3fe,r13
098c1e  mov 0xf400,r14
098c22  bclr 0xfd00.0x3
098c24  LAB_098c24: mov 0xf414,0xff1c
098c28  mov r6,#0x65
098c2c  mov 0xf606,r6
098c30  jmpa cc_UC,0x098d1c
098c34  LAB_098c34: calls 0x0994da
098c38  jmpa cc_UC,0x098d1c
098c3c  LAB_098c3c: bclr 0xfd00.0x1
098c3e  LAB_098c3e: mov 0xf3fe,r13
098c42  mov 0xf400,r14
098c46  movb 0xf3fd,0xff1c
098c4a  LAB_098c4a: mov r6,#0x3
098c4c  mov 0xf3fa,r6
098c50  jmpa cc_UC,0x098cfc
098c54  LAB_098c54: jnb r2.0x1,0x098d1c
098c58  movb RL7,#0x0
098c5a  movb RL2,#0x0
098c5c  jnb r3.0x3,0x098c7e
098c60  movb RL2,#0x1
098c62  movb RL7,#0x1
098c64  movb RL3,0xf7f9
098c68  movb RL6,#0x0
098c6a  LAB_098c6a: movbz r12,RL6
098c6c  movb RL1,[r12+#0xb430]
098c70  cmpb RL1,RL3
098c72  jmpr cc_NE,0x098c78
098c74  movb RL2,#0x0
098c76  jmpr cc_UC,0x098c7e
098c78  LAB_098c78: addb RL6,#0x1
098c7a  cmpb RL6,#0x2
098c7c  jmpr cc_C,0x098c6a
098c7e  LAB_098c7e: cmpb RL2,#0x0
098c80  jmpa cc_NE,0x098d1c
098c84  mov r13,#0xf7f9
098c88  movbz r6,RL7
098c8a  add r13,r6
098c8c  movb RL6,[r13]
098c8e  and r6,#0xf0
098c92  ashr r6,#0x4
098c94  movb RL1,RL6
098c96  jmpa cc_NE,0x098d1c
098c9a  movb RL6,[r13]
098c9c  movbz r12,RL6
098c9e  and r12,#0xf
098ca2  cmp r12,#0x0
098ca4  jmpa cc_ULE,0x098d1c
098ca8  movbz r6,RL7
098caa  mov r13,#0x7
098cac  sub r13,r6
098cae  cmp r13,r12
098cb0  jmpr cc_C,0x098d1c
098cb2  movb RL6,#0x0
098cb4  LAB_098cb4: mov r13,#0xf420
098cb8  movbz r14,RL6
098cba  mov r15,r14
098cbc  shl r14,#0x2
098cbe  add r14,r15
098cc0  shl r14,#0x1
098cc2  add r13,r14
098cc4  movb RL1,[r13]
098cc6  jmpr cc_NE,0x098d10
098cc8  movb RL6,#0x1
098cca  movb [r13],RL6
098ccc  sub 0xf416,0xff1e
098cd0  mov r1,r12
098cd2  movb [r14+#0xf418],RL1
098cd6  cmp r12,#0x7
098cd8  jmpr cc_ULE,0x098cdc
098cda  mov r12,#0x7
098cdc  LAB_098cdc: mov r13,#0x0
098cde  cmp r12,#0x0
098ce0  jmpr cc_ULE,0x098cfc
098ce2  LAB_098ce2: movbz r6,RL7
098ce4  mov r15,r13
098ce6  add r15,r6
098ce8  add r15,#0x6
098cea  movb RL6,[r15+#0xf7f4]
098cee  mov r15,r13
098cf0  add r15,r14
098cf2  movb [r15+#0xf419],RL6
098cf6  add r13,#0x1
098cf8  cmp r13,r12
098cfa  jmpr cc_C,0x098ce2
098cfc  LAB_098cfc: movb RL6,#0x25
098d00  movb 0xf7f4,RL6
098d04  LAB_098d04: mov r12,#0xf7f4
098d08  calls 0x0981f2
098d0c  movb [r0],RL4
098d0e  jmpr cc_UC,0x098d1c
098d10  LAB_098d10: addb RL6,#0x1
098d12  cmpb RL6,#0x1
098d14  jmpr cc_C,0x098cb4
098d16  jmpr cc_UC,0x098d1c
098d18  LAB_098d18: subb 0xcd5e,0xff1e
098d1c  LAB_098d1c: movb RL4,[r0]
098d1e  add r0,#0x6
098d20  mov r6,[r0+]
098d22  mov r7,[r0+]
098d24  rets
*/
