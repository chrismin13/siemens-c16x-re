// nvm_eeprom_task @ 0e8e9e  (2028 bytes)

/* Task 0x02 (Q3): non-blocking 93C86 EEPROM read/verify/write/repair state machine (state
   v_nvm_state 0xD4AA: 2 idle, 3..7 write+verify with 5 retries, 8..9 background verify), jump table
   0x909DA */

void nvm_eeprom_task(void)

{
  undefined2 uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  undefined2 uVar5;
  byte bVar6;
  byte bVar7;
  undefined1 uVar8;
  short sVar9;
  char cVar10;
  bool bVar11;
  
  uVar2 = DAT_00fd90;
  DAT_00fd90 = uVar2 & 0xfffb;
  DAT_00f7cc = 0;
  uVar2 = v_fuel_tc_flags;
  v_fuel_tc_flags = uVar2 | 0x4000;
  uVar1 = v_nvm_state;
  switch(uVar1) {
  case 3:
    cVar10 = v_nvm_wr_q_cnt;
    if (cVar10 == '\0') {
      v_nvm_state = 2;
    }
    else {
      DAT_00d4ae = 0x49ae;
      DAT_00d4b2 = DAT_0f09ae;
      DAT_00d4b4 = 0;
      bVar11 = false;
      cVar10 = '\0';
      while ((((sVar3 = DAT_00d4ae, sVar3 != 0 && (sVar9 = DAT_00d4b2, sVar9 != 0)) && (!bVar11)) &&
             (*(short *)((uint3)(sVar3 + 2U & 0x3fff) + 0xf0000) != 0))) {
        if (cVar10 == DAT_00f5a0) {
          bVar11 = true;
        }
        else if ((char)(cVar10 + '\x01') == DAT_00f5a0) {
          bVar11 = true;
          sVar3 = DAT_00d4b4;
          DAT_00d4b4 = sVar3 + 0xd;
          cVar10 = cVar10 + '\x01';
        }
        else {
          cVar10 = cVar10 + '\x02';
          sVar3 = DAT_00d4ae;
          sVar9 = DAT_00d4b4;
          DAT_00d4b4 = (*(ushort *)((uint3)(sVar3 + 2U & 0x3fff) + 0xf0000) >> 1) + sVar9 + 1;
          DAT_00d4ae = sVar3 + 0xcU;
          DAT_00d4b2 = *(undefined2 *)((uint3)(sVar3 + 0xcU & 0x3fff) + 0xf0000);
        }
      }
      if (bVar11) {
        uVar2 = v_ssc_job_flags;
        if ((uVar2 & 0x100) == 0) {
          nvm_eeprom_ewen();
          v_nvm_state = 4;
          DAT_00e3b9 = 1;
          uVar1 = DAT_00d4b4;
          DAT_00d4b6 = uVar1;
          uVar2 = v_fuel_tc_flags;
          if ((uVar2 & 0x1000) == 0) {
            nvm_lock_dispatch(0);
            uVar2 = v_fuel_tc_flags;
            v_fuel_tc_flags = uVar2 | 0x1000;
          }
        }
      }
      else {
        bVar6 = v_nvm_wr_q_cnt;
        if (bVar6 < 2) {
          v_nvm_wr_q_cnt = 0;
          v_nvm_state = 2;
          uVar2 = v_fuel_tc_flags;
          v_fuel_tc_flags = uVar2 & 0xbfff;
        }
        else {
          DAT_00e3b8 = 0;
          while( true ) {
            bVar6 = v_nvm_wr_q_cnt;
            bVar7 = DAT_00e3b8;
            if ((short)(bVar6 - 1) <= (short)(ushort)bVar7) break;
            bVar6 = DAT_00e3b8;
            bVar7 = DAT_00e3b8;
            (&DAT_00f5a0)[bVar7] = (&DAT_00f5a1)[bVar6];
            cVar10 = DAT_00e3b8;
            DAT_00e3b8 = cVar10 + '\x01';
          }
          cVar10 = v_nvm_wr_q_cnt;
          v_nvm_wr_q_cnt = cVar10 + -1;
        }
      }
      uVar2 = v_fuel_tc_flags;
      if ((uVar2 & 0x4000) != 0) {
        *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
        DAT_00f435 = DAT_00f435 + 1 & 0x1f;
        if (DAT_00f435 == v_sched_q3_head) {
          uVar2 = DAT_00fd96;
          DAT_00fd96 = uVar2 | 0x100;
          v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
        }
        DAT_00f7cc = 0x3c;
      }
    }
    break;
  case 4:
    uVar2 = v_ssc_job_flags;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = v_ssc_job_flags;
      if ((uVar2 & 1) == 0) {
        uVar1 = DAT_00d4b4;
        nvm_eeprom_read_word(uVar1);
        v_nvm_state = 5;
        DAT_00e3b9 = 1;
        sVar3 = DAT_00d4ae;
        DAT_00d4bc = (*(ushort *)((uint3)(sVar3 + 2U & 0x3fff) + 0xf0000) >> 1) + 1;
        uVar2 = v_fuel_tc_flags;
        v_fuel_tc_flags = uVar2 & 0xf7ff;
      }
      else {
        bVar6 = DAT_00e3b9;
        if (bVar6 < 5) {
          cVar10 = DAT_00e3b9;
          DAT_00e3b9 = cVar10 + '\x01';
          nvm_eeprom_ewen();
        }
        else {
          v_nvm_state = 2;
          uVar2 = v_fuel_tc_flags;
          if ((uVar2 & 0x1000) != 0) {
            nvm_lock_dispatch(1);
            uVar2 = v_fuel_tc_flags;
            v_fuel_tc_flags = uVar2 & 0xefff;
          }
          uVar2 = v_fuel_tc_flags;
          v_fuel_tc_flags = uVar2 & 0xbfff;
        }
      }
    }
    uVar2 = v_fuel_tc_flags;
    if ((uVar2 & 0x4000) != 0) {
      *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
      DAT_00f435 = DAT_00f435 + 1 & 0x1f;
      if (DAT_00f435 == v_sched_q3_head) {
        uVar2 = DAT_00fd96;
        DAT_00fd96 = uVar2 | 0x100;
        v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
      }
      DAT_00f7cc = 0x3c;
    }
    break;
  case 5:
    uVar2 = v_ssc_job_flags;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = v_ssc_job_flags;
      if (((uVar2 & 1) == 0) || (bVar6 = DAT_00e3b9, 4 < bVar6)) {
        uVar2 = DAT_00d4bc;
        if (uVar2 < 2) {
          sVar3 = DAT_00d4ae;
          DAT_00d4ac = *(undefined2 *)
                        ((uint3)(*(ushort *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000) & 0x3fff) +
                        0xf0000);
        }
        else {
          uVar2 = DAT_00d4b2;
          DAT_00d4ac = *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
        }
        sVar3 = DAT_00d4ac;
        sVar9 = DAT_00fb48;
        if ((sVar3 == sVar9) && (bVar6 = DAT_00e3b9, bVar6 < 5)) {
          sVar3 = DAT_00d4bc;
          DAT_00d4bc = sVar3 + -1;
          sVar3 = DAT_00d4bc;
          if (sVar3 == 0) {
            uVar2 = v_fuel_tc_flags;
            if ((uVar2 & 0x800) == 0) {
              uVar2 = DAT_00fd90;
              if (((uVar2 & 2) != 0) && (cVar10 = DAT_00e3bd, DAT_00f5a0 == cVar10)) {
                uVar2 = DAT_00fd90;
                DAT_00fd90 = uVar2 & 0xfffd;
                bVar6 = DAT_00e3bd;
                DAT_00d4ac = (ushort)(bVar6 >> 1);
                sVar3 = (ushort)(bVar6 >> 1) * 4;
                if (*(short *)((uint3)(sVar3 + 0x49d2U & 0x3fff) + 0xf0000) != 0 ||
                    *(short *)((uint3)(sVar3 + 0x49d4U & 0x3fff) + 0xf0000) != 0) {
                  sys_call_far_r4r5();
                }
              }
              bVar6 = v_nvm_wr_q_cnt;
              if (bVar6 < 2) {
                v_nvm_wr_q_cnt = 0;
                nvm_eeprom_ewds();
                v_nvm_state = 7;
              }
              else {
                DAT_00e3b8 = 0;
                while( true ) {
                  bVar6 = v_nvm_wr_q_cnt;
                  bVar7 = DAT_00e3b8;
                  if ((short)(bVar6 - 1) <= (short)(ushort)bVar7) break;
                  bVar6 = DAT_00e3b8;
                  bVar7 = DAT_00e3b8;
                  (&DAT_00f5a0)[bVar7] = (&DAT_00f5a1)[bVar6];
                  cVar10 = DAT_00e3b8;
                  DAT_00e3b8 = cVar10 + '\x01';
                }
                cVar10 = v_nvm_wr_q_cnt;
                v_nvm_wr_q_cnt = cVar10 + -1;
                v_nvm_state = 3;
              }
            }
            else {
              uVar2 = DAT_00d4ae;
              DAT_00d4b2 = *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
              uVar1 = DAT_00d4b6;
              DAT_00d4b4 = uVar1;
              nvm_eeprom_read_word(uVar1);
              DAT_00e3b9 = 1;
              sVar3 = DAT_00d4ae;
              DAT_00d4bc = (*(ushort *)((uint3)(sVar3 + 2U & 0x3fff) + 0xf0000) >> 1) + 1;
              uVar2 = v_fuel_tc_flags;
              v_fuel_tc_flags = uVar2 & 0xf7ff;
            }
          }
          else {
            sVar3 = DAT_00d4b2;
            DAT_00d4b2 = sVar3 + 2;
            sVar3 = DAT_00d4b4;
            DAT_00d4b4 = sVar3 + 1;
            uVar1 = DAT_00d4b4;
            nvm_eeprom_read_word(uVar1);
            DAT_00e3b9 = 1;
          }
        }
        else {
          uVar5 = DAT_00d4b4;
          uVar1 = DAT_00d4ac;
          nvm_eeprom_write_word(uVar5,uVar1);
          v_nvm_state = 6;
          DAT_00e3b9 = 1;
          uVar2 = v_fuel_tc_flags;
          v_fuel_tc_flags = uVar2 | 0x800;
          DAT_00f7cc = 2;
          uVar2 = DAT_00fd90;
          DAT_00fd90 = uVar2 | 4;
          uVar2 = v_fuel_tc_flags;
          v_fuel_tc_flags = uVar2 & 0xbfff;
        }
      }
      else {
        DAT_00e3b9 = bVar6 + 1;
        uVar1 = DAT_00d4b4;
        nvm_eeprom_read_word(uVar1);
      }
    }
    uVar2 = v_fuel_tc_flags;
    if ((uVar2 & 0x4000) != 0) {
      *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
      DAT_00f435 = DAT_00f435 + 1 & 0x1f;
      if (DAT_00f435 == v_sched_q3_head) {
        uVar2 = DAT_00fd96;
        DAT_00fd96 = uVar2 | 0x100;
        v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
      }
      DAT_00f7cc = 0x3c;
    }
    break;
  case 6:
    uVar2 = v_ssc_job_flags;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = v_ssc_job_flags;
      if (((uVar2 & 1) == 0) || (bVar6 = DAT_00e3b9, 4 < bVar6)) {
        sVar3 = DAT_00d4bc;
        DAT_00d4bc = sVar3 + -1;
        sVar3 = DAT_00d4bc;
        if ((sVar3 == 0) || (bVar6 = DAT_00e3b9, 4 < bVar6)) {
          uVar2 = v_fuel_tc_flags;
          if (((uVar2 & 0x800) == 0) || (bVar6 = DAT_00e3b9, 4 < bVar6)) {
            uVar2 = DAT_00fd90;
            if (((uVar2 & 2) != 0) && (cVar10 = DAT_00e3bd, DAT_00f5a0 == cVar10)) {
              uVar2 = DAT_00fd90;
              DAT_00fd90 = uVar2 & 0xfffd;
              bVar6 = DAT_00e3bd;
              DAT_00d4ac = (ushort)(bVar6 >> 1);
              sVar3 = (ushort)(bVar6 >> 1) * 4;
              if (*(short *)((uint3)(sVar3 + 0x49d2U & 0x3fff) + 0xf0000) != 0 ||
                  *(short *)((uint3)(sVar3 + 0x49d4U & 0x3fff) + 0xf0000) != 0) {
                sys_call_far_r4r5();
              }
            }
            bVar6 = v_nvm_wr_q_cnt;
            if (bVar6 < 2) {
              v_nvm_wr_q_cnt = 0;
              nvm_eeprom_ewds();
              v_nvm_state = 7;
            }
            else {
              DAT_00e3b8 = 0;
              while( true ) {
                bVar6 = v_nvm_wr_q_cnt;
                bVar7 = DAT_00e3b8;
                if ((short)(bVar6 - 1) <= (short)(ushort)bVar7) break;
                bVar6 = DAT_00e3b8;
                bVar7 = DAT_00e3b8;
                (&DAT_00f5a0)[bVar7] = (&DAT_00f5a1)[bVar6];
                cVar10 = DAT_00e3b8;
                DAT_00e3b8 = cVar10 + '\x01';
              }
              cVar10 = v_nvm_wr_q_cnt;
              v_nvm_wr_q_cnt = cVar10 + -1;
              v_nvm_state = 3;
            }
          }
          else {
            uVar2 = DAT_00d4ae;
            DAT_00d4b2 = *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
            uVar1 = DAT_00d4b6;
            DAT_00d4b4 = uVar1;
            nvm_eeprom_read_word(uVar1);
            v_nvm_state = 5;
            DAT_00e3b9 = 1;
            sVar3 = DAT_00d4ae;
            DAT_00d4bc = (*(ushort *)((uint3)(sVar3 + 2U & 0x3fff) + 0xf0000) >> 1) + 1;
            uVar2 = v_fuel_tc_flags;
            v_fuel_tc_flags = uVar2 & 0xf7ff;
          }
        }
        else {
          sVar3 = DAT_00d4b2;
          DAT_00d4b2 = sVar3 + 2;
          sVar3 = DAT_00d4b4;
          DAT_00d4b4 = sVar3 + 1;
          uVar1 = DAT_00d4b4;
          nvm_eeprom_read_word(uVar1);
          v_nvm_state = 5;
          DAT_00e3b9 = 1;
        }
        *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
        DAT_00f435 = DAT_00f435 + 1 & 0x1f;
        if (DAT_00f435 == v_sched_q3_head) {
          uVar2 = DAT_00fd96;
          DAT_00fd96 = uVar2 | 0x100;
          v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
        }
        DAT_00f7cc = 0x3c;
      }
      else {
        DAT_00e3b9 = bVar6 + 1;
        uVar2 = DAT_00d4bc;
        if (uVar2 < 2) {
          uVar1 = DAT_00d4b4;
          sVar3 = DAT_00d4ae;
          nvm_eeprom_write_word
                    (uVar1,*(undefined2 *)
                            ((uint3)(*(ushort *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000) & 0x3fff) +
                            0xf0000));
        }
        else {
          uVar1 = DAT_00d4b4;
          uVar2 = DAT_00d4b2;
          nvm_eeprom_write_word(uVar1,*(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0xf0000));
        }
        DAT_00f7cc = 2;
        uVar2 = DAT_00fd90;
        DAT_00fd90 = uVar2 | 4;
      }
    }
    else {
      DAT_00f7cc = 2;
      uVar2 = DAT_00fd90;
      DAT_00fd90 = uVar2 | 4;
    }
    break;
  case 7:
    uVar2 = v_ssc_job_flags;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = v_ssc_job_flags;
      if (((uVar2 & 1) == 0) || (bVar6 = DAT_00e3b9, 4 < bVar6)) {
        v_nvm_state = 2;
        uVar2 = v_fuel_tc_flags;
        if ((uVar2 & 0x1000) != 0) {
          nvm_lock_dispatch(1);
          uVar2 = v_fuel_tc_flags;
          v_fuel_tc_flags = uVar2 & 0xefff;
        }
        uVar2 = v_fuel_tc_flags;
        v_fuel_tc_flags = uVar2 & 0xbfff;
      }
      else {
        DAT_00e3b9 = bVar6 + 1;
        nvm_eeprom_ewds();
      }
    }
    uVar2 = v_fuel_tc_flags;
    if ((uVar2 & 0x4000) != 0) {
      *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
      DAT_00f435 = DAT_00f435 + 1 & 0x1f;
      if (DAT_00f435 == v_sched_q3_head) {
        uVar2 = DAT_00fd96;
        DAT_00fd96 = uVar2 | 0x100;
        v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
      }
      DAT_00f7cc = 0x3c;
    }
    break;
  case 8:
    sVar3 = DAT_00d4b0;
    if (((sVar3 == 0) || (sVar9 = DAT_00d4b8, sVar9 == 0)) ||
       (*(short *)((uint3)(sVar3 + 2U & 0x3fff) + 0xf0000) == 0)) {
      v_nvm_state = 2;
    }
    else {
      DAT_00d4b2 = sVar9;
      uVar1 = DAT_00d4ba;
      DAT_00d4b4 = uVar1;
      DAT_00e3bc = 2;
      DAT_00d4bc = (*(ushort *)((uint3)(sVar3 + 2U & 0x3fff) + 0xf0000) >> 1) + 1;
      uVar2 = v_fuel_tc_flags;
      v_fuel_tc_flags = uVar2 | 0x2000;
      uVar2 = v_ssc_job_flags;
      if ((uVar2 & 0x100) == 0) {
        nvm_eeprom_read_word(uVar1);
        v_nvm_state = 9;
        DAT_00e3b9 = 1;
      }
      *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
      DAT_00f435 = DAT_00f435 + 1 & 0x1f;
      if (DAT_00f435 == v_sched_q3_head) {
        uVar2 = DAT_00fd96;
        DAT_00fd96 = uVar2 | 0x100;
        v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
      }
      DAT_00f7cc = 0x3c;
    }
    break;
  case 9:
    uVar2 = v_ssc_job_flags;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = v_ssc_job_flags;
      if (((uVar2 & 1) == 0) || (bVar6 = DAT_00e3b9, 4 < bVar6)) {
        uVar2 = DAT_00d4bc;
        if (uVar2 < 2) {
          sVar3 = DAT_00d4b0;
          DAT_00d4ac = *(undefined2 *)
                        ((uint3)(*(ushort *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000) & 0x3fff) +
                        0xf0000);
        }
        else {
          uVar2 = DAT_00d4b2;
          DAT_00d4ac = *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
        }
        sVar3 = DAT_00d4ac;
        sVar9 = DAT_00fb48;
        if ((sVar3 == sVar9) && (bVar6 = DAT_00e3b9, bVar6 < 5)) {
          uVar2 = v_fuel_tc_flags;
          if ((uVar2 & 0x2000) == 0) {
            sVar3 = DAT_00d4bc;
            DAT_00d4bc = sVar3 + -1;
            sVar3 = DAT_00d4bc;
            if (sVar3 == 0) {
              sVar3 = DAT_00d4b0;
              sVar9 = DAT_00d4ba;
              DAT_00d4ba = (*(ushort *)((uint3)(sVar3 + 2U & 0x3fff) + 0xf0000) >> 1) + sVar9 + 1;
              uVar2 = sVar3 + 0xc;
              DAT_00d4b0 = uVar2;
              if ((uVar2 == 0) || (*(short *)((uint3)(uVar2 & 0x3fff) + 0xf0000) == 0)) {
                DAT_00d4b0 = 0x49ae;
                DAT_00d4ba = 0;
                DAT_00e3bb = 0;
              }
              else {
                cVar10 = DAT_00e3bb;
                DAT_00e3bb = cVar10 + '\x02';
              }
              uVar2 = DAT_00d4b0;
              uVar1 = *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
              DAT_00d4b8 = uVar1;
              DAT_00d4b2 = uVar1;
              uVar1 = DAT_00d4ba;
              DAT_00d4b4 = uVar1;
              DAT_00d4bc = (*(ushort *)((uint3)(uVar2 + 2 & 0x3fff) + 0xf0000) >> 1) + 1;
              uVar2 = v_fuel_tc_flags;
              v_fuel_tc_flags = uVar2 | 0x2000;
              cVar10 = DAT_00e3bc;
              DAT_00e3bc = cVar10 + -1;
              cVar10 = DAT_00e3bc;
              if (cVar10 == '\0') {
                v_nvm_state = 2;
                v_swtmr_1s = 0x3c;
                uVar2 = v_fuel_tc_flags;
                v_fuel_tc_flags = uVar2 & 0xbfff;
              }
              else {
                nvm_eeprom_read_word(uVar1);
                DAT_00e3b9 = 1;
              }
            }
            else {
              uVar2 = v_fuel_tc_flags;
              v_fuel_tc_flags = uVar2 | 0x2000;
              sVar3 = DAT_00d4b2;
              DAT_00d4b2 = sVar3 + 2;
              sVar3 = DAT_00d4b4;
              DAT_00d4b4 = sVar3 + -0xc;
              uVar1 = DAT_00d4b4;
              nvm_eeprom_read_word(uVar1);
              DAT_00e3b9 = 1;
            }
          }
          else {
            uVar2 = v_fuel_tc_flags;
            v_fuel_tc_flags = uVar2 & 0xdfff;
            sVar3 = DAT_00d4b4;
            DAT_00d4b4 = sVar3 + 0xd;
            uVar1 = DAT_00d4b4;
            nvm_eeprom_read_word(uVar1);
            DAT_00e3b9 = 1;
          }
        }
        else {
          uVar4 = DAT_00d4b0;
          uVar2 = *(ushort *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
          sVar9 = lib_crc16_arc_far(0,uVar2 & 0x3fff,
                                    *(undefined2 *)((uint3)((uVar2 >> 0xe) << 1) + 0xfe00),
                                    *(undefined2 *)((uint3)(uVar4 + 2 & 0x3fff) + 0xf0000));
          sVar3 = DAT_00d4b0;
          if (*(short *)((uint3)(*(ushort *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000) & 0x3fff) +
                        0xf0000) == sVar9) {
            uVar2 = v_fuel_tc_flags;
            if ((uVar2 & 0x2000) == 0) {
              cVar10 = DAT_00e3bb;
              nvm_eeprom_queue_write(cVar10 + '\x01');
            }
            else {
              uVar8 = DAT_00e3bb;
              nvm_eeprom_queue_write(uVar8);
            }
          }
          else {
            sys_srst();
          }
          uVar2 = v_fuel_tc_flags;
          v_fuel_tc_flags = uVar2 & 0xbfff;
        }
      }
      else {
        DAT_00e3b9 = bVar6 + 1;
        uVar1 = DAT_00d4b4;
        nvm_eeprom_read_word(uVar1);
      }
    }
    uVar2 = v_fuel_tc_flags;
    if ((uVar2 & 0x4000) != 0) {
      *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 2;
      DAT_00f435 = DAT_00f435 + 1 & 0x1f;
      if (DAT_00f435 == v_sched_q3_head) {
        uVar2 = DAT_00fd96;
        DAT_00fd96 = uVar2 | 0x100;
        v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
      }
      DAT_00f7cc = 0x3c;
    }
    break;
  default:
    v_nvm_state = 2;
  }
  return;
}


/* ---- disassembly ----
0e8e9e  mov [-r0],r9
0e8ea0  mov [-r0],r7
0e8ea2  mov [-r0],r6
0e8ea4  bclr 0xfd90.0x2
0e8ea6  mov 0xf7cc,0xff1c
0e8eaa  bset 0xfd8e.0xe
0e8eac  mov r4,0xd4aa
0e8eb0  sub r4,#0x3
0e8eb2  cmp r4,#0x6
0e8eb4  default: jmpa cc_UGT,0x0e967c
0e8eb8  shl r4,#0x1
0e8eba  add r4,#0x49da
0e8ebe  mov r4,[r4]
0e8ec0  switchD: jmpi cc_UC,[r4]
0e8ec2  caseD_3: movb RL4,0xe3b7
0e8ec6  cmpb RL4,#0x0
0e8ec8  jmpa cc_ULE,0x0e8ff2
0e8ecc  mov r4,#0x49ae
0e8ed0  mov 0xd4ae,r4
0e8ed4  mov r5,[r4]
0e8ed6  mov 0xd4b2,r5
0e8eda  mov 0xd4b4,0xff1c
0e8ede  movb RL6,#0x0
0e8ee0  bclr r9.0x0
0e8ee2  jmpr cc_UC,0x0e8f24
0e8ee4  LAB_0e8ee4: cmpb RL6,0xf5a0
0e8ee8  jmpr cc_EQ,0x0e8f22
0e8eea  addb RL6,#0x1
0e8eec  cmpb RL6,0xf5a0
0e8ef0  jmpr cc_EQ,0x0e8f18
0e8ef2  addb RL6,#0x1
0e8ef4  mov r4,0xd4ae
0e8ef8  mov r5,[r4+#0x2]
0e8efc  shr r5,#0x1
0e8efe  add r5,0xd4b4
0e8f02  add r5,#0x1
0e8f04  mov 0xd4b4,r5
0e8f08  add r4,#0xc
0e8f0c  mov 0xd4ae,r4
0e8f10  mov r2,[r4]
0e8f12  mov 0xd4b2,r2
0e8f16  jmpr cc_UC,0x0e8f24
0e8f18  LAB_0e8f18: bset r9.0x0
0e8f1a  mov r4,#0xd
0e8f1c  add 0xd4b4,r4
0e8f20  jmpr cc_UC,0x0e8f24
0e8f22  LAB_0e8f22: bset r9.0x0
0e8f24  LAB_0e8f24: mov r4,0xd4ae
0e8f28  cmp r4,#0x0
0e8f2a  jmpr cc_EQ,0x0e8f40
0e8f2c  mov r5,0xd4b2
0e8f30  cmp r5,#0x0
0e8f32  jmpr cc_EQ,0x0e8f40
0e8f34  jb r9.0x0,0x0e8f40
0e8f38  mov r2,[r4+#0x2]
0e8f3c  cmp r2,#0x0
0e8f3e  jmpr cc_UGT,0x0e8ee4
0e8f40  LAB_0e8f40: jnb r9.0x0,0x0e8f6e
0e8f44  jb 0xfdbc.0x8,0x0e8fb0
0e8f48  calls 0x0e619e
0e8f4c  mov r4,#0x4
0e8f4e  mov 0xd4aa,r4
0e8f52  movb RL4,#0x1
0e8f54  movb 0xe3b9,RL4
0e8f58  mov r4,0xd4b4
0e8f5c  mov 0xd4b6,r4
0e8f60  jb 0xfd8e.0xc,0x0e8fb0
0e8f64  mov r12,#0x0
0e8f66  calls 0x0e82f0
0e8f6a  bset 0xfd8e.0xc
0e8f6c  jmpr cc_UC,0x0e8fb0
0e8f6e  LAB_0e8f6e: movb RL4,0xe3b7
0e8f72  cmpb RL4,#0x2
0e8f74  jmpr cc_NC,0x0e8f84
0e8f76  movb 0xe3b7,0xff1c
0e8f7a  mov r4,#0x2
0e8f7c  mov 0xd4aa,r4
0e8f80  bclr 0xfd8e.0xe
0e8f82  jmpr cc_UC,0x0e8fb0
0e8f84  LAB_0e8f84: movb 0xe3b8,0xff1c
0e8f88  jmpr cc_UC,0x0e8f9e
0e8f8a  LAB_0e8f8a: movbz r4,0xe3b8
0e8f8e  movb RL5,[r4+#0xf5a1]
0e8f92  movbz r4,0xe3b8
0e8f96  movb [r4+#0xf5a0],RL5
0e8f9a  subb 0xe3b8,0xff1e
0e8f9e  LAB_0e8f9e: movbz r4,0xe3b7
0e8fa2  sub r4,#0x1
0e8fa4  movbz r5,0xe3b8
0e8fa8  cmp r5,r4
0e8faa  jmpr cc_SLT,0x0e8f8a
0e8fac  addb 0xe3b7,0xff1e
0e8fb0  LAB_0e8fb0: jb 0xfd8e.0xe,0x0e8fb8
0e8fb4  jmpa cc_UC,0x0e9682
0e8fb8  LAB_0e8fb8: movb RL4,#0x2
0e8fba  movbz r5,0xf435
0e8fbe  movb [r5+#0xf4d6],RL4
0e8fc2  movb RL4,0xf435
0e8fc6  addb RL4,#0x1
0e8fc8  andb RL4,#0x1f
0e8fcc  movb 0xf435,RL4
0e8fd0  cmpb RL4,0xf434
0e8fd4  jmpr cc_NE,0x0e8fe6
0e8fd6  bset 0xfd96.0x8
0e8fd8  movb RL5,0xf434
0e8fdc  addb RL5,#0x1
0e8fde  andb RL5,#0x1f
0e8fe2  movb 0xf434,RL5
0e8fe6  LAB_0e8fe6: mov r4,#0x3c
0e8fea  mov 0xf7cc,r4
0e8fee  jmpa cc_UC,0x0e9682
0e8ff2  LAB_0e8ff2: mov r4,#0x2
0e8ff4  mov 0xd4aa,r4
0e8ff8  jmpa cc_UC,0x0e9682
0e8ffc  caseD_4: jb 0xfdbc.0x8,0x0e9052
0e9000  jnb 0xfdbc.0x0,0x0e902c
0e9004  movb RL4,0xe3b9
0e9008  cmpb RL4,#0x5
0e900a  jmpr cc_C,0x0e9022
0e900c  mov r4,#0x2
0e900e  mov 0xd4aa,r4
0e9012  jnb 0xfd8e.0xc,0x0e901e
0e9016  mov r12,#0x1
0e9018  calls 0x0e82f0
0e901c  bclr 0xfd8e.0xc
0e901e  LAB_0e901e: bclr 0xfd8e.0xe
0e9020  jmpr cc_UC,0x0e9052
0e9022  LAB_0e9022: subb 0xe3b9,0xff1e
0e9026  calls 0x0e619e
0e902a  jmpr cc_UC,0x0e9052
0e902c  LAB_0e902c: mov r12,0xd4b4
0e9030  calls 0x0e6110
0e9034  mov r4,#0x5
0e9036  mov 0xd4aa,r4
0e903a  movb RL4,#0x1
0e903c  movb 0xe3b9,RL4
0e9040  mov r4,0xd4ae
0e9044  mov r5,[r4+#0x2]
0e9048  shr r5,#0x1
0e904a  add r5,#0x1
0e904c  mov 0xd4bc,r5
0e9050  bclr 0xfd8e.0xb
0e9052  LAB_0e9052: jb 0xfd8e.0xe,0x0e905a
0e9056  jmpa cc_UC,0x0e9682
0e905a  LAB_0e905a: movb RL4,#0x2
0e905c  movbz r5,0xf435
0e9060  movb [r5+#0xf4d6],RL4
0e9064  movb RL4,0xf435
0e9068  addb RL4,#0x1
0e906a  andb RL4,#0x1f
0e906e  movb 0xf435,RL4
0e9072  cmpb RL4,0xf434
0e9076  jmpr cc_NE,0x0e9088
0e9078  bset 0xfd96.0x8
0e907a  movb RL5,0xf434
0e907e  addb RL5,#0x1
0e9080  andb RL5,#0x1f
0e9084  movb 0xf434,RL5
0e9088  LAB_0e9088: mov r4,#0x3c
0e908c  mov 0xf7cc,r4
0e9090  jmpa cc_UC,0x0e9682
0e9094  caseD_5: jnb 0xfdbc.0x8,0x0e909c
0e9098  jmpa cc_UC,0x0e91f2
0e909c  LAB_0e909c: jnb 0xfdbc.0x0,0x0e90ba
0e90a0  movb RL4,0xe3b9
0e90a4  cmpb RL4,#0x5
0e90a6  jmpr cc_NC,0x0e90ba
0e90a8  addb RL4,#0x1
0e90aa  movb 0xe3b9,RL4
0e90ae  mov r12,0xd4b4
0e90b2  calls 0x0e6110
0e90b6  jmpa cc_UC,0x0e91f2
0e90ba  LAB_0e90ba: mov r4,0xd4bc
0e90be  cmp r4,#0x1
0e90c0  jmpr cc_ULE,0x0e90cc
0e90c2  mov r5,0xd4b2
0e90c6  mov 0xd4ac,[r5]
0e90ca  jmpr cc_UC,0x0e90d8
0e90cc  LAB_0e90cc: mov r4,0xd4ae
0e90d0  mov r5,[r4+#0x4]
0e90d4  mov 0xd4ac,[r5]
0e90d8  LAB_0e90d8: mov r4,0xd4ac
0e90dc  cmp r4,0xfb48
0e90e0  jmpa cc_NE,0x0e91ce
0e90e4  movb RL4,0xe3b9
0e90e8  cmpb RL4,#0x5
0e90ea  jmpa cc_NC,0x0e91ce
0e90ee  add 0xd4bc,0xff1e
0e90f2  mov r4,0xd4bc
0e90f6  cmp r4,#0x0
0e90f8  jmpr cc_ULE,0x0e9114
0e90fa  mov r5,#0x2
0e90fc  add 0xd4b2,r5
0e9100  sub 0xd4b4,0xff1e
0e9104  mov r12,0xd4b4
0e9108  calls 0x0e6110
0e910c  movb RL4,#0x1
0e910e  movb 0xe3b9,RL4
0e9112  jmpr cc_UC,0x0e91f2
0e9114  LAB_0e9114: jnb 0xfd8e.0xb,0x0e914a
0e9118  mov r4,0xd4ae
0e911c  mov r5,[r4]
0e911e  mov 0xd4b2,r5
0e9122  mov r2,0xd4b6
0e9126  mov 0xd4b4,r2
0e912a  mov r12,r2
0e912c  calls 0x0e6110
0e9130  movb RL4,#0x1
0e9132  movb 0xe3b9,RL4
0e9136  mov r4,0xd4ae
0e913a  mov r5,[r4+#0x2]
0e913e  shr r5,#0x1
0e9140  add r5,#0x1
0e9142  mov 0xd4bc,r5
0e9146  bclr 0xfd8e.0xb
0e9148  jmpr cc_UC,0x0e91f2
0e914a  LAB_0e914a: jnb 0xfd90.0x1,0x0e9182
0e914e  movb RL4,0xf5a0
0e9152  cmpb RL4,0xe3bd
0e9156  jmpr cc_NE,0x0e9182
0e9158  bclr 0xfd90.0x1
0e915a  movbz r4,0xe3bd
0e915e  shr r4,#0x1
0e9160  mov 0xd4ac,r4
0e9164  mov r7,#0x49d2
0e9168  shl r4,#0x2
0e916a  add r7,r4
0e916c  mov r4,[r7]
0e916e  mov r5,[r7+#0x2]
0e9172  mov r2,r4
0e9174  or r2,r5
0e9176  jmpr cc_EQ,0x0e9182
0e9178  mov r4,[r7]
0e917a  mov r5,[r7+#0x2]
0e917e  calls 0x0df536
0e9182  LAB_0e9182: movb RL4,0xe3b7
0e9186  cmpb RL4,#0x2
0e9188  jmpr cc_NC,0x0e919a
0e918a  movb 0xe3b7,0xff1c
0e918e  calls 0x0e61ba
0e9192  mov r4,#0x7
0e9194  mov 0xd4aa,r4
0e9198  jmpr cc_UC,0x0e91f2
0e919a  LAB_0e919a: movb 0xe3b8,0xff1c
0e919e  jmpr cc_UC,0x0e91b4
0e91a0  LAB_0e91a0: movbz r4,0xe3b8
0e91a4  movb RL5,[r4+#0xf5a1]
0e91a8  movbz r4,0xe3b8
0e91ac  movb [r4+#0xf5a0],RL5
0e91b0  subb 0xe3b8,0xff1e
0e91b4  LAB_0e91b4: movbz r4,0xe3b7
0e91b8  sub r4,#0x1
0e91ba  movbz r5,0xe3b8
0e91be  cmp r5,r4
0e91c0  jmpr cc_SLT,0x0e91a0
0e91c2  addb 0xe3b7,0xff1e
0e91c6  mov r4,#0x3
0e91c8  mov 0xd4aa,r4
0e91cc  jmpr cc_UC,0x0e91f2
0e91ce  LAB_0e91ce: mov r12,0xd4b4
0e91d2  mov r13,0xd4ac
0e91d6  calls 0x0e60e6
0e91da  mov r4,#0x6
0e91dc  mov 0xd4aa,r4
0e91e0  movb RL4,#0x1
0e91e2  movb 0xe3b9,RL4
0e91e6  bset 0xfd8e.0xb
0e91e8  mov r4,#0x2
0e91ea  mov 0xf7cc,r4
0e91ee  bset 0xfd90.0x2
0e91f0  bclr 0xfd8e.0xe
0e91f2  LAB_0e91f2: jb 0xfd8e.0xe,0x0e91fa
0e91f6  jmpa cc_UC,0x0e9682
0e91fa  LAB_0e91fa: movb RL4,#0x2
0e91fc  movbz r5,0xf435
0e9200  movb [r5+#0xf4d6],RL4
0e9204  movb RL4,0xf435
0e9208  addb RL4,#0x1
0e920a  andb RL4,#0x1f
0e920e  movb 0xf435,RL4
0e9212  cmpb RL4,0xf434
0e9216  jmpr cc_NE,0x0e9228
0e9218  bset 0xfd96.0x8
0e921a  movb RL5,0xf434
0e921e  addb RL5,#0x1
0e9220  andb RL5,#0x1f
0e9224  movb 0xf434,RL5
0e9228  LAB_0e9228: mov r4,#0x3c
0e922c  mov 0xf7cc,r4
0e9230  jmpa cc_UC,0x0e9682
0e9234  caseD_6: jnb 0xfdbc.0x8,0x0e9244
0e9238  mov r4,#0x2
0e923a  mov 0xf7cc,r4
0e923e  bset 0xfd90.0x2
0e9240  jmpa cc_UC,0x0e9682
0e9244  LAB_0e9244: jnb 0xfdbc.0x0,0x0e928c
0e9248  movb RL4,0xe3b9
0e924c  cmpb RL4,#0x5
0e924e  jmpr cc_NC,0x0e928c
0e9250  addb RL4,#0x1
0e9252  movb 0xe3b9,RL4
0e9256  mov r4,0xd4bc
0e925a  cmp r4,#0x1
0e925c  jmpr cc_ULE,0x0e926e
0e925e  mov r12,0xd4b4
0e9262  mov r5,0xd4b2
0e9266  mov r13,[r5]
0e9268  calls 0x0e60e6
0e926c  jmpr cc_UC,0x0e9280
0e926e  LAB_0e926e: mov r12,0xd4b4
0e9272  mov r4,0xd4ae
0e9276  mov r5,[r4+#0x4]
0e927a  mov r13,[r5]
0e927c  calls 0x0e60e6
0e9280  LAB_0e9280: mov r4,#0x2
0e9282  mov 0xf7cc,r4
0e9286  bset 0xfd90.0x2
0e9288  jmpa cc_UC,0x0e9682
0e928c  LAB_0e928c: add 0xd4bc,0xff1e
0e9290  mov r4,0xd4bc
0e9294  cmp r4,#0x0
0e9296  jmpr cc_ULE,0x0e92c0
0e9298  movb RL4,0xe3b9
0e929c  cmpb RL4,#0x5
0e929e  jmpr cc_NC,0x0e92c0
0e92a0  mov r4,#0x2
0e92a2  add 0xd4b2,r4
0e92a6  sub 0xd4b4,0xff1e
0e92aa  mov r12,0xd4b4
0e92ae  calls 0x0e6110
0e92b2  mov r4,#0x5
0e92b4  mov 0xd4aa,r4
0e92b8  movb RL4,#0x1
0e92ba  movb 0xe3b9,RL4
0e92be  jmpr cc_UC,0x0e9386
0e92c0  LAB_0e92c0: jnb 0xfd8e.0xb,0x0e9304
0e92c4  movb RL4,0xe3b9
0e92c8  cmpb RL4,#0x5
0e92ca  jmpr cc_NC,0x0e9304
0e92cc  mov r4,0xd4ae
0e92d0  mov r5,[r4]
0e92d2  mov 0xd4b2,r5
0e92d6  mov r2,0xd4b6
0e92da  mov 0xd4b4,r2
0e92de  mov r12,r2
0e92e0  calls 0x0e6110
0e92e4  mov r4,#0x5
0e92e6  mov 0xd4aa,r4
0e92ea  movb RL4,#0x1
0e92ec  movb 0xe3b9,RL4
0e92f0  mov r4,0xd4ae
0e92f4  mov r5,[r4+#0x2]
0e92f8  shr r5,#0x1
0e92fa  add r5,#0x1
0e92fc  mov 0xd4bc,r5
0e9300  bclr 0xfd8e.0xb
0e9302  jmpr cc_UC,0x0e9386
0e9304  LAB_0e9304: jnb 0xfd90.0x1,0x0e933c
0e9308  movb RL4,0xf5a0
0e930c  cmpb RL4,0xe3bd
0e9310  jmpr cc_NE,0x0e933c
0e9312  bclr 0xfd90.0x1
0e9314  movbz r4,0xe3bd
0e9318  shr r4,#0x1
0e931a  mov 0xd4ac,r4
0e931e  mov r7,#0x49d2
0e9322  shl r4,#0x2
0e9324  add r7,r4
0e9326  mov r4,[r7]
0e9328  mov r5,[r7+#0x2]
0e932c  mov r2,r4
0e932e  or r2,r5
0e9330  jmpr cc_EQ,0x0e933c
0e9332  mov r4,[r7]
0e9334  mov r5,[r7+#0x2]
0e9338  calls 0x0df536
0e933c  LAB_0e933c: movb RL4,0xe3b7
0e9340  cmpb RL4,#0x2
0e9342  jmpr cc_NC,0x0e9354
0e9344  movb 0xe3b7,0xff1c
0e9348  calls 0x0e61ba
0e934c  mov r4,#0x7
0e934e  mov 0xd4aa,r4
0e9352  jmpr cc_UC,0x0e9386
0e9354  LAB_0e9354: movb 0xe3b8,0xff1c
0e9358  jmpr cc_UC,0x0e936e
0e935a  LAB_0e935a: movbz r4,0xe3b8
0e935e  movb RL5,[r4+#0xf5a1]
0e9362  movbz r4,0xe3b8
0e9366  movb [r4+#0xf5a0],RL5
0e936a  subb 0xe3b8,0xff1e
0e936e  LAB_0e936e: movbz r4,0xe3b7
0e9372  sub r4,#0x1
0e9374  movbz r5,0xe3b8
0e9378  cmp r5,r4
0e937a  jmpr cc_SLT,0x0e935a
0e937c  addb 0xe3b7,0xff1e
0e9380  mov r4,#0x3
0e9382  mov 0xd4aa,r4
0e9386  LAB_0e9386: movb RL4,#0x2
0e9388  movbz r5,0xf435
0e938c  movb [r5+#0xf4d6],RL4
0e9390  movb RL4,0xf435
0e9394  addb RL4,#0x1
0e9396  andb RL4,#0x1f
0e939a  movb 0xf435,RL4
0e939e  cmpb RL4,0xf434
0e93a2  jmpr cc_NE,0x0e93b4
0e93a4  bset 0xfd96.0x8
0e93a6  movb RL5,0xf434
0e93aa  addb RL5,#0x1
0e93ac  andb RL5,#0x1f
0e93b0  movb 0xf434,RL5
0e93b4  LAB_0e93b4: mov r4,#0x3c
0e93b8  mov 0xf7cc,r4
0e93bc  jmpa cc_UC,0x0e9682
0e93c0  caseD_7: jb 0xfdbc.0x8,0x0e93f0
0e93c4  jnb 0xfdbc.0x0,0x0e93dc
0e93c8  movb RL4,0xe3b9
0e93cc  cmpb RL4,#0x5
0e93ce  jmpr cc_NC,0x0e93dc
0e93d0  addb RL4,#0x1
0e93d2  movb 0xe3b9,RL4
0e93d6  calls 0x0e61ba
0e93da  jmpr cc_UC,0x0e93f0
0e93dc  LAB_0e93dc: mov r4,#0x2
0e93de  mov 0xd4aa,r4
0e93e2  jnb 0xfd8e.0xc,0x0e93ee
0e93e6  mov r12,#0x1
0e93e8  calls 0x0e82f0
0e93ec  bclr 0xfd8e.0xc
0e93ee  LAB_0e93ee: bclr 0xfd8e.0xe
0e93f0  LAB_0e93f0: jb 0xfd8e.0xe,0x0e93f8
0e93f4  jmpa cc_UC,0x0e9682
0e93f8  LAB_0e93f8: movb RL4,#0x2
0e93fa  movbz r5,0xf435
0e93fe  movb [r5+#0xf4d6],RL4
0e9402  movb RL4,0xf435
0e9406  addb RL4,#0x1
0e9408  andb RL4,#0x1f
0e940c  movb 0xf435,RL4
0e9410  cmpb RL4,0xf434
0e9414  jmpr cc_NE,0x0e9426
0e9416  bset 0xfd96.0x8
0e9418  movb RL5,0xf434
0e941c  addb RL5,#0x1
0e941e  andb RL5,#0x1f
0e9422  movb 0xf434,RL5
0e9426  LAB_0e9426: mov r4,#0x3c
0e942a  mov 0xf7cc,r4
0e942e  jmpa cc_UC,0x0e9682
0e9432  caseD_8: mov r4,0xd4b0
0e9436  cmp r4,#0x0
0e9438  jmpr cc_EQ,0x0e94ba
0e943a  mov r5,0xd4b8
0e943e  cmp r5,#0x0
0e9440  jmpr cc_EQ,0x0e94ba
0e9442  mov r7,r4
0e9444  add r7,#0x2
0e9446  mov r2,[r7]
0e9448  cmp r2,#0x0
0e944a  jmpr cc_ULE,0x0e94ba
0e944c  mov 0xd4b2,r5
0e9450  mov r2,0xd4ba
0e9454  mov 0xd4b4,r2
0e9458  movb RL4,#0x2
0e945a  movb 0xe3bc,RL4
0e945e  mov r4,[r7]
0e9460  shr r4,#0x1
0e9462  add r4,#0x1
0e9464  mov 0xd4bc,r4
0e9468  bset 0xfd8e.0xd
0e946a  jb 0xfdbc.0x8,0x0e9480
0e946e  mov r12,r2
0e9470  calls 0x0e6110
0e9474  mov r4,#0x9
0e9476  mov 0xd4aa,r4
0e947a  movb RL4,#0x1
0e947c  movb 0xe3b9,RL4
0e9480  LAB_0e9480: movb RL4,#0x2
0e9482  movbz r5,0xf435
0e9486  movb [r5+#0xf4d6],RL4
0e948a  movb RL4,0xf435
0e948e  addb RL4,#0x1
0e9490  andb RL4,#0x1f
0e9494  movb 0xf435,RL4
0e9498  cmpb RL4,0xf434
0e949c  jmpr cc_NE,0x0e94ae
0e949e  bset 0xfd96.0x8
0e94a0  movb RL5,0xf434
0e94a4  addb RL5,#0x1
0e94a6  andb RL5,#0x1f
0e94aa  movb 0xf434,RL5
0e94ae  LAB_0e94ae: mov r4,#0x3c
0e94b2  mov 0xf7cc,r4
0e94b6  jmpa cc_UC,0x0e9682
0e94ba  LAB_0e94ba: mov r4,#0x2
0e94bc  mov 0xd4aa,r4
0e94c0  jmpa cc_UC,0x0e9682
0e94c4  caseD_9: jnb 0xfdbc.0x8,0x0e94cc
0e94c8  jmpa cc_UC,0x0e9640
0e94cc  LAB_0e94cc: jnb 0xfdbc.0x0,0x0e94ea
0e94d0  movb RL4,0xe3b9
0e94d4  cmpb RL4,#0x5
0e94d6  jmpr cc_NC,0x0e94ea
0e94d8  addb RL4,#0x1
0e94da  movb 0xe3b9,RL4
0e94de  mov r12,0xd4b4
0e94e2  calls 0x0e6110
0e94e6  jmpa cc_UC,0x0e9640
0e94ea  LAB_0e94ea: mov r4,0xd4bc
0e94ee  cmp r4,#0x1
0e94f0  jmpr cc_ULE,0x0e94fc
0e94f2  mov r5,0xd4b2
0e94f6  mov 0xd4ac,[r5]
0e94fa  jmpr cc_UC,0x0e9508
0e94fc  LAB_0e94fc: mov r4,0xd4b0
0e9500  mov r5,[r4+#0x4]
0e9504  mov 0xd4ac,[r5]
0e9508  LAB_0e9508: mov r4,0xd4ac
0e950c  cmp r4,0xfb48
0e9510  jmpr cc_NE,0x0e95f0
0e9512  movb RL4,0xe3b9
0e9516  cmpb RL4,#0x5
0e9518  jmpr cc_NC,0x0e95f0
0e951a  jnb 0xfd8e.0xd,0x0e9538
0e951e  bclr 0xfd8e.0xd
0e9520  mov r4,#0xd
0e9522  add 0xd4b4,r4
0e9526  mov r12,0xd4b4
0e952a  calls 0x0e6110
0e952e  movb RL4,#0x1
0e9530  movb 0xe3b9,RL4
0e9534  jmpa cc_UC,0x0e9640
0e9538  LAB_0e9538: add 0xd4bc,0xff1e
0e953c  mov r4,0xd4bc
0e9540  cmp r4,#0x0
0e9542  jmpr cc_ULE,0x0e9562
0e9544  bset 0xfd8e.0xd
0e9546  mov r5,#0x2
0e9548  add 0xd4b2,r5
0e954c  mov r2,#0xc
0e954e  sub 0xd4b4,r2
0e9552  mov r12,0xd4b4
0e9556  calls 0x0e6110
0e955a  movb RL4,#0x1
0e955c  movb 0xe3b9,RL4
0e9560  jmpr cc_UC,0x0e9640
0e9562  LAB_0e9562: mov r4,0xd4b0
0e9566  mov r5,[r4+#0x2]
0e956a  shr r5,#0x1
0e956c  add r5,0xd4ba
0e9570  add r5,#0x1
0e9572  mov 0xd4ba,r5
0e9576  add r4,#0xc
0e957a  mov 0xd4b0,r4
0e957e  cmp r4,#0x0
0e9580  jmpr cc_EQ,0x0e9590
0e9582  mov r2,[r4]
0e9584  cmp r2,#0x0
0e9586  jmpr cc_EQ,0x0e9590
0e9588  movb RL4,#0x2
0e958a  addb 0xe3bb,RL4
0e958e  jmpr cc_UC,0x0e95a0
0e9590  LAB_0e9590: mov r4,#0x49ae
0e9594  mov 0xd4b0,r4
0e9598  mov 0xd4ba,0xff1c
0e959c  movb 0xe3bb,0xff1c
0e95a0  LAB_0e95a0: mov r4,0xd4b0
0e95a4  mov r5,[r4]
0e95a6  mov 0xd4b8,r5
0e95aa  mov 0xd4b2,r5
0e95ae  mov r2,0xd4ba
0e95b2  mov 0xd4b4,r2
0e95b6  mov r3,[r4+#0x2]
0e95ba  shr r3,#0x1
0e95bc  add r3,#0x1
0e95be  mov 0xd4bc,r3
0e95c2  bset 0xfd8e.0xd
0e95c4  addb 0xe3bc,0xff1e
0e95c8  movb RL4,0xe3bc
0e95cc  cmpb RL4,#0x0
0e95ce  jmpr cc_ULE,0x0e95de
0e95d0  mov r12,r2
0e95d2  calls 0x0e6110
0e95d6  movb RL4,#0x1
0e95d8  movb 0xe3b9,RL4
0e95dc  jmpr cc_UC,0x0e9640
0e95de  LAB_0e95de: mov r4,#0x2
0e95e0  mov 0xd4aa,r4
0e95e4  mov r5,#0x3c
0e95e8  mov 0xf82c,r5
0e95ec  bclr 0xfd8e.0xe
0e95ee  jmpr cc_UC,0x0e9640
0e95f0  LAB_0e95f0: mov r12,#0x0
0e95f2  mov r4,0xd4b0
0e95f6  mov r5,[r4]
0e95f8  mov r13,r5
0e95fa  mov r14,r13
0e95fc  shr r14,#0xe
0e95fe  shl r14,#0x1
0e9600  mov r14,[r14+#0xfe00]
0e9604  and r13,#0x3fff
0e9608  mov r15,[r4+#0x2]
0e960c  calls 0x0dee80
0e9610  mov r5,0xd4b0
0e9614  mov r2,[r5+#0x4]
0e9618  mov r3,[r2]
0e961a  cmp r3,r4
0e961c  jmpr cc_NE,0x0e963a
0e961e  jnb 0xfd8e.0xd,0x0e962c
0e9622  movbz r12,0xe3bb
0e9626  calls 0x0e8e36
0e962a  jmpr cc_UC,0x0e963e
0e962c  LAB_0e962c: movb RL4,0xe3bb
0e9630  addb RL4,#0x1
0e9632  movbz r12,RL4
0e9634  calls 0x0e8e36
0e9638  jmpr cc_UC,0x0e963e
0e963a  LAB_0e963a: calls 0x09adcc
0e963e  LAB_0e963e: bclr 0xfd8e.0xe
0e9640  LAB_0e9640: jnb 0xfd8e.0xe,0x0e9682
0e9644  movb RL4,#0x2
0e9646  movbz r5,0xf435
0e964a  movb [r5+#0xf4d6],RL4
0e964e  movb RL4,0xf435
0e9652  addb RL4,#0x1
0e9654  andb RL4,#0x1f
0e9658  movb 0xf435,RL4
0e965c  cmpb RL4,0xf434
0e9660  jmpr cc_NE,0x0e9672
0e9662  bset 0xfd96.0x8
0e9664  movb RL5,0xf434
0e9668  addb RL5,#0x1
0e966a  andb RL5,#0x1f
0e966e  movb 0xf434,RL5
0e9672  LAB_0e9672: mov r4,#0x3c
0e9676  mov 0xf7cc,r4
0e967a  jmpr cc_UC,0x0e9682
0e967c  LAB_0e967c: mov r4,#0x2
0e967e  mov 0xd4aa,r4
0e9682  LAB_0e9682: mov r6,[r0+]
0e9684  mov r7,[r0+]
0e9686  mov r9,[r0+]
0e9688  rets
*/
