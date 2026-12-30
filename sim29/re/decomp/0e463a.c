// can_isotp @ 0e463a  (2060 bytes)

/* ISO 15765-2 transport layer over CAN1 (state v_isotp_state 0xC102, layer state 0xFA9E; buf
   0xC170, 136 B): handles SF/FF/CF/FC on 0x7E0/0x7DF/0x7E8, BS=3, STmin=2 ms, pad 0x00 (S75 098546)
    */

undefined2 can_isotp(ushort param_1)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  short sVar7;
  bool bVar8;
  ushort uVar9;
  ushort uVar10;
  short sVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  undefined2 uVar15;
  char unaff_r9;
  undefined4 uVar16;
  
  uVar15 = 0;
  sVar11 = v_can_tp_layer_st;
  if (sVar11 == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) == '+') {
      v_isotp_state = 0;
      v_kwp_msg_len = 0;
      DAT_00c0fe = 0;
      DAT_00c0fa = 0x88;
      v_kwp_buf_ptr = 0xc170;
      v_kwp_rx_ptr_sav = 0xc170;
      DAT_00c055 = 0;
      DAT_00c05a = 0;
      DAT_00c056 = 0;
      DAT_00c05b = 0;
      uVar10 = v_kwp_flags;
      v_kwp_flags = uVar10 & 0xfffd;
      DAT_00fb22 = 0x28;
      uVar15 = can_drv_process(0xfb22);
      v_can_tp_layer_st = 0x20;
    }
    else {
      DAT_00f581 = DAT_00f581 + '\x01';
    }
  }
  else if (sVar11 == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
    if (cVar1 == ',') {
      DAT_00fb22 = 0x29;
      uVar15 = can_drv_process(0xfb22);
      v_can_tp_layer_st = 0;
    }
    else if (cVar1 == '.') {
      DAT_00fb22 = 0x2a;
      uVar15 = can_drv_process(0xfb22);
    }
    else if (cVar1 == '-') {
      uVar10 = v_kwp_flags;
      if (((uVar10 & 1) == 0) &&
         (((sVar11 = v_isotp_state, sVar11 == 3 || (sVar11 == 6)) &&
          (sVar11 = v_isotp_state, sVar11 == 3)))) {
        uVar10 = v_kwp_msg_len;
        if (uVar10 < 8) {
          DAT_00fb27 = (char)uVar10;
          for (bVar12 = 0; uVar10 = v_kwp_msg_len, bVar12 < uVar10; bVar12 = bVar12 + 1) {
            uVar10 = v_kwp_buf_ptr;
            sVar11 = v_kwp_buf_ptr;
            v_kwp_buf_ptr = sVar11 + 1;
            (&DAT_00fb28)[bVar12] = *(undefined1 *)((uint3)(uVar10 & 0x3fff) + 0xf0000);
          }
          for (bVar12 = v_kwp_msg_len._0_1_; bVar12 < 7; bVar12 = bVar12 + 1) {
            (&DAT_00fb28)[bVar12] = 0;
          }
          DAT_00fb26 = DAT_09068d;
          DAT_00fb24 = prog_can1_mo_ptrs;
          v_isotp_state = 4;
          DAT_00fb22 = 0x2a;
          v_sys_tick_1ms_b = 0;
          DAT_00f7e4 = 0x65;
          uVar15 = can_drv_process(0xfb22);
        }
        else {
          uVar6 = v_kwp_msg_len;
          DAT_00c0fe = uVar6;
          uVar10 = v_kwp_msg_len;
          if (uVar10 < 0x1000) {
            DAT_00fb27 = (byte)(uVar10 >> 8) & 0xf | 0x10;
            uVar15 = v_kwp_msg_len;
            DAT_00fb28 = (char)uVar15;
            bVar12 = 0;
            do {
              uVar10 = v_kwp_buf_ptr;
              sVar11 = v_kwp_buf_ptr;
              v_kwp_buf_ptr = sVar11 + 1;
              (&DAT_00fb29)[bVar12] = *(undefined1 *)((uint3)(uVar10 & 0x3fff) + 0xf0000);
              sVar11 = DAT_00c0fe;
              DAT_00c0fe = sVar11 + -1;
              bVar12 = bVar12 + 1;
            } while (bVar12 < 6);
            DAT_00fb26 = DAT_09068d;
            DAT_00fb24 = prog_can1_mo_ptrs;
            DAT_00c05a = 1;
            DAT_00c05b = 0;
            v_isotp_state = 5;
            DAT_00fb22 = 0x2a;
            v_sys_tick_1ms_b = 0;
            DAT_00f7e4 = 0x65;
            uVar15 = can_drv_process(0xfb22);
          }
        }
      }
    }
    else if (cVar1 == ' ') {
      if ((*(byte *)((uint3)(*(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000)
                                                + 4U & 0x3fff) + 0xf0000) + 1U & 0x3fff) + 0xf0000)
          & 4) == 0) {
        DAT_00f9e0 = 0x26;
        uVar15 = can_api_request(0xf9e0);
      }
      else {
        sVar11 = v_isotp_state;
        if (sVar11 == 1) {
          uVar10 = v_sys_tick_1ms_b;
          if (uVar10 < 0x3e9) {
            v_sys_tick_1ms_b = 0;
            DAT_00f7e4 = 0x65;
          }
          else {
            can_isotp_reset();
          }
        }
        else if (sVar11 == 6) {
          uVar10 = v_sys_tick_1ms_b;
          if (uVar10 < 0x3e9) {
            DAT_00f7e4 = 0;
            sVar11 = DAT_00c0fe;
            if (sVar11 == 0) {
              v_isotp_state = 0;
              DAT_00f9e0 = 0x23;
              uVar15 = can_api_request(0xf9e0);
            }
            else {
              bVar14 = DAT_00c05b;
              bVar12 = DAT_00c059;
              if ((bVar14 < bVar12) || (cVar1 = DAT_00c059, cVar1 == '\0')) {
                bVar12 = DAT_00c058;
                if (bVar12 == 0) {
                  bVar12 = DAT_00c057;
                  v_sys_tick_1ms_b = (ushort)bVar12;
                  can_isotp_send_cf();
                }
                else {
                  DAT_00f7ce = (ushort)bVar12;
                }
              }
              else {
                v_sys_tick_1ms_b = 0;
                DAT_00f7e4 = 0x65;
                v_isotp_state = 2;
              }
            }
          }
          else {
            can_isotp_reset();
          }
        }
        else if (sVar11 == 4) {
          uVar10 = v_sys_tick_1ms_b;
          if (uVar10 < 0x3e9) {
            v_isotp_state = 0;
            DAT_00f7e4 = 0;
            DAT_00f9e0 = 0x23;
            uVar15 = can_api_request(0xf9e0);
          }
          else {
            can_isotp_reset();
          }
        }
        else if (sVar11 == 5) {
          uVar10 = v_sys_tick_1ms_b;
          if (uVar10 < 0x3e9) {
            v_isotp_state = 2;
            v_sys_tick_1ms_b = 0;
            DAT_00f7e4 = 0x65;
            uVar10 = v_kwp_flags;
            v_kwp_flags = uVar10 | 4;
            uVar10 = v_kwp_flags;
            v_kwp_flags = uVar10 | 8;
            DAT_00c054 = 0;
          }
          else {
            can_isotp_reset();
          }
        }
      }
    }
    else if (cVar1 == '!') {
      if ((*(byte *)((uint3)(*(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000)
                                                + 4U & 0x3fff) + 0xf0000) + 1U & 0x3fff) + 0xf0000)
          & 4) == 0) {
        DAT_00f9e0 = 0x27;
        uVar15 = can_api_request(0xf9e0);
      }
      else {
        uVar10 = v_kwp_flags;
        if (((uVar10 & 1) == 0) &&
           (((sVar11 = v_isotp_state, sVar11 == 0 || (sVar11 == 1)) || (sVar11 == 2)))) {
          uVar16 = can_decode_id(*(undefined2 *)
                                  ((uint3)(*(short *)((uint3)(*(short *)((uint3)(param_1 + 2 &
                                                                                0x3fff) + 0xf0000) +
                                                              2U & 0x3fff) + 0xf0000) + 2U & 0x3fff)
                                  + 0xf0000),
                                 *(undefined2 *)
                                  ((uint3)(*(short *)((uint3)(*(short *)((uint3)(param_1 + 2 &
                                                                                0x3fff) + 0xf0000) +
                                                              2U & 0x3fff) + 0xf0000) + 4U & 0x3fff)
                                  + 0xf0000),
                                 *(undefined2 *)
                                  ((uint3)(*(ushort *)
                                            ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) +
                                                               0xf0000) + 2U & 0x3fff) + 0xf0000) &
                                          0x3fff) + 0xf0000));
          sVar11 = (short)((uint)uVar16 >> 0x10);
          uVar10 = (ushort)uVar16;
          bVar8 = true;
          if ((*(byte *)((uint3)(*(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) +
                                                              0xf0000) + 4U & 0x3fff) + 0xf0000) +
                                 1U & 0x3fff) + 0xf0000) & 8) == 8) {
            bVar14 = 1;
            cVar1 = DAT_00f9e5;
            bVar12 = 0;
            do {
              if (cVar1 == *(char *)((uint3)bVar12 + 0x90716)) {
                bVar12 = DAT_00f9e6;
                unaff_r9 = (char)((short)(bVar12 & 0xf0) >> 4);
                cVar2 = DAT_00c054;
                if ((((cVar1 == cVar2) || (unaff_r9 == '\0')) || (unaff_r9 == '\x01')) ||
                   ((unaff_r9 == '\x03' && (uVar9 = v_kwp_flags, (uVar9 & 8) != 0)))) {
                  DAT_00c054 = cVar1;
                  bVar8 = false;
                }
                break;
              }
              bVar12 = bVar12 + 1;
            } while (bVar12 < 3);
          }
          else {
            bVar14 = 0;
            bVar12 = DAT_00f9e5;
            unaff_r9 = (char)((short)(bVar12 & 0xf0) >> 4);
            uVar9 = DAT_00c104;
            sVar4 = DAT_00c106;
            if (((sVar11 - sVar4 == (ushort)(uVar10 < uVar9) && uVar10 == uVar9) ||
                (unaff_r9 == '\0')) ||
               ((unaff_r9 == '\x01' ||
                ((unaff_r9 == '\x03' && (uVar9 = v_kwp_flags, (uVar9 & 8) != 0)))))) {
              bVar8 = false;
              bVar14 = 0;
            }
          }
          if (!bVar8) {
            if (unaff_r9 == '\0') {
              sVar4 = v_isotp_state;
              if (((sVar4 != 2) &&
                  (uVar9 = (byte)(&DAT_00f9e5)[bVar14] & 0xf, ((&DAT_00f9e5)[bVar14] & 0xf) != 0))
                 && (uVar9 <= 7 - bVar14)) {
                v_kwp_msg_len = uVar9;
                uVar15 = v_kwp_buf_ptr;
                v_kwp_rx_ptr_sav = uVar15;
                bVar12 = 1;
                while( true ) {
                  uVar3 = v_kwp_msg_len;
                  uVar5 = v_kwp_msg_len;
                  if (bVar12 != uVar5 && uVar3 <= bVar12) break;
                  uVar3 = DAT_00c0fa;
                  uVar5 = DAT_00c0fa;
                  if (bVar12 != uVar5 && uVar3 <= bVar12) break;
                  uVar3 = v_kwp_rx_ptr_sav;
                  sVar4 = v_kwp_rx_ptr_sav;
                  v_kwp_rx_ptr_sav = sVar4 + 1;
                  *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
                       (&DAT_00f9e5)[(ushort)bVar12 + (ushort)bVar14];
                  bVar12 = bVar12 + 1;
                }
                uVar3 = DAT_00c0fa;
                uVar5 = v_kwp_msg_len;
                if (uVar3 < uVar5) {
                  uVar3 = v_kwp_flags;
                  v_kwp_flags = uVar3 | 2;
                }
                else {
                  uVar3 = v_kwp_flags;
                  v_kwp_flags = uVar3 & 0xfffd;
                }
                DAT_00c104 = uVar10;
                DAT_00c106 = sVar11;
                DAT_00c054 = 0;
                v_isotp_state = 3;
                DAT_00f9e0 = 0x25;
                uVar15 = can_api_request(0xf9e0,uVar9);
              }
            }
            else if (unaff_r9 == '\x01') {
              sVar4 = v_isotp_state;
              if ((sVar4 != 2) &&
                 (uVar9 = ((byte)(&DAT_00f9e5)[bVar14] & 0xf) << 8 |
                          (ushort)(byte)(&DAT_00f9e6)[bVar14], 7 - bVar14 < uVar9)) {
                v_kwp_msg_len = uVar9;
                DAT_00c0fe = uVar9;
                uVar15 = v_kwp_buf_ptr;
                v_kwp_rx_ptr_sav = uVar15;
                for (bVar12 = bVar14 + 2;
                    (bVar12 < 8 && (uVar3 = DAT_00c0fa, (ushort)bVar12 - (bVar14 + 2) < uVar3));
                    bVar12 = bVar12 + 1) {
                  uVar3 = v_kwp_rx_ptr_sav;
                  sVar4 = v_kwp_rx_ptr_sav;
                  v_kwp_rx_ptr_sav = sVar4 + 1;
                  *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = (&DAT_00f9e5)[bVar12];
                }
                uVar3 = DAT_00c0fa;
                uVar5 = v_kwp_msg_len;
                if (uVar3 < uVar5) {
                  uVar3 = v_kwp_flags;
                  v_kwp_flags = uVar3 | 2;
                }
                else {
                  uVar3 = v_kwp_flags;
                  v_kwp_flags = uVar3 & 0xfffd;
                }
                sVar4 = DAT_00c0fe;
                DAT_00c0fe = sVar4 - (6 - (ushort)bVar14);
                v_isotp_state = 1;
                DAT_00c055 = 1;
                DAT_00c104 = uVar10;
                DAT_00c106 = sVar11;
                DAT_00c056 = 0;
                DAT_00f9e0 = 0x24;
                uVar15 = can_api_request(0xf9e0,uVar9);
              }
              can_isotp_send_fc();
            }
            else if (unaff_r9 == '\x02') {
              sVar11 = v_isotp_state;
              if (sVar11 == 1) {
                uVar10 = v_sys_tick_1ms_b;
                if (uVar10 < 0x3e9) {
                  v_sys_tick_1ms_b = 0;
                  DAT_00f7e4 = 0x65;
                  bVar12 = (&DAT_00f9e5)[bVar14];
                  bVar13 = DAT_00c055;
                  if ((bVar12 & 0xf) == bVar13) {
                    bVar13 = 1;
                    while( true ) {
                      uVar10 = 7 - bVar14;
                      uVar9 = DAT_00c0fe;
                      if (uVar10 < uVar9) {
                        uVar9 = (ushort)(byte)(7 - bVar14);
                      }
                      else {
                        uVar9 = DAT_00c0fe;
                      }
                      if (uVar9 < bVar13) break;
                      uVar10 = v_kwp_flags;
                      if ((uVar10 & 2) == 0) {
                        uVar10 = v_kwp_rx_ptr_sav;
                        sVar11 = v_kwp_rx_ptr_sav;
                        v_kwp_rx_ptr_sav = sVar11 + 1;
                        *(undefined1 *)((uint3)(uVar10 & 0x3fff) + 0xf0000) =
                             (&DAT_00f9e5)[(ushort)bVar13 + (ushort)bVar14];
                      }
                      else {
                        sVar11 = DAT_00c0fa;
                        sVar7 = DAT_00c0fe;
                        sVar4 = v_kwp_msg_len;
                        if ((ushort)bVar13 + sVar4 <= (ushort)(sVar11 + sVar7)) {
                          uVar10 = v_kwp_rx_ptr_sav;
                          sVar11 = v_kwp_rx_ptr_sav;
                          v_kwp_rx_ptr_sav = sVar11 + 1;
                          *(undefined1 *)((uint3)(uVar10 & 0x3fff) + 0xf0000) =
                               (&DAT_00f9e5)[(ushort)bVar13 + (ushort)bVar14];
                        }
                      }
                      bVar13 = bVar13 + 1;
                    }
                    uVar9 = DAT_00c0fe;
                    if (uVar9 <= uVar10) {
                      uVar10 = DAT_00c0fe;
                    }
                    sVar11 = DAT_00c0fe;
                    DAT_00c0fe = sVar11 - uVar10;
                    sVar11 = DAT_00c0fe;
                    if (sVar11 == 0) {
                      DAT_00c054 = 0;
                      DAT_00f7e4 = 0;
                      v_isotp_state = 3;
                      DAT_00f9e0 = 0x25;
                      uVar15 = can_api_request(0xf9e0);
                    }
                    else {
                      cVar1 = DAT_00c055;
                      DAT_00c055 = cVar1 + '\x01';
                      bVar14 = DAT_00c055;
                      DAT_00c055 = bVar14 & 0xf;
                      cVar1 = DAT_00c056;
                      DAT_00c056 = cVar1 + '\x01';
                      cVar1 = DAT_00c056;
                      if (cVar1 == '\x03') {
                        can_isotp_send_fc(bVar12 & 0xf);
                        DAT_00c056 = 0;
                      }
                    }
                  }
                  else {
                    can_isotp_reset();
                  }
                }
                else {
                  can_isotp_reset();
                }
              }
            }
            else if ((unaff_r9 == '\x03') && (sVar4 = v_isotp_state, sVar4 == 2)) {
              if ((&DAT_00f9e5)[bVar14] == '0') {
                uVar9 = v_sys_tick_1ms_b;
                if (uVar9 < 0x3e9) {
                  uVar9 = v_kwp_flags;
                  if ((uVar9 & 8) != 0) {
                    DAT_00c104 = uVar10;
                    DAT_00c106 = sVar11;
                    uVar10 = v_kwp_flags;
                    v_kwp_flags = uVar10 & 0xfff7;
                  }
                  DAT_00f7e4 = 0;
                  uVar10 = v_kwp_flags;
                  if ((uVar10 & 4) != 0) {
                    DAT_00c059 = (&DAT_00f9e6)[bVar14];
                    DAT_00c057 = (&DAT_00f9e7)[bVar14];
                    DAT_00c058 = (char)(((byte)(&DAT_00f9e7)[bVar14] + 4) / 5);
                    uVar10 = v_kwp_flags;
                    v_kwp_flags = uVar10 & 0xfffb;
                  }
                  DAT_00c05b = 0;
                  v_isotp_state = 6;
                  bVar12 = DAT_00c057;
                  v_sys_tick_1ms_b = (ushort)bVar12;
                  can_isotp_send_cf();
                }
                else {
                  can_isotp_reset();
                }
              }
              else if ((&DAT_00f9e5)[bVar14] == '1') {
                uVar9 = v_sys_tick_1ms_b;
                if (uVar9 < 0x3e9) {
                  uVar9 = v_kwp_flags;
                  if ((uVar9 & 8) != 0) {
                    DAT_00c104 = uVar10;
                    DAT_00c106 = sVar11;
                    uVar10 = v_kwp_flags;
                    v_kwp_flags = uVar10 & 0xfff7;
                  }
                  v_sys_tick_1ms_b = 0;
                  DAT_00f7e4 = 0x65;
                }
                else {
                  can_isotp_reset();
                }
              }
            }
          }
        }
      }
    }
    else {
      DAT_00f581 = DAT_00f581 + '\x01';
    }
  }
  else {
    DAT_00f581 = DAT_00f581 + '\x01';
  }
  return uVar15;
}


/* ---- disassembly ----
0e463a  mov [-r0],r12
0e463c  mov [-r0],r9
0e463e  mov [-r0],r8
0e4640  mov [-r0],r7
0e4642  mov [-r0],r6
0e4644  sub r0,#0xa
0e4648  mov r8,#0x0
0e464a  mov r4,0xfa9e
0e464e  cmp r4,#0x0
0e4650  jmpr cc_EQ,0x0e465c
0e4652  cmp r4,#0x20
0e4656  jmpr cc_EQ,0x0e46c2
0e4658  jmpa cc_UC,0x0e4e30
0e465c  LAB_0e465c: mov r4,[r0+#0x12]
0e4660  movb RL5,[r4]
0e4662  cmpb RL5,#0x2b
0e4666  jmpr cc_EQ,0x0e466a
0e4668  jmpr cc_UC,0x0e46ba
0e466a  LAB_0e466a: mov 0xc102,0xff1c
0e466e  mov 0xc0fc,0xff1c
0e4672  mov 0xc0fe,0xff1c
0e4676  mov r4,#0x88
0e467a  mov 0xc0fa,r4
0e467e  mov r5,#0xc170
0e4682  mov 0xc0f6,r5
0e4686  mov 0xc0f4,r5
0e468a  movb 0xc055,0xff1c
0e468e  movb 0xc05a,0xff1c
0e4692  movb 0xc056,0xff1c
0e4696  movb 0xc05b,0xff1c
0e469a  bclr 0xfd06.0x1
0e469c  movb RL4,#0x28
0e46a0  movb 0xfb22,RL4
0e46a4  mov r12,#0xfb22
0e46a8  calls 0x0e4e46
0e46ac  mov r8,r4
0e46ae  mov r4,#0x20
0e46b2  mov 0xfa9e,r4
0e46b6  jmpa cc_UC,0x0e4e34
0e46ba  LAB_0e46ba: subb 0xf581,0xff1e
0e46be  jmpa cc_UC,0x0e4e34
0e46c2  LAB_0e46c2: mov r4,[r0+#0x12]
0e46c6  movb RL5,[r4]
0e46c8  cmpb RL5,#0x2c
0e46cc  jmpr cc_EQ,0x0e46ee
0e46ce  cmpb RL5,#0x2e
0e46d2  jmpr cc_EQ,0x0e4708
0e46d4  cmpb RL5,#0x2d
0e46d8  jmpr cc_EQ,0x0e471e
0e46da  cmpb RL5,#0x20
0e46de  jmpa cc_EQ,0x0e4846
0e46e2  cmpb RL5,#0x21
0e46e6  jmpa cc_EQ,0x0e4992
0e46ea  jmpa cc_UC,0x0e4e2a
0e46ee  LAB_0e46ee: movb RL4,#0x29
0e46f2  movb 0xfb22,RL4
0e46f6  mov r12,#0xfb22
0e46fa  calls 0x0e4e46
0e46fe  mov r8,r4
0e4700  mov 0xfa9e,0xff1c
0e4704  jmpa cc_UC,0x0e4e34
0e4708  LAB_0e4708: movb RL4,#0x2a
0e470c  movb 0xfb22,RL4
0e4710  mov r12,#0xfb22
0e4714  calls 0x0e4e46
0e4718  mov r8,r4
0e471a  jmpa cc_UC,0x0e4e34
0e471e  LAB_0e471e: jnb 0xfd06.0x0,0x0e4726
0e4722  jmpa cc_UC,0x0e4e34
0e4726  LAB_0e4726: mov r4,0xc102
0e472a  cmp r4,#0x3
0e472c  jmpr cc_EQ,0x0e4734
0e472e  cmp r4,#0x6
0e4730  jmpa cc_NE,0x0e4e34
0e4734  LAB_0e4734: mov r4,0xc102
0e4738  cmp r4,#0x3
0e473a  jmpr cc_EQ,0x0e4740
0e473c  jmpa cc_UC,0x0e4e34
0e4740  LAB_0e4740: mov r4,0xc0fc
0e4744  cmp r4,#0x7
0e4746  jmpr cc_UGT,0x0e47b8
0e4748  movb 0xfb27,RL4
0e474c  movb RL6,#0x0
0e474e  jmpr cc_UC,0x0e4762
0e4750  LAB_0e4750: mov r4,0xc0f6
0e4754  sub 0xc0f6,0xff1e
0e4758  movb RL5,[r4]
0e475a  movbz r4,RL6
0e475c  movb [r4+#0xfb28],RL5
0e4760  addb RL6,#0x1
0e4762  LAB_0e4762: movbz r4,RL6
0e4764  cmp r4,0xc0fc
0e4768  jmpr cc_C,0x0e4750
0e476a  movb RL6,0xc0fc
0e476e  jmpr cc_UC,0x0e477a
0e4770  LAB_0e4770: movb RL4,#0x0
0e4772  movbz r5,RL6
0e4774  movb [r5+#0xfb28],RL4
0e4778  addb RL6,#0x1
0e477a  LAB_0e477a: movbz r4,RL6
0e477c  cmp r4,#0x7
0e477e  jmpr cc_SLT,0x0e4770
0e4780  movb RL4,0x468d
0e4784  movb 0xfb26,RL4
0e4788  mov r4,0x4698
0e478c  mov 0xfb24,r4
0e4790  mov r5,#0x4
0e4792  mov 0xc102,r5
0e4796  movb RL4,#0x2a
0e479a  movb 0xfb22,RL4
0e479e  mov 0xc100,0xff1c
0e47a2  mov r4,#0x65
0e47a6  mov 0xf7e4,r4
0e47aa  mov r12,#0xfb22
0e47ae  calls 0x0e4e46
0e47b2  mov r8,r4
0e47b4  jmpa cc_UC,0x0e4e34
0e47b8  LAB_0e47b8: mov r4,0xc0fc
0e47bc  mov 0xc0fe,r4
0e47c0  mov r5,0xc0fc
0e47c4  cmp r5,#0xfff
0e47c8  jmpa cc_UGT,0x0e4e34
0e47cc  shr r5,#0x8
0e47ce  and r5,#0xf
0e47d2  or r5,#0x10
0e47d6  movb 0xfb27,RL5
0e47da  mov r5,0xc0fc
0e47de  and r5,#0xff
0e47e2  movb 0xfb28,RL5
0e47e6  movb RL6,#0x0
0e47e8  LAB_0e47e8: mov r4,0xc0f6
0e47ec  sub 0xc0f6,0xff1e
0e47f0  movb RL5,[r4]
0e47f2  movbz r4,RL6
0e47f4  movb [r4+#0xfb29],RL5
0e47f8  add 0xc0fe,0xff1e
0e47fc  addb RL6,#0x1
0e47fe  movbz r4,RL6
0e4800  cmp r4,#0x6
0e4802  jmpr cc_SLT,0x0e47e8
0e4804  movb RL4,0x468d
0e4808  movb 0xfb26,RL4
0e480c  mov r4,0x4698
0e4810  mov 0xfb24,r4
0e4814  movb RL4,#0x1
0e4816  movb 0xc05a,RL4
0e481a  movb 0xc05b,0xff1c
0e481e  mov r4,#0x5
0e4820  mov 0xc102,r4
0e4824  movb RL4,#0x2a
0e4828  movb 0xfb22,RL4
0e482c  mov 0xc100,0xff1c
0e4830  mov r4,#0x65
0e4834  mov 0xf7e4,r4
0e4838  mov r12,#0xfb22
0e483c  calls 0x0e4e46
0e4840  mov r8,r4
0e4842  jmpa cc_UC,0x0e4e34
0e4846  LAB_0e4846: mov r4,[r0+#0x12]
0e484a  mov r5,[r4+#0x2]
0e484e  mov r2,[r5+#0x4]
0e4852  movb RL4,[r2+#0x1]
0e4856  movbz r4,RL4
0e4858  and r4,#0x4
0e485a  cmp r4,#0x0
0e485c  jmpr cc_NE,0x0e4874
0e485e  movb RL4,#0x26
0e4862  movb 0xf9e0,RL4
0e4866  mov r12,#0xf9e0
0e486a  calls 0x0e4200
0e486e  mov r8,r4
0e4870  jmpa cc_UC,0x0e4e34
0e4874  LAB_0e4874: mov r4,0xc102
0e4878  cmp r4,#0x1
0e487a  jmpr cc_EQ,0x0e488c
0e487c  cmp r4,#0x6
0e487e  jmpr cc_EQ,0x0e48a8
0e4880  cmp r4,#0x4
0e4882  jmpr cc_EQ,0x0e492a
0e4884  cmp r4,#0x5
0e4886  jmpr cc_EQ,0x0e495a
0e4888  jmpa cc_UC,0x0e4e34
0e488c  LAB_0e488c: mov r4,0xc100
0e4890  cmp r4,#0x3e8
0e4894  jmpa cc_UGT,0x0e498a
0e4898  mov 0xc100,0xff1c
0e489c  mov r4,#0x65
0e48a0  mov 0xf7e4,r4
0e48a4  jmpa cc_UC,0x0e4e34
0e48a8  LAB_0e48a8: mov r4,0xc100
0e48ac  cmp r4,#0x3e8
0e48b0  jmpr cc_UGT,0x0e4922
0e48b2  mov 0xf7e4,0xff1c
0e48b6  mov r5,0xc0fe
0e48ba  cmp r5,#0x0
0e48bc  jmpr cc_EQ,0x0e4908
0e48be  movb RL4,0xc05b
0e48c2  cmpb RL4,0xc059
0e48c6  jmpr cc_C,0x0e48d0
0e48c8  movb RL5,0xc059
0e48cc  cmpb RL5,#0x0
0e48ce  jmpr cc_NE,0x0e48f2
0e48d0  LAB_0e48d0: movb RL4,0xc058
0e48d4  cmpb RL4,#0x0
0e48d6  jmpr cc_EQ,0x0e48e2
0e48d8  movbz r4,RL4
0e48da  mov 0xf7ce,r4
0e48de  jmpa cc_UC,0x0e4e34
0e48e2  LAB_0e48e2: movbz r4,0xc057
0e48e6  mov 0xc100,r4
0e48ea  calls 0x0e5648
0e48ee  jmpa cc_UC,0x0e4e34
0e48f2  LAB_0e48f2: mov 0xc100,0xff1c
0e48f6  mov r4,#0x65
0e48fa  mov 0xf7e4,r4
0e48fe  mov r5,#0x2
0e4900  mov 0xc102,r5
0e4904  jmpa cc_UC,0x0e4e34
0e4908  LAB_0e4908: mov 0xc102,0xff1c
0e490c  movb RL4,#0x23
0e4910  movb 0xf9e0,RL4
0e4914  mov r12,#0xf9e0
0e4918  calls 0x0e4200
0e491c  mov r8,r4
0e491e  jmpa cc_UC,0x0e4e34
0e4922  LAB_0e4922: calls 0x0e572c
0e4926  jmpa cc_UC,0x0e4e34
0e492a  LAB_0e492a: mov r4,0xc100
0e492e  cmp r4,#0x3e8
0e4932  jmpr cc_UGT,0x0e4952
0e4934  mov 0xc102,0xff1c
0e4938  mov 0xf7e4,0xff1c
0e493c  movb RL4,#0x23
0e4940  movb 0xf9e0,RL4
0e4944  mov r12,#0xf9e0
0e4948  calls 0x0e4200
0e494c  mov r8,r4
0e494e  jmpa cc_UC,0x0e4e34
0e4952  LAB_0e4952: calls 0x0e572c
0e4956  jmpa cc_UC,0x0e4e34
0e495a  LAB_0e495a: mov r4,0xc100
0e495e  cmp r4,#0x3e8
0e4962  jmpr cc_UGT,0x0e4982
0e4964  mov r5,#0x2
0e4966  mov 0xc102,r5
0e496a  mov 0xc100,0xff1c
0e496e  mov r4,#0x65
0e4972  mov 0xf7e4,r4
0e4976  bset 0xfd06.0x2
0e4978  bset 0xfd06.0x3
0e497a  movb 0xc054,0xff1c
0e497e  jmpa cc_UC,0x0e4e34
0e4982  LAB_0e4982: calls 0x0e572c
0e4986  jmpa cc_UC,0x0e4e34
0e498a  LAB_0e498a: calls 0x0e572c
0e498e  jmpa cc_UC,0x0e4e34
0e4992  LAB_0e4992: mov r4,[r0+#0x12]
0e4996  add r4,#0x2
0e4998  mov r5,[r4]
0e499a  mov r4,[r5+#0x4]
0e499e  movb RL5,[r4+#0x1]
0e49a2  movbz r4,RL5
0e49a4  and r4,#0x4
0e49a6  cmp r4,#0x0
0e49a8  jmpr cc_NE,0x0e49c0
0e49aa  movb RL4,#0x27
0e49ae  movb 0xf9e0,RL4
0e49b2  mov r12,#0xf9e0
0e49b6  calls 0x0e4200
0e49ba  mov r8,r4
0e49bc  jmpa cc_UC,0x0e4e34
0e49c0  LAB_0e49c0: jnb 0xfd06.0x0,0x0e49c8
0e49c4  jmpa cc_UC,0x0e4e34
0e49c8  LAB_0e49c8: mov r4,0xc102
0e49cc  cmp r4,#0x0
0e49ce  jmpr cc_EQ,0x0e49da
0e49d0  cmp r4,#0x1
0e49d2  jmpr cc_EQ,0x0e49da
0e49d4  cmp r4,#0x2
0e49d6  jmpa cc_NE,0x0e4e34
0e49da  LAB_0e49da: mov r4,[r0+#0x12]
0e49de  mov r5,[r4+#0x2]
0e49e2  mov r2,[r5+#0x2]
0e49e6  mov r12,[r2+#0x2]
0e49ea  mov r5,[r4+#0x2]
0e49ee  mov r2,[r5+#0x2]
0e49f2  mov r13,[r2+#0x4]
0e49f6  mov r5,[r4+#0x2]
0e49fa  mov r2,[r5+#0x2]
0e49fe  mov r14,[r2]
0e4a00  calls 0x0e5a4c
0e4a04  mov [r0+#0x2],r4
0e4a08  mov [r0+#0x4],r5
0e4a0c  movb RL4,#0x1
0e4a0e  movb [r0+#0x6],RL4
0e4a12  mov r4,[r0+#0x12]
0e4a16  mov r2,[r4+#0x2]
0e4a1a  mov r3,[r2+#0x4]
0e4a1e  movb RL4,[r3+#0x1]
0e4a22  movbz r4,RL4
0e4a24  and r4,#0x8
0e4a28  cmp r4,#0x8
0e4a2c  jmpr cc_NE,0x0e4a90
0e4a2e  movb RL7,#0x1
0e4a30  movb RL4,0xf9e5
0e4a34  movb [r0+#0x7],RL4
0e4a38  movb RL6,#0x0
0e4a3a  LAB_0e4a3a: movbz r4,RL6
0e4a3c  movb RL5,[r4+#0x4716]
0e4a40  movb RL4,[r0+#0x7]
0e4a44  cmpb RL4,RL5
0e4a46  jmpr cc_NE,0x0e4a88
0e4a48  movbz r4,RL7
0e4a4a  movb RL5,[r4+#0xf9e5]
0e4a4e  movbz r4,RL5
0e4a50  and r4,#0xf0
0e4a54  ashr r4,#0x4
0e4a56  mov r9,r4
0e4a58  movb RL4,[r0+#0x7]
0e4a5c  cmpb RL4,0xc054
0e4a60  jmpr cc_EQ,0x0e4a78
0e4a62  mov r5,r9
0e4a64  cmpb RL5,#0x0
0e4a66  jmpr cc_EQ,0x0e4a78
0e4a68  mov r5,r9
0e4a6a  cmpb RL5,#0x1
0e4a6c  jmpr cc_EQ,0x0e4a78
0e4a6e  mov r5,r9
0e4a70  cmpb RL5,#0x3
0e4a72  jmpr cc_NE,0x0e4ad0
0e4a74  jnb 0xfd06.0x3,0x0e4ad0
0e4a78  LAB_0e4a78: movb RL4,[r0+#0x7]
0e4a7c  movb 0xc054,RL4
0e4a80  movb RL5,#0x0
0e4a82  movb [r0+#0x6],RL5
0e4a86  jmpr cc_UC,0x0e4ad0
0e4a88  LAB_0e4a88: addb RL6,#0x1
0e4a8a  cmpb RL6,#0x3
0e4a8c  jmpr cc_C,0x0e4a3a
0e4a8e  jmpr cc_UC,0x0e4ad0
0e4a90  LAB_0e4a90: movb RL7,#0x0
0e4a92  movbz r4,RL7
0e4a94  movb RL5,[r4+#0xf9e5]
0e4a98  movbz r4,RL5
0e4a9a  and r4,#0xf0
0e4a9e  ashr r4,#0x4
0e4aa0  mov r9,r4
0e4aa2  mov r4,[r0+#0x2]
0e4aa6  mov r5,[r0+#0x4]
0e4aaa  sub r4,0xc104
0e4aae  subc r5,0xc106
0e4ab2  jmpr cc_EQ,0x0e4aca
0e4ab4  mov r4,r9
0e4ab6  cmpb RL4,#0x0
0e4ab8  jmpr cc_EQ,0x0e4aca
0e4aba  mov r4,r9
0e4abc  cmpb RL4,#0x1
0e4abe  jmpr cc_EQ,0x0e4aca
0e4ac0  mov r4,r9
0e4ac2  cmpb RL4,#0x3
0e4ac4  jmpr cc_NE,0x0e4ad0
0e4ac6  jnb 0xfd06.0x3,0x0e4ad0
0e4aca  LAB_0e4aca: movb RL4,#0x0
0e4acc  movb [r0+#0x6],RL4
0e4ad0  LAB_0e4ad0: movb RL4,[r0+#0x6]
0e4ad4  cmpb RL4,#0x0
0e4ad6  jmpa cc_NE,0x0e4e34
0e4ada  mov r5,r9
0e4adc  cmpb RL5,#0x0
0e4ade  jmpr cc_EQ,0x0e4af4
0e4ae0  cmpb RL5,#0x1
0e4ae2  jmpr cc_EQ,0x0e4b66
0e4ae4  cmpb RL5,#0x2
0e4ae6  jmpa cc_EQ,0x0e4c26
0e4aea  cmpb RL5,#0x3
0e4aec  jmpa cc_EQ,0x0e4d36
0e4af0  jmpa cc_UC,0x0e4e34
0e4af4  LAB_0e4af4: mov r4,0xc102
0e4af8  cmp r4,#0x2
0e4afa  jmpa cc_EQ,0x0e4e34
0e4afe  movbz r5,RL7
0e4b00  movb RL4,[r5+#0xf9e5]
0e4b04  movbz r4,RL4
0e4b06  and r4,#0xf
0e4b0a  mov [r0],r4
0e4b0c  cmp r4,#0x0
0e4b0e  jmpa cc_ULE,0x0e4e34
0e4b12  movbz r5,RL7
0e4b14  mov r2,#0x7
0e4b16  sub r2,r5
0e4b18  cmp r4,r2
0e4b1a  jmpa cc_UGT,0x0e4e34
0e4b1e  mov 0xc0fc,[r0]
0e4b22  mov r5,0xc0f6
0e4b26  mov 0xc0f4,r5
0e4b2a  movb RL6,#0x1
0e4b2c  jmpr cc_UC,0x0e4b44
0e4b2e  LAB_0e4b2e: movbz r4,RL6
0e4b30  movbz r5,RL7
0e4b32  add r4,r5
0e4b34  movb RL5,[r4+#0xf9e5]
0e4b38  mov r4,0xc0f4
0e4b3c  sub 0xc0f4,0xff1e
0e4b40  movb [r4],RL5
0e4b42  addb RL6,#0x1
0e4b44  LAB_0e4b44: movbz r4,RL6
0e4b46  cmp r4,0xc0fc
0e4b4a  jmpr cc_UGT,0x0e4b54
0e4b4c  movbz r4,RL6
0e4b4e  cmp r4,0xc0fa
0e4b52  jmpr cc_ULE,0x0e4b2e
0e4b54  LAB_0e4b54: mov r4,0xc0fa
0e4b58  cmp r4,0xc0fc
0e4b5c  jmpa cc_NC,0x0e4dfa
0e4b60  bset 0xfd06.0x1
0e4b62  jmpa cc_UC,0x0e4dfc
0e4b66  LAB_0e4b66: mov r4,0xc102
0e4b6a  cmp r4,#0x2
0e4b6c  jmpr cc_EQ,0x0e4c1e
0e4b6e  movbz r5,RL7
0e4b70  movb RL4,[r5+#0xf9e5]
0e4b74  movbz r4,RL4
0e4b76  and r4,#0xf
0e4b7a  shl r4,#0x8
0e4b7c  mov [r0],r4
0e4b7e  movbz r5,RL7
0e4b80  movb RL4,[r5+#0xf9e6]
0e4b84  movbz r4,RL4
0e4b86  mov r5,[r0]
0e4b88  or r5,r4
0e4b8a  mov [r0],r5
0e4b8c  movbz r4,RL7
0e4b8e  mov r2,#0x7
0e4b90  sub r2,r4
0e4b92  cmp r5,r2
0e4b94  jmpr cc_ULE,0x0e4c1e
0e4b96  mov 0xc0fc,[r0]
0e4b9a  mov 0xc0fe,[r0]
0e4b9e  mov r4,0xc0f6
0e4ba2  mov 0xc0f4,r4
0e4ba6  movb RL6,#0x2
0e4ba8  addb RL6,RL7
0e4baa  jmpr cc_UC,0x0e4bbe
0e4bac  LAB_0e4bac: movbz r4,RL6
0e4bae  movb RL5,[r4+#0xf9e5]
0e4bb2  mov r4,0xc0f4
0e4bb6  sub 0xc0f4,0xff1e
0e4bba  movb [r4],RL5
0e4bbc  addb RL6,#0x1
0e4bbe  LAB_0e4bbe: cmpb RL6,#0x8
0e4bc2  jmpr cc_NC,0x0e4bd2
0e4bc4  movbz r4,RL7
0e4bc6  add r4,#0x2
0e4bc8  movbz r5,RL6
0e4bca  sub r5,r4
0e4bcc  cmp r5,0xc0fa
0e4bd0  jmpr cc_C,0x0e4bac
0e4bd2  LAB_0e4bd2: mov r4,0xc0fa
0e4bd6  cmp r4,0xc0fc
0e4bda  jmpr cc_NC,0x0e4be0
0e4bdc  bset 0xfd06.0x1
0e4bde  jmpr cc_UC,0x0e4be2
0e4be0  LAB_0e4be0: bclr 0xfd06.0x1
0e4be2  LAB_0e4be2: movbz r4,RL7
0e4be4  mov r5,#0x6
0e4be6  sub r5,r4
0e4be8  sub 0xc0fe,r5
0e4bec  mov r4,#0x1
0e4bee  mov 0xc102,r4
0e4bf2  movb RL4,#0x1
0e4bf4  movb 0xc055,RL4
0e4bf8  mov r4,[r0+#0x2]
0e4bfc  mov r5,[r0+#0x4]
0e4c00  mov 0xc104,r4
0e4c04  mov 0xc106,r5
0e4c08  movb 0xc056,0xff1c
0e4c0c  movb RL4,#0x24
0e4c10  movb 0xf9e0,RL4
0e4c14  mov r12,#0xf9e0
0e4c18  calls 0x0e4200
0e4c1c  mov r8,r4
0e4c1e  LAB_0e4c1e: calls 0x0e55bc
0e4c22  jmpa cc_UC,0x0e4e34
0e4c26  LAB_0e4c26: mov r4,0xc102
0e4c2a  cmp r4,#0x1
0e4c2c  jmpa cc_NE,0x0e4e34
0e4c30  mov r5,0xc100
0e4c34  cmp r5,#0x3e8
0e4c38  jmpa cc_UGT,0x0e4d2e
0e4c3c  mov 0xc100,0xff1c
0e4c40  mov r5,#0x65
0e4c44  mov 0xf7e4,r5
0e4c48  movbz r2,RL7
0e4c4a  movb RL4,[r2+#0xf9e5]
0e4c4e  andb RL4,#0xf
0e4c52  movb [r0+#0x8],RL4
0e4c56  cmpb RL4,0xc055
0e4c5a  jmpr cc_NE,0x0e4d26
0e4c5c  movb RL6,#0x1
0e4c5e  jmpr cc_UC,0x0e4ca2
0e4c60  LAB_0e4c60: jb 0xfd06.0x1,0x0e4c7a
0e4c64  movbz r4,RL6
0e4c66  movbz r5,RL7
0e4c68  add r4,r5
0e4c6a  movb RL5,[r4+#0xf9e5]
0e4c6e  mov r4,0xc0f4
0e4c72  sub 0xc0f4,0xff1e
0e4c76  movb [r4],RL5
0e4c78  jmpr cc_UC,0x0e4ca0
0e4c7a  LAB_0e4c7a: mov r4,0xc0fa
0e4c7e  add r4,0xc0fe
0e4c82  movbz r5,RL6
0e4c84  add r5,0xc0fc
0e4c88  cmp r4,r5
0e4c8a  jmpr cc_C,0x0e4ca0
0e4c8c  movbz r4,RL6
0e4c8e  movbz r5,RL7
0e4c90  add r4,r5
0e4c92  movb RL5,[r4+#0xf9e5]
0e4c96  mov r4,0xc0f4
0e4c9a  sub 0xc0f4,0xff1e
0e4c9e  movb [r4],RL5
0e4ca0  LAB_0e4ca0: addb RL6,#0x1
0e4ca2  LAB_0e4ca2: movbz r4,RL7
0e4ca4  mov r1,#0x7
0e4ca6  sub r1,r4
0e4ca8  cmp r1,0xc0fe
0e4cac  jmpr cc_NC,0x0e4cb8
0e4cae  jmpr cc_UC,0x0e4cb0
0e4cb0  LAB_0e4cb0: movb RL4,#0x7
0e4cb2  subb RL4,RL7
0e4cb4  movbz r4,RL4
0e4cb6  jmpr cc_UC,0x0e4cbc
0e4cb8  LAB_0e4cb8: mov r4,0xc0fe
0e4cbc  LAB_0e4cbc: movbz r5,RL6
0e4cbe  cmp r5,r4
0e4cc0  jmpr cc_ULE,0x0e4c60
0e4cc2  cmp r1,0xc0fe
0e4cc6  jmpr cc_NC,0x0e4cce
0e4cc8  jmpr cc_UC,0x0e4cca
0e4cca  LAB_0e4cca: mov r4,r1
0e4ccc  jmpr cc_UC,0x0e4cd2
0e4cce  LAB_0e4cce: mov r4,0xc0fe
0e4cd2  LAB_0e4cd2: sub 0xc0fe,r4
0e4cd6  mov r4,0xc0fe
0e4cda  cmp r4,#0x0
0e4cdc  jmpr cc_ULE,0x0e4d02
0e4cde  subb 0xc055,0xff1e
0e4ce2  movb RL4,#0xf
0e4ce4  andb 0xc055,RL4
0e4ce8  subb 0xc056,0xff1e
0e4cec  movb RL4,0xc056
0e4cf0  cmpb RL4,#0x3
0e4cf2  jmpa cc_NE,0x0e4e34
0e4cf6  calls 0x0e55bc
0e4cfa  movb 0xc056,0xff1c
0e4cfe  jmpa cc_UC,0x0e4e34
0e4d02  LAB_0e4d02: movb 0xc054,0xff1c
0e4d06  mov 0xf7e4,0xff1c
0e4d0a  mov r4,#0x3
0e4d0c  mov 0xc102,r4
0e4d10  movb RL4,#0x25
0e4d14  movb 0xf9e0,RL4
0e4d18  mov r12,#0xf9e0
0e4d1c  calls 0x0e4200
0e4d20  mov r8,r4
0e4d22  jmpa cc_UC,0x0e4e34
0e4d26  LAB_0e4d26: calls 0x0e572c
0e4d2a  jmpa cc_UC,0x0e4e34
0e4d2e  LAB_0e4d2e: calls 0x0e572c
0e4d32  jmpa cc_UC,0x0e4e34
0e4d36  LAB_0e4d36: mov r4,0xc102
0e4d3a  cmp r4,#0x2
0e4d3c  jmpa cc_NE,0x0e4e34
0e4d40  movbz r5,RL7
0e4d42  movb RL4,[r5+#0xf9e5]
0e4d46  cmpb RL4,#0x30
0e4d4a  jmpr cc_EQ,0x0e4d56
0e4d4c  cmpb RL4,#0x31
0e4d50  jmpr cc_EQ,0x0e4dc0
0e4d52  jmpa cc_UC,0x0e4e34
0e4d56  LAB_0e4d56: mov r4,0xc100
0e4d5a  cmp r4,#0x3e8
0e4d5e  jmpr cc_UGT,0x0e4df4
0e4d60  jnb 0xfd06.0x3,0x0e4d76
0e4d64  mov r4,[r0+#0x2]
0e4d68  mov r5,[r0+#0x4]
0e4d6c  mov 0xc104,r4
0e4d70  mov 0xc106,r5
0e4d74  bclr 0xfd06.0x3
0e4d76  LAB_0e4d76: mov 0xf7e4,0xff1c
0e4d7a  jnb 0xfd06.0x2,0x0e4da8
0e4d7e  movbz r4,RL7
0e4d80  movb RL5,[r4+#0xf9e6]
0e4d84  movb 0xc059,RL5
0e4d88  movbz r4,RL7
0e4d8a  movb RL3,[r4+#0xf9e7]
0e4d8e  movb 0xc057,RL3
0e4d92  movbz r4,RL3
0e4d94  add r4,#0x4
0e4d96  mov r5,#0x5
0e4d98  mov 0xfe0e,r4
0e4d9c  div r5
0e4d9e  mov r4,0xfe0e
0e4da2  movb 0xc058,RL4
0e4da6  bclr 0xfd06.0x2
0e4da8  LAB_0e4da8: movb 0xc05b,0xff1c
0e4dac  mov r4,#0x6
0e4dae  mov 0xc102,r4
0e4db2  movbz r5,0xc057
0e4db6  mov 0xc100,r5
0e4dba  calls 0x0e5648
0e4dbe  jmpr cc_UC,0x0e4e34
0e4dc0  LAB_0e4dc0: mov r4,0xc100
0e4dc4  cmp r4,#0x3e8
0e4dc8  jmpr cc_UGT,0x0e4dee
0e4dca  jnb 0xfd06.0x3,0x0e4de0
0e4dce  mov r4,[r0+#0x2]
0e4dd2  mov r5,[r0+#0x4]
0e4dd6  mov 0xc104,r4
0e4dda  mov 0xc106,r5
0e4dde  bclr 0xfd06.0x3
0e4de0  LAB_0e4de0: mov 0xc100,0xff1c
0e4de4  mov r4,#0x65
0e4de8  mov 0xf7e4,r4
0e4dec  jmpr cc_UC,0x0e4e34
0e4dee  LAB_0e4dee: calls 0x0e572c
0e4df2  jmpr cc_UC,0x0e4e34
0e4df4  LAB_0e4df4: calls 0x0e572c
0e4df8  jmpr cc_UC,0x0e4e34
0e4dfa  LAB_0e4dfa: bclr 0xfd06.0x1
0e4dfc  LAB_0e4dfc: mov r4,[r0+#0x2]
0e4e00  mov r5,[r0+#0x4]
0e4e04  mov 0xc104,r4
0e4e08  mov 0xc106,r5
0e4e0c  movb 0xc054,0xff1c
0e4e10  mov r2,#0x3
0e4e12  mov 0xc102,r2
0e4e16  movb RL4,#0x25
0e4e1a  movb 0xf9e0,RL4
0e4e1e  mov r12,#0xf9e0
0e4e22  calls 0x0e4200
0e4e26  mov r8,r4
0e4e28  jmpr cc_UC,0x0e4e34
0e4e2a  LAB_0e4e2a: subb 0xf581,0xff1e
0e4e2e  jmpr cc_UC,0x0e4e34
0e4e30  LAB_0e4e30: subb 0xf581,0xff1e
0e4e34  LAB_0e4e34: mov r4,r8
0e4e36  add r0,#0xa
0e4e3a  mov r6,[r0+]
0e4e3c  mov r7,[r0+]
0e4e3e  mov r8,[r0+]
0e4e40  mov r9,[r0+]
0e4e42  add r0,#0x2
0e4e44  rets
*/
