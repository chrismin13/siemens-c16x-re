// ccp_cro_handler @ 0a8ca8  (2874 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* task 0x65: CAN Calibration Protocol 2.1 command processor (CRO at 0xF9D0.., DLC 0xF9D8; CRM at
   0xF9DA..: FF err ctr). Station address 1. CONNECT 01, SET_MTA 02, DNLOAD 03, UPLOAD 04, TEST 05,
   START_STOP 06, DISCONNECT 07, START_STOP_ALL 08, GET_ACTIVE_CAL_PAGE 09, SET_S_STATUS 0C,
   GET_S_STATUS 0D, BUILD_CHKSUM 0E (CRC-16 table 0x90680), SHORT_UP 0F, SELECT_CAL_PAGE 11,
   GET_SEED 12, UNLOCK 13, GET_DAQ_SIZE 14, SET_DAQ_PTR 15, WRITE_DAQ 16, EXCHANGE_ID 17,
   GET_CCP_VERSION 1B (2.1), DNLOAD_6 23; 10/18/19/20-22 -> err 0x36 */

void ccp_cro_handler(void)

{
  bool bVar1;
  ushort uVar2;
  uint3 uVar3;
  uint3 uVar4;
  byte bVar5;
  byte bVar6;
  undefined2 uVar7;
  short sVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  undefined2 local_8;
  
  uVar9 = 0;
  do {
    (&DAT_00f9dd)[uVar9] = 0x55;
    bVar6 = DAT_00f9d2;
    uVar9 = uVar9 + 1;
  } while (uVar9 < 5);
  DAT_00f9e2 = '\0';
  DAT_00f9db = '\0';
  if (v_ccp_connected == '\0') {
    if (v_ccp_cro == '\x01') {
      _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
      if ((3 < DAT_00f9d8) &&
         (_v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed), CONCAT11(DAT_00f9d3,DAT_00f9d2) == 1)) {
        DAT_00f9e2 = '\x03';
        v_ccp_connected = '\x01';
        _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
      }
      goto LAB_0a978a;
    }
    _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
    if (v_ccp_cro != '\x05') goto LAB_0a978a;
joined_r0x0a8d0a:
    _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
    if ((DAT_00f9d8 < 4) ||
       (_v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed), CONCAT11(DAT_00f9d3,DAT_00f9d2) != 1))
    goto LAB_0a978a;
    goto LAB_0a95cc;
  }
  _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
  if (v_ccp_connected != '\x01') goto LAB_0a978a;
  switch(v_ccp_cro) {
  case '\x01':
    _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
    if (DAT_00f9d8 < 4) goto LAB_0a978a;
    if (CONCAT11(DAT_00f9d3,DAT_00f9d2) != 1) {
      v_ccp_connected = '\0';
      _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
      goto LAB_0a978a;
    }
    goto LAB_0a95cc;
  case '\x02':
    if (DAT_00f9d8 < 8) break;
    if ((1 < DAT_00f9d2) || (DAT_00f9d3 != 0)) goto LAB_0a95e2;
    local_c = CONCAT11(DAT_00f9d7,DAT_00f9d6);
    local_e = CONCAT11(DAT_00f9d5,DAT_00f9d4);
    if (DAT_00f9d2 == 0) {
      v_ccp_mta0 = local_e;
      DAT_00cf58 = local_c;
    }
    else if (DAT_00f9d2 == 1) {
      v_ccp_mta1 = local_e;
      DAT_00cf5c = local_c;
    }
    goto LAB_0a95cc;
  case '\x03':
    if (DAT_00f9d2 + 2 <= (ushort)DAT_00f9d8) {
      uVar9 = (ushort)DAT_00f9d2;
      if ((uVar9 != 0) &&
         (bVar5 = ccp_mem_access_check(v_ccp_mta0,DAT_00cf58,uVar9,1),
         (bVar5 & v_ccp_res_unlocked) == 0)) goto LAB_0a976e;
      if (uVar9 != 0) {
        if (((v_ccp_mta0 & 1) == 0) && ((bVar6 & 1) == 0)) {
          if (uVar9 == 4) {
            local_8 = CONCAT11(DAT_00f9d6,DAT_00f9d5);
            local_a = CONCAT11(DAT_00f9d4,DAT_00f9d3);
            ccp_write_long(v_ccp_mta0,DAT_00cf58,local_a,local_8);
            bVar1 = 0xfffb < v_ccp_mta0;
            v_ccp_mta0 = v_ccp_mta0 + 4;
            DAT_00cf58 = DAT_00cf58 + bVar1;
          }
          else {
            uVar10 = 1;
            if (uVar9 != 0) {
              do {
                local_a = CONCAT11((&DAT_00f9d3)[uVar10],(&DAT_00f9d2)[uVar10]);
                *(ushort *)((uint3)v_ccp_mta0 + (uint3)DAT_00cf58 * 0x10000) = local_a;
                bVar1 = 0xfffd < v_ccp_mta0;
                v_ccp_mta0 = v_ccp_mta0 + 2;
                DAT_00cf58 = DAT_00cf58 + bVar1;
                uVar10 = uVar10 + 2;
              } while (uVar10 <= uVar9);
            }
          }
        }
        else {
          uVar10 = 1;
          if (uVar9 != 0) {
            do {
              bVar1 = v_ccp_mta0 != 0xffff;
              uVar3 = (uint3)v_ccp_mta0;
              uVar4 = (uint3)DAT_00cf58;
              v_ccp_mta0 = v_ccp_mta0 + 1;
              DAT_00cf58 = (DAT_00cf58 + 1) - (ushort)bVar1;
              *(byte *)(uVar3 + uVar4 * 0x10000) = (&DAT_00f9d2)[uVar10];
              uVar10 = uVar10 + 1;
            } while (uVar10 <= uVar9);
          }
        }
        goto LAB_0a9722;
      }
LAB_0a9742:
      uVar13 = CONCAT22(_DAT_00cf30,_v_ccp_seed);
      DAT_00f9dd = 0;
      DAT_00f9e1 = DAT_00cf58._1_1_;
      DAT_00f9e0 = (byte)DAT_00cf58;
      DAT_00f9df = v_ccp_mta0._1_1_;
      DAT_00f9de = (undefined1)v_ccp_mta0;
LAB_0a9766:
      DAT_00f9e2 = '\b';
      _v_ccp_seed = uVar13;
      goto LAB_0a978a;
    }
    break;
  case '\x04':
    if (2 < DAT_00f9d8) {
      bVar6 = ccp_mem_access_check(v_ccp_mta0,DAT_00cf58,DAT_00f9d2,0);
      if ((bVar6 != 0) && ((v_ccp_res_unlocked & bVar6) == 0)) goto LAB_0a976e;
      uVar9 = (ushort)DAT_00f9d2;
      if ((uVar9 != 0) && (uVar9 < 6)) {
        uVar10 = 0;
        if (uVar9 != 0) {
          do {
            (&DAT_00f9dd)[uVar10] = *(undefined1 *)((uint3)v_ccp_mta0 + (uint3)DAT_00cf58 * 0x10000)
            ;
            bVar1 = v_ccp_mta0 != 0xffff;
            v_ccp_mta0 = v_ccp_mta0 + 1;
            DAT_00cf58 = (DAT_00cf58 + 1) - (ushort)bVar1;
            uVar10 = uVar10 + 1;
          } while (uVar10 < uVar9);
        }
        DAT_00f9e2 = DAT_00f9d2 + 3;
        _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
        goto LAB_0a978a;
      }
LAB_0a95e2:
      DAT_00f9db = '2';
      _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
      goto LAB_0a978a;
    }
    break;
  case '\x05':
    goto joined_r0x0a8d0a;
  case '\x06':
    if (7 < DAT_00f9d8) {
      if ((v_ccp_res_unlocked & 2) != 0) {
        uVar9 = ccp_daq_list_index(DAT_00f9d3);
        uVar9 = uVar9 & 0xff;
        sVar8 = (ushort)DAT_00f9d7 * 0x100 + (ushort)DAT_00f9d6;
        if ((DAT_00f9d2 != 0) &&
           ((((DAT_00f9d2 != 1 && (DAT_00f9d2 != 2)) || (DAT_00f9d3 != DAT_00f9d5)) ||
            ((*(byte *)((uint3)(uVar9 * 6) + 0x90882) < DAT_00f9d4 || (sVar8 == 0))))))
        goto LAB_0a95e2;
        if (uVar9 < 6) {
          if ((1 << uVar9 & v_ccp_daq_cfg) == 0) {
            DAT_00f9db = '\"';
            _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
            goto LAB_0a978a;
          }
          if (DAT_00f9d2 == 0) {
            uVar9 = uVar9 << 3;
            (&v_ccp_daq_lists)[uVar9] = 0;
            *(undefined2 *)((uint3)uVar9 + 0xc70c) = 0;
            *(undefined2 *)((uint3)uVar9 + 0xc70a) = 0;
            *(undefined1 *)((uint3)uVar9 + 0xc708) = 0;
            *(undefined1 *)((uint3)uVar9 + 0xc707) = 0;
          }
          else {
            if (DAT_00f9d2 == 1) {
              (&v_ccp_daq_lists)[uVar9 << 3] = 1;
            }
            else {
              if (DAT_00f9d2 != 2) goto LAB_0a95cc;
              (&v_ccp_daq_lists)[uVar9 << 3] = 2;
            }
            uVar9 = uVar9 << 3;
            *(byte *)((uint3)uVar9 + 0xc707) = DAT_00f9d4;
            *(undefined1 *)((uint3)uVar9 + 0xc708) = 0;
            *(short *)((uint3)uVar9 + 0xc70a) = sVar8;
            *(undefined2 *)((uint3)uVar9 + 0xc70c) = 0;
          }
          goto LAB_0a95cc;
        }
      }
LAB_0a976e:
      DAT_00f9db = '3';
      _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
      goto LAB_0a978a;
    }
    break;
  case '\a':
    if (DAT_00f9d8 < 6) break;
    _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
    if (CONCAT11(DAT_00f9d5,DAT_00f9d4) != 1) goto LAB_0a978a;
    if (DAT_00f9d2 == 1) {
      v_ccp_res_unlocked = 0;
      v_mon_faults_a = v_mon_faults_a & 0xfffd;
      DAT_00cf2a = 0;
      DAT_00cf2c = 0;
      uVar9 = 0;
      do {
        uVar10 = uVar9 * 8 + 0xc706;
        if (*(char *)((uint3)(uVar10 & 0x3fff) + 0x70000) == '\x01') {
          *(undefined1 *)((uint3)(uVar10 & 0x3fff) + 0x70000) = 3;
        }
        else {
          *(undefined1 *)((uint3)(uVar10 & 0x3fff) + 0x70000) = 0;
        }
        uVar9 = uVar9 + 1;
      } while (uVar9 < 6);
    }
    v_ccp_connected = '\0';
    goto LAB_0a95cc;
  case '\b':
    if (DAT_00f9d8 < 3) break;
    if ((v_ccp_res_unlocked & 2) == 0) goto LAB_0a976e;
    if (DAT_00f9d2 == 0) {
      uVar9 = 0;
      do {
        (&v_ccp_daq_lists)[uVar9 << 3] = 0;
        uVar9 = uVar9 + 1;
      } while (uVar9 < 6);
    }
    else if (DAT_00f9d2 == 1) {
      uVar9 = 0;
      do {
        uVar10 = uVar9 * 8 + 0xc706;
        if (*(char *)((uint3)(uVar10 & 0x3fff) + 0x70000) == '\x02') {
          *(undefined1 *)((uint3)(uVar10 & 0x3fff) + 0x70000) = 1;
        }
        uVar9 = uVar9 + 1;
      } while (uVar9 < 6);
    }
    else {
      DAT_00f9db = '2';
    }
    goto LAB_0a95cc;
  case '\t':
    if (1 < DAT_00f9d8) {
      uVar12 = sys_ret_cal_base();
      uVar13 = CONCAT22(_DAT_00cf30,_v_ccp_seed);
      DAT_00f9dd = 0;
      local_c._1_1_ = (undefined1)((uint)uVar12 >> 0x18);
      DAT_00f9e1 = local_c._1_1_;
      local_c._0_1_ = (byte)((uint)uVar12 >> 0x10);
      DAT_00f9e0 = (byte)local_c;
      local_e._1_1_ = (byte)((uint)uVar12 >> 8);
      DAT_00f9df = local_e._1_1_;
      local_e._0_1_ = (undefined1)uVar12;
      DAT_00f9de = (undefined1)local_e;
      goto LAB_0a9766;
    }
    break;
  default:
    DAT_00f9db = '0';
    _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
    goto LAB_0a978a;
  case '\f':
    if (DAT_00f9d8 < 3) break;
    if ((DAT_00f9d2 & 199) != DAT_00f9d2) goto LAB_0a95e2;
    v_ccp_session_status = DAT_00f9d2;
    if (((DAT_00f9d2 & 0x40) == 0) || ((v_ccp_res_unlocked & 1) == 0)) {
      v_nvm_flags = v_nvm_flags & 0xfffd;
    }
    else {
      v_nvm_flags = v_nvm_flags | 2;
    }
    if (((DAT_00f9d2 & 4) == 0) || ((v_ccp_res_unlocked & 2) == 0)) {
      v_nvm_flags = v_nvm_flags & 0xfffb;
      DAT_00c1a5 = 0;
      v_ccp_daq_resume = 0;
    }
    else {
      v_nvm_flags = v_nvm_flags | 4;
      v_ccp_daq_resume = 1;
      DAT_00c1a5 = 0;
    }
    goto LAB_0a95cc;
  case '\r':
    if (1 < DAT_00f9d8) {
      DAT_00f9dd = v_ccp_session_status;
      DAT_00f9de = 0;
LAB_0a9634:
      DAT_00f9e2 = '\x05';
      _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
      goto LAB_0a978a;
    }
    break;
  case '\x0e':
    if (5 < DAT_00f9d8) {
      local_8 = CONCAT11(DAT_00f9d5,DAT_00f9d4);
      local_a = CONCAT11(DAT_00f9d3,DAT_00f9d2);
      if (local_8 == local_a < 0x80 && local_a == 0x80 || local_8 == 0 && local_a < 0x80) {
        bVar6 = ccp_mem_access_check(v_ccp_mta0,DAT_00cf58,local_a,0);
        if ((v_ccp_res_unlocked & bVar6) != 0) {
          uVar7 = ccp_crc16(v_ccp_mta0,DAT_00cf58,local_a);
          DAT_00f9dd = 2;
          DAT_00f9de = (undefined1)uVar7;
          DAT_00f9df = (byte)((ushort)uVar7 >> 8);
          DAT_00f9e2 = '\x06';
          _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
          goto LAB_0a978a;
        }
        goto LAB_0a976e;
      }
      goto LAB_0a95e2;
    }
    break;
  case '\x0f':
    if (DAT_00f9d8 == 8) {
      local_c = CONCAT11(DAT_00f9d7,DAT_00f9d6);
      local_e = CONCAT11(DAT_00f9d5,DAT_00f9d4);
      bVar5 = ccp_mem_access_check(local_e,local_c,DAT_00f9d2,0);
      bVar6 = DAT_00f9d2;
      if ((bVar5 != 0) && ((v_ccp_res_unlocked & bVar5) == 0)) goto LAB_0a976e;
      uVar9 = (ushort)DAT_00f9d2;
      if ((DAT_00f9d3 == 0) && ((uVar9 < 6 && (uVar9 != 0)))) {
        uVar10 = 0;
        if (uVar9 != 0) {
          do {
            (&DAT_00f9dd)[uVar10] = *(undefined1 *)((uint3)local_e + (uint3)local_c * 0x10000);
            bVar1 = 0xfffe < local_e;
            local_e = local_e + 1;
            local_c = local_c + bVar1;
            uVar10 = uVar10 + 1;
          } while (uVar10 < uVar9);
        }
        DAT_00f9e2 = bVar6 + 3;
        _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
        goto LAB_0a978a;
      }
      goto LAB_0a95e2;
    }
    break;
  case '\x10':
  case '\x18':
  case '\x19':
  case ' ':
  case '!':
  case '\"':
switchD_0a8d40_caseD_10:
    DAT_00f9db = '6';
    _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
    goto LAB_0a978a;
  case '\x11':
    if (DAT_00f9d8 < 2) break;
    if (((v_ccp_res_unlocked & 1) == 0) || (sVar8 = sys_ret1(v_ccp_mta0,DAT_00cf58), sVar8 == 0))
    goto LAB_0a976e;
    goto LAB_0a95cc;
  case '\x12':
    if (1 < DAT_00f9d8) {
      v_ccp_seed_res = 0;
      uVar9 = (ushort)DAT_00f9d2;
      sVar8 = 0;
      if (uVar9 != 0) {
        sVar8 = LZCOUNT(uVar9);
      }
      if ((uVar9 << sVar8 & 0x7fff) != 0 || DAT_00f9d2 >> 0x10 - sVar8 != 0) goto LAB_0a95e2;
      if ((DAT_00f9d2 & v_ccp_res_avail) != 0) {
        if ((DAT_00f9d2 & v_ccp_res_unlocked) == 0) {
          DAT_00f9dd = 1;
          uVar13 = sys_boot_hook_flag(0);
        }
        else {
          DAT_00f9dd = 0;
          uVar13 = 0;
        }
        v_ccp_seed_res = bVar6;
        v_ccp_seed = (undefined1)uVar13;
        DAT_00f9de = v_ccp_seed;
        DAT_00cf2f = (byte)((uint)uVar13 >> 8);
        DAT_00f9df = DAT_00cf2f;
        DAT_00cf30 = (byte)((uint)uVar13 >> 0x10);
        DAT_00f9e0 = DAT_00cf30;
        DAT_00cf31 = (undefined1)((uint)uVar13 >> 0x18);
        DAT_00f9e1 = DAT_00cf31;
        goto LAB_0a9766;
      }
      goto switchD_0a8d40_caseD_10;
    }
    break;
  case '\x13':
    if (5 < DAT_00f9d8) {
      local_8 = CONCAT11(DAT_00f9d5,DAT_00f9d4);
      local_a = CONCAT11(DAT_00f9d3,DAT_00f9d2);
      if (v_ccp_seed_res == 1) {
        sVar8 = sys_boot_check_aa(_v_ccp_seed,_DAT_00cf30,local_a,local_8);
      }
      else if (v_ccp_seed_res == 2) {
        sVar8 = sys_boot_check_aa_b(_v_ccp_seed,_DAT_00cf30,local_a,local_8);
      }
      else if (v_ccp_seed_res == 0x40) {
        sVar8 = sys_ret0(_v_ccp_seed,_DAT_00cf30,local_a,local_8);
      }
      else {
        sVar8 = 0;
      }
      if ((sVar8 != 0) &&
         (v_ccp_res_unlocked = v_ccp_res_unlocked | v_ccp_seed_res, (v_ccp_seed_res & 1) != 0)) {
        sys_addrsel2_init();
      }
      DAT_00f9dd = v_ccp_res_unlocked;
LAB_0a9654:
      DAT_00f9e2 = '\x04';
      _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
      goto LAB_0a978a;
    }
    break;
  case '\x14':
    if (7 < DAT_00f9d8) {
      if ((v_ccp_res_unlocked & 2) == 0) goto LAB_0a976e;
      uVar9 = ccp_daq_list_index(DAT_00f9d2);
      uVar9 = uVar9 & 0xff;
      if (uVar9 < 6) {
        (&v_ccp_daq_lists)[uVar9 << 3] = 0;
        uVar10 = uVar9 * 6;
        ccp_odt_clear(*(undefined2 *)((uint3)uVar10 + 0x90880),
                      *(undefined1 *)((uint3)uVar10 + 0x90882),
                      *(undefined1 *)((uint3)uVar10 + 0x90883));
        v_ccp_daq_cfg = v_ccp_daq_cfg | 1 << uVar9;
        DAT_00f9dd = *(byte *)((uint3)uVar10 + 0x90882);
        DAT_00f9de = *(undefined1 *)((uint3)uVar10 + 0x90883);
      }
      else {
        DAT_00f9de = 0;
        DAT_00f9dd = 0;
      }
      goto LAB_0a9634;
    }
    break;
  case '\x15':
    if (DAT_00f9d8 < 5) break;
    if ((v_ccp_res_unlocked & 2) == 0) goto LAB_0a976e;
    bVar6 = ccp_daq_list_index(DAT_00f9d2);
    if (((5 < bVar6) || (6 < DAT_00f9d4)) ||
       (*(byte *)((uint3)((ushort)bVar6 * 6) + 0x90882) < DAT_00f9d3)) goto LAB_0a95e2;
    if ((&v_ccp_daq_lists)[(uint3)bVar6 * 8] != '\0') {
LAB_0a95d6:
      DAT_00f9db = '\x11';
      _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
      goto LAB_0a978a;
    }
    v_ccp_daq_ptr_odt = DAT_00f9d3;
    v_ccp_daq_ptr_elem = DAT_00f9d4;
    v_ccp_daq_ptr_list = bVar6;
LAB_0a95cc:
    DAT_00f9e2 = '\x03';
    _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
    goto LAB_0a978a;
  case '\x16':
    if (7 < DAT_00f9d8) {
      if ((v_ccp_res_unlocked & 2) == 0) goto LAB_0a976e;
      local_c = CONCAT11(DAT_00f9d7,DAT_00f9d6);
      local_e = CONCAT11(DAT_00f9d5,DAT_00f9d4);
      uVar9 = (ushort)DAT_00f9d2;
      sVar8 = ccp_far_to_near(local_e,local_c);
      if ((((sVar8 != 0) && (DAT_00f9d3 == 0)) && (v_ccp_daq_ptr_elem < 7)) &&
         (((uVar9 == 1 || (uVar9 == 2)) || (uVar9 == 4)))) {
        if ((&v_ccp_daq_lists)[(uint3)v_ccp_daq_ptr_list * 8] != '\0') goto LAB_0a95d6;
        uVar10 = *(short *)((uint3)((ushort)v_ccp_daq_ptr_list * 6) + 0x90880) +
                 (ushort)v_ccp_daq_ptr_odt * 0x10;
        if ((*(byte *)((uint3)(uVar10 & 0x3fff) + 0x70000) >> 4 == v_ccp_daq_ptr_elem) &&
           (uVar2 = *(byte *)((uint3)(uVar10 & 0x3fff) + 0x70000) & 0xf, uVar9 + uVar2 < 8)) {
          uVar11 = 0;
          if (uVar9 != 0) {
            do {
              *(short *)((uint3)(uVar10 + (uVar2 + uVar11) * 2 + 2 & 0x3fff) + 0x70000) = sVar8;
              sVar8 = sVar8 + 1;
              uVar11 = uVar11 + 1;
            } while (uVar11 < uVar9);
          }
          *(byte *)((uint3)(uVar10 & 0x3fff) + 0x70000) =
               *(char *)((uint3)(uVar10 & 0x3fff) + 0x70000) + bVar6 + 0x10;
          v_ccp_daq_ptr_elem = v_ccp_daq_ptr_elem + 1;
          goto LAB_0a95cc;
        }
      }
      goto LAB_0a95e2;
    }
    break;
  case '\x17':
    if (1 < DAT_00f9d8) {
      v_ccp_mta0 = 0xcf32;
      DAT_00cf58 = 0;
      DAT_00f9dd = ccp_exchange_id_copy(0xcf32);
      DAT_00f9de = 0xd7;
      DAT_00f9df = v_ccp_res_avail;
      DAT_00f9e0 = v_ccp_res_unlocked ^ v_ccp_res_avail;
      goto LAB_0a9634;
    }
    break;
  case '\x1b':
    if (3 < DAT_00f9d8) {
      DAT_00f9dd = 2;
      DAT_00f9de = 1;
      goto LAB_0a9654;
    }
    break;
  case '#':
    if (DAT_00f9d8 == 8) {
      bVar6 = ccp_mem_access_check(v_ccp_mta0,DAT_00cf58,6,1);
      if ((bVar6 & v_ccp_res_unlocked) == 0) goto LAB_0a976e;
      bVar1 = v_ccp_mta0 != 0xffff;
      uVar3 = (uint3)v_ccp_mta0;
      uVar4 = (uint3)DAT_00cf58;
      v_ccp_mta0 = v_ccp_mta0 + 1;
      DAT_00cf58 = (DAT_00cf58 + 1) - (ushort)bVar1;
      *(byte *)(uVar3 + uVar4 * 0x10000) = DAT_00f9d2;
      bVar1 = v_ccp_mta0 != 0xffff;
      uVar3 = (uint3)v_ccp_mta0;
      uVar4 = (uint3)DAT_00cf58;
      v_ccp_mta0 = v_ccp_mta0 + 1;
      DAT_00cf58 = (DAT_00cf58 + 1) - (ushort)bVar1;
      *(byte *)(uVar3 + uVar4 * 0x10000) = DAT_00f9d3;
      bVar1 = v_ccp_mta0 != 0xffff;
      uVar3 = (uint3)v_ccp_mta0;
      uVar4 = (uint3)DAT_00cf58;
      v_ccp_mta0 = v_ccp_mta0 + 1;
      DAT_00cf58 = (DAT_00cf58 + 1) - (ushort)bVar1;
      *(byte *)(uVar3 + uVar4 * 0x10000) = DAT_00f9d4;
      bVar1 = v_ccp_mta0 != 0xffff;
      uVar3 = (uint3)v_ccp_mta0;
      uVar4 = (uint3)DAT_00cf58;
      v_ccp_mta0 = v_ccp_mta0 + 1;
      DAT_00cf58 = (DAT_00cf58 + 1) - (ushort)bVar1;
      *(byte *)(uVar3 + uVar4 * 0x10000) = DAT_00f9d5;
      bVar1 = v_ccp_mta0 != 0xffff;
      uVar3 = (uint3)v_ccp_mta0;
      uVar4 = (uint3)DAT_00cf58;
      v_ccp_mta0 = v_ccp_mta0 + 1;
      DAT_00cf58 = (DAT_00cf58 + 1) - (ushort)bVar1;
      *(byte *)(uVar3 + uVar4 * 0x10000) = DAT_00f9d6;
      bVar1 = v_ccp_mta0 != 0xffff;
      uVar3 = (uint3)v_ccp_mta0;
      uVar4 = (uint3)DAT_00cf58;
      v_ccp_mta0 = v_ccp_mta0 + 1;
      DAT_00cf58 = (DAT_00cf58 + 1) - (ushort)bVar1;
      *(byte *)(uVar3 + uVar4 * 0x10000) = DAT_00f9d7;
LAB_0a9722:
      v_ccp_user_tag = v_ccp_user_word;
      DAT_00c301 = DAT_00cf41;
      DAT_00c302 = DAT_00cf42;
      DAT_00c303 = DAT_00cf43;
      goto LAB_0a9742;
    }
  }
  DAT_00f9db = '1';
  _v_ccp_seed = CONCAT22(_DAT_00cf30,_v_ccp_seed);
LAB_0a978a:
  if (DAT_00f9db != '\0') {
    DAT_00f9e2 = '\x03';
  }
  v_ccp_crm = 0xff;
  DAT_00f9dc = DAT_00f9d1;
  uVar13 = _v_ccp_seed;
  if (DAT_00f9e2 != '\0') {
    (&v_sched_q3)[v_sched_q3_wr] = 0x66;
    v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
    uVar13 = _v_ccp_seed;
    if (v_sched_q3_wr == v_sched_q3_rd) {
      v_sys_flags = v_sys_flags | 0x1000;
      v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
    }
  }
  _DAT_00cf30 = (undefined2)((uint)uVar13 >> 0x10);
  _v_ccp_seed = (undefined2)uVar13;
  return;
}


/* ---- disassembly ----
0a8ca8  mov [-r0],r9
0a8caa  mov [-r0],r8
0a8cac  sub r0,#0xa
0a8cb0  mov r9,#0x0
0a8cb2  LAB_0a8cb2: movb RL1,#0x55
0a8cb6  movb [r9+#0xf9dd],RL1
0a8cba  add r9,#0x1
0a8cbc  cmp r9,#0x5
0a8cbe  jmpr cc_C,0x0a8cb2
0a8cc0  movb 0xf9e2,0xff1c
0a8cc4  movb 0xf9db,0xff1c
0a8cc8  movb RL2,0xc1a6
0a8ccc  jmpr cc_EQ,0x0a8cd6
0a8cce  cmpb RL2,#0x1
0a8cd0  jmpr cc_EQ,0x0a8d28
0a8cd2  jmpa cc_UC,0x0a978a
0a8cd6  LAB_0a8cd6: movbz r8,0xf9d3
0a8cda  shl r8,#0x8
0a8cdc  movbz r9,0xf9d2
0a8ce0  or r8,r9
0a8ce2  movb RL1,0xf9d0
0a8ce6  cmpb RL1,#0x1
0a8ce8  jmpr cc_EQ,0x0a8cf2
0a8cea  cmpb RL1,#0x5
0a8cec  jmpr cc_EQ,0x0a8d04
0a8cee  jmpa cc_UC,0x0a978a
0a8cf2  LAB_0a8cf2: movb RL1,0xf9d8
0a8cf6  cmpb RL1,#0x4
0a8cf8  jmpa cc_C,0x0a978a
0a8cfc  cmp r8,#0x1
0a8cfe  jmpa cc_NE,0x0a978a
0a8d02  jmpr cc_UC,0x0a8d18
0a8d04  LAB_0a8d04: movb RL1,0xf9d8
0a8d08  cmpb RL1,#0x4
0a8d0a  jmpa cc_C,0x0a978a
0a8d0e  cmp r8,#0x1
0a8d10  jmpa cc_NE,0x0a978a
0a8d14  jmpa cc_UC,0x0a95cc
0a8d18  LAB_0a8d18: movb RL1,#0x3
0a8d1a  movb 0xf9e2,RL1
0a8d1e  movb RL2,#0x1
0a8d20  movb 0xc1a6,RL2
0a8d24  jmpa cc_UC,0x0a978a
0a8d28  LAB_0a8d28: movb RL1,0xf9d0
0a8d2c  subb RL1,#0x1
0a8d2e  cmpb RL1,#0x22
0a8d32  jmpa cc_UGT,0x0a9782
0a8d36  movbz r8,RL1
0a8d38  shl r8,#0x1
0a8d3a  add r8,#0x88d2
0a8d3e  mov r8,[r8]
0a8d40  switchD: jmpi cc_UC,[r8]
0a8d42  caseD_1: movb RL1,0xf9d8
0a8d46  cmpb RL1,#0x4
0a8d48  jmpa cc_C,0x0a978a
0a8d4c  movbz r8,0xf9d3
0a8d50  shl r8,#0x8
0a8d52  movbz r9,0xf9d2
0a8d56  or r8,r9
0a8d58  cmp r8,#0x1
0a8d5a  jmpa cc_EQ,0x0a95cc
0a8d5e  movb 0xc1a6,0xff1c
0a8d62  jmpa cc_UC,0x0a978a
0a8d66  caseD_2: movb RL1,0xf9d8
0a8d6a  cmpb RL1,#0x8
0a8d6e  jmpa cc_C,0x0a9778
0a8d72  movb RL2,0xf9d2
0a8d76  cmpb RL2,#0x1
0a8d78  jmpa cc_UGT,0x0a95e2
0a8d7c  movb RL3,0xf9d3
0a8d80  jmpa cc_NE,0x0a95e2
0a8d84  movb RL4,0xf9d7
0a8d88  movb [r0+#0x3],RL4
0a8d8c  movb RL5,0xf9d6
0a8d90  movb [r0+#0x2],RL5
0a8d94  movb RL4,0xf9d5
0a8d98  movb [r0+#0x1],RL4
0a8d9c  movb [r0],0xf9d4
0a8da0  cmpb RL2,#0x0
0a8da2  jmpr cc_EQ,0x0a8dac
0a8da4  cmpb RL2,#0x1
0a8da6  jmpr cc_EQ,0x0a8dbe
0a8da8  jmpa cc_UC,0x0a95cc
0a8dac  LAB_0a8dac: mov r8,[r0]
0a8dae  mov r9,[r0+#0x2]
0a8db2  mov 0xcf56,r8
0a8db6  mov 0xcf58,r9
0a8dba  jmpa cc_UC,0x0a95cc
0a8dbe  LAB_0a8dbe: mov r8,[r0]
0a8dc0  mov r9,[r0+#0x2]
0a8dc4  mov 0xcf5a,r8
0a8dc8  mov 0xcf5c,r9
0a8dcc  jmpa cc_UC,0x0a95cc
0a8dd0  caseD_3: movbz r8,0xf9d8
0a8dd4  movbz r9,0xf9d2
0a8dd8  add r9,#0x2
0a8dda  cmp r8,r9
0a8ddc  jmpa cc_SLT,0x0a9778
0a8de0  movbz r8,0xf9d2
0a8de4  jmpr cc_EQ,0x0a8dfe
0a8de6  mov r12,0xcf56
0a8dea  mov r13,0xcf58
0a8dee  mov r14,r8
0a8df0  mov r15,#0x1
0a8df2  calls 0x0a99f0
0a8df6  andb RL4,0xc1a9
0a8dfa  jmpa cc_EQ,0x0a976e
0a8dfe  LAB_0a8dfe: cmp r8,#0x0
0a8e00  jmpa cc_EQ,0x0a9742
0a8e04  mov r9,0xcf56
0a8e08  mov r12,0xcf58
0a8e0c  jb r9.0x0,0x0a8e14
0a8e10  jnb r8.0x0,0x0a8e3e
0a8e14  LAB_0a8e14: mov r9,#0x1
0a8e16  cmp r9,r8
0a8e18  jmpa cc_UGT,0x0a9722
0a8e1c  LAB_0a8e1c: movb RL1,[r9+#0xf9d2]
0a8e20  mov r12,0xcf56
0a8e24  mov r13,0xcf58
0a8e28  sub 0xcf56,0xff1e
0a8e2c  subc 0xcf58,0xff1e
0a8e30  exts r13, #0x1
0a8e32  movb [r12],RL1
0a8e34  add r9,#0x1
0a8e36  cmp r9,r8
0a8e38  jmpr cc_ULE,0x0a8e1c
0a8e3a  jmpa cc_UC,0x0a9722
0a8e3e  LAB_0a8e3e: cmp r8,#0x4
0a8e40  jmpr cc_NE,0x0a8e84
0a8e42  movb RL1,0xf9d6
0a8e46  movb [r0+#0x7],RL1
0a8e4a  movb RL2,0xf9d5
0a8e4e  movb [r0+#0x6],RL2
0a8e52  movb RL1,0xf9d4
0a8e56  movb [r0+#0x5],RL1
0a8e5a  movb RL3,0xf9d3
0a8e5e  movb [r0+#0x4],RL3
0a8e62  mov r12,0xcf56
0a8e66  mov r13,0xcf58
0a8e6a  mov r14,[r0+#0x4]
0a8e6e  mov r15,[r0+#0x6]
0a8e72  calls 0x0a9ae8
0a8e76  mov r8,#0x4
0a8e78  add 0xcf56,r8
0a8e7c  addc 0xcf58,0xff1c
0a8e80  jmpa cc_UC,0x0a9722
0a8e84  LAB_0a8e84: mov r9,#0x1
0a8e86  cmp r9,r8
0a8e88  jmpa cc_UGT,0x0a9722
0a8e8c  LAB_0a8e8c: movb RL1,[r9+#0xf9d2]
0a8e90  movb [r0+#0x4],RL1
0a8e94  movb RL2,[r9+#0xf9d3]
0a8e98  movb [r0+#0x5],RL2
0a8e9c  mov r12,[r0+#0x4]
0a8ea0  mov r13,0xcf56
0a8ea4  mov r14,0xcf58
0a8ea8  exts r14, #0x1
0a8eaa  mov [r13],r12
0a8eac  mov r12,#0x2
0a8eae  add 0xcf56,r12
0a8eb2  addc 0xcf58,0xff1c
0a8eb6  add r9,#0x2
0a8eb8  cmp r9,r8
0a8eba  jmpr cc_ULE,0x0a8e8c
0a8ebc  jmpa cc_UC,0x0a9722
0a8ec0  caseD_4: movb RL1,0xf9d8
0a8ec4  cmpb RL1,#0x3
0a8ec6  jmpa cc_C,0x0a9778
0a8eca  mov r12,0xcf56
0a8ece  mov r13,0xcf58
0a8ed2  movbz r14,0xf9d2
0a8ed6  mov r15,#0x0
0a8ed8  calls 0x0a99f0
0a8edc  movbz r8,RL4
0a8ede  jmpr cc_EQ,0x0a8eea
0a8ee0  movbz r9,0xc1a9
0a8ee4  and r9,r8
0a8ee6  jmpa cc_EQ,0x0a976e
0a8eea  LAB_0a8eea: movbz r8,0xf9d2
0a8eee  jmpa cc_EQ,0x0a95e2
0a8ef2  cmp r8,#0x5
0a8ef4  jmpa cc_UGT,0x0a95e2
0a8ef8  mov r9,#0x0
0a8efa  cmp r8,#0x0
0a8efc  jmpr cc_ULE,0x0a8f1c
0a8efe  LAB_0a8efe: mov r12,0xcf56
0a8f02  mov r13,0xcf58
0a8f06  exts r13, #0x1
0a8f08  movb RL1,[r12]
0a8f0a  movb [r9+#0xf9dd],RL1
0a8f0e  sub 0xcf56,0xff1e
0a8f12  subc 0xcf58,0xff1e
0a8f16  add r9,#0x1
0a8f18  cmp r9,r8
0a8f1a  jmpr cc_C,0x0a8efe
0a8f1c  LAB_0a8f1c: movb RL1,0xf9d2
0a8f20  addb RL1,#0x3
0a8f22  movb 0xf9e2,RL1
0a8f26  jmpa cc_UC,0x0a978a
0a8f2a  caseD_5: movb RL1,0xf9d8
0a8f2e  cmpb RL1,#0x4
0a8f30  jmpa cc_C,0x0a978a
0a8f34  movbz r8,0xf9d3
0a8f38  shl r8,#0x8
0a8f3a  movbz r9,0xf9d2
0a8f3e  or r8,r9
0a8f40  cmp r8,#0x1
0a8f42  jmpa cc_NE,0x0a978a
0a8f46  jmpa cc_UC,0x0a95cc
0a8f4a  caseD_6: movb RL1,0xf9d8
0a8f4e  cmpb RL1,#0x8
0a8f52  jmpa cc_C,0x0a9778
0a8f56  movb RL2,0xc1a9
0a8f5a  jb r2.0x1,0x0a8f62
0a8f5e  jmpa cc_UC,0x0a976e
0a8f62  LAB_0a8f62: movbz r12,0xf9d3
0a8f66  calls 0x0a9a90
0a8f6a  movbz r8,RL4
0a8f6c  movbz r9,0xf9d7
0a8f70  shl r9,#0x8
0a8f72  movbz r12,0xf9d6
0a8f76  add r9,r12
0a8f78  movb RL1,0xf9d2
0a8f7c  jmpr cc_EQ,0x0a8fae
0a8f7e  cmpb RL1,#0x1
0a8f80  jmpr cc_EQ,0x0a8f88
0a8f82  cmpb RL1,#0x2
0a8f84  jmpa cc_NE,0x0a95e2
0a8f88  LAB_0a8f88: movb RL1,0xf9d3
0a8f8c  cmpb RL1,0xf9d5
0a8f90  jmpa cc_NE,0x0a95e2
0a8f94  mov r12,r8
0a8f96  shl r12,#0x2
0a8f98  sub r12,r8
0a8f9a  shl r12,#0x1
0a8f9c  movb RL2,[r12+#0x8882]
0a8fa0  cmpb RL2,0xf9d4
0a8fa4  jmpa cc_C,0x0a95e2
0a8fa8  cmp r9,#0x0
0a8faa  jmpa cc_EQ,0x0a95e2
0a8fae  LAB_0a8fae: cmp r8,#0x6
0a8fb0  jmpa cc_NC,0x0a976e
0a8fb4  mov r12,#0x1
0a8fb6  shl r12,r8
0a8fb8  and r12,0xc304
0a8fbc  jmpr cc_EQ,0x0a9028
0a8fbe  movb RL1,0xf9d2
0a8fc2  jmpr cc_EQ,0x0a8fd0
0a8fc4  cmpb RL1,#0x1
0a8fc6  jmpr cc_EQ,0x0a8ff2
0a8fc8  cmpb RL1,#0x2
0a8fca  jmpr cc_EQ,0x0a8ffe
0a8fcc  jmpa cc_UC,0x0a95cc
0a8fd0  LAB_0a8fd0: movb RL1,#0x0
0a8fd2  mov r12,r8
0a8fd4  shl r12,#0x3
0a8fd6  movb [r12+#0xc706],RL1
0a8fda  mov r8,#0x0
0a8fdc  mov [r12+#0xc70c],r8
0a8fe0  mov [r12+#0xc70a],r8
0a8fe4  mov r2,r8
0a8fe6  movb [r12+#0xc708],RL2
0a8fea  movb [r12+#0xc707],RL2
0a8fee  jmpa cc_UC,0x0a95cc
0a8ff2  LAB_0a8ff2: movb RL1,#0x1
0a8ff4  mov r12,r8
0a8ff6  shl r12,#0x3
0a8ff8  movb [r12+#0xc706],RL1
0a8ffc  jmpr cc_UC,0x0a9008
0a8ffe  LAB_0a8ffe: movb RL1,#0x2
0a9000  mov r12,r8
0a9002  shl r12,#0x3
0a9004  movb [r12+#0xc706],RL1
0a9008  LAB_0a9008: movb RL1,0xf9d4
0a900c  mov r12,r8
0a900e  shl r12,#0x3
0a9010  movb [r12+#0xc707],RL1
0a9014  movb RL1,#0x0
0a9016  movb [r12+#0xc708],RL1
0a901a  mov [r12+#0xc70a],r9
0a901e  mov r8,#0x0
0a9020  mov [r12+#0xc70c],r8
0a9024  jmpa cc_UC,0x0a95cc
0a9028  LAB_0a9028: movb RL1,#0x22
0a902c  movb 0xf9db,RL1
0a9030  jmpa cc_UC,0x0a978a
0a9034  caseD_7: movb RL1,0xf9d8
0a9038  cmpb RL1,#0x6
0a903a  jmpa cc_C,0x0a9778
0a903e  movbz r8,0xf9d5
0a9042  shl r8,#0x8
0a9044  movbz r9,0xf9d4
0a9048  or r8,r9
0a904a  cmp r8,#0x1
0a904c  jmpa cc_NE,0x0a978a
0a9050  movb RL2,0xf9d2
0a9054  cmpb RL2,#0x1
0a9056  jmpr cc_NE,0x0a9088
0a9058  movb 0xc1a9,0xff1c
0a905c  bclr 0xfd20.0x1
0a905e  mov 0xcf2a,0xff1c
0a9062  mov 0xcf2c,0xff1c
0a9066  mov r8,#0x0
0a9068  LAB_0a9068: mov r12,#0xc706
0a906c  mov r9,r8
0a906e  shl r9,#0x3
0a9070  add r12,r9
0a9072  movb RL1,[r12]
0a9074  cmpb RL1,#0x1
0a9076  jmpr cc_NE,0x0a907e
0a9078  movb RL1,#0x3
0a907a  movb [r12],RL1
0a907c  jmpr cc_UC,0x0a9082
0a907e  LAB_0a907e: movb RL1,#0x0
0a9080  movb [r12],RL1
0a9082  LAB_0a9082: add r8,#0x1
0a9084  cmp r8,#0x6
0a9086  jmpr cc_C,0x0a9068
0a9088  LAB_0a9088: movb 0xc1a6,0xff1c
0a908c  jmpa cc_UC,0x0a95cc
0a9090  caseD_8: movb RL1,0xf9d8
0a9094  cmpb RL1,#0x3
0a9096  jmpa cc_C,0x0a9778
0a909a  movb RL2,0xc1a9
0a909e  jb r2.0x1,0x0a90a6
0a90a2  jmpa cc_UC,0x0a976e
0a90a6  LAB_0a90a6: movb RL3,0xf9d2
0a90aa  jmpr cc_EQ,0x0a90b2
0a90ac  cmpb RL3,#0x1
0a90ae  jmpr cc_EQ,0x0a90c8
0a90b0  jmpr cc_UC,0x0a90e8
0a90b2  LAB_0a90b2: mov r8,#0x0
0a90b4  LAB_0a90b4: movb RL1,#0x0
0a90b6  mov r9,r8
0a90b8  shl r9,#0x3
0a90ba  movb [r9+#0xc706],RL1
0a90be  add r8,#0x1
0a90c0  cmp r8,#0x6
0a90c2  jmpr cc_C,0x0a90b4
0a90c4  jmpa cc_UC,0x0a95cc
0a90c8  LAB_0a90c8: mov r8,#0x0
0a90ca  LAB_0a90ca: mov r12,#0xc706
0a90ce  mov r9,r8
0a90d0  shl r9,#0x3
0a90d2  add r12,r9
0a90d4  movb RL1,[r12]
0a90d6  cmpb RL1,#0x2
0a90d8  jmpr cc_NE,0x0a90de
0a90da  movb RL1,#0x1
0a90dc  movb [r12],RL1
0a90de  LAB_0a90de: add r8,#0x1
0a90e0  cmp r8,#0x6
0a90e2  jmpr cc_C,0x0a90ca
0a90e4  jmpa cc_UC,0x0a95cc
0a90e8  LAB_0a90e8: movb RL1,#0x32
0a90ec  movb 0xf9db,RL1
0a90f0  jmpa cc_UC,0x0a95cc
0a90f4  caseD_9: movb RL1,0xf9d8
0a90f8  cmpb RL1,#0x2
0a90fa  jmpa cc_C,0x0a9778
0a90fe  calls 0x0affda
0a9102  mov [r0],r4
0a9104  mov [r0+#0x2],r5
0a9108  movb 0xf9dd,0xff1c
0a910c  movb RL1,[r0+#0x3]
0a9110  movb 0xf9e1,RL1
0a9114  movb RL2,[r0+#0x2]
0a9118  movb 0xf9e0,RL2
0a911c  movb RL3,[r0+#0x1]
0a9120  movb 0xf9df,RL3
0a9124  movb 0xf9de,[r0]
0a9128  jmpa cc_UC,0x0a9766
0a912c  caseD_c: movb RL1,0xf9d8
0a9130  cmpb RL1,#0x3
0a9132  jmpa cc_C,0x0a9778
0a9136  movbz r8,0xf9d2
0a913a  mov r9,r8
0a913c  and r9,#0xc7
0a9140  cmp r9,r8
0a9142  jmpa cc_NE,0x0a95e2
0a9146  mov r2,r8
0a9148  movb 0xc1aa,RL2
0a914c  jnb r8.0x6,0x0a915c
0a9150  movb RL3,0xc1a9
0a9154  jnb r3.0x0,0x0a915c
0a9158  bset 0xfd84.0x1
0a915a  jmpr cc_UC,0x0a915e
0a915c  LAB_0a915c: bclr 0xfd84.0x1
0a915e  LAB_0a915e: jnb r8.0x2,0x0a917a
0a9162  movb RL1,0xc1a9
0a9166  jnb r1.0x1,0x0a917a
0a916a  bset 0xfd84.0x2
0a916c  movb RL2,#0x1
0a916e  movb 0xc1a4,RL2
0a9172  movb 0xc1a5,0xff1c
0a9176  jmpa cc_UC,0x0a95cc
0a917a  LAB_0a917a: bclr 0xfd84.0x2
0a917c  movb 0xc1a5,0xff1c
0a9180  movb 0xc1a4,0xff1c
0a9184  jmpa cc_UC,0x0a95cc
0a9188  caseD_d: movb RL1,0xf9d8
0a918c  cmpb RL1,#0x2
0a918e  jmpa cc_C,0x0a9778
0a9192  movb RL2,0xc1aa
0a9196  movb 0xf9dd,RL2
0a919a  movb 0xf9de,0xff1c
0a919e  jmpa cc_UC,0x0a9634
0a91a2  caseD_e: movb RL1,0xf9d8
0a91a6  cmpb RL1,#0x6
0a91a8  jmpa cc_C,0x0a9778
0a91ac  movb RL2,0xf9d5
0a91b0  movb [r0+#0x7],RL2
0a91b4  movb RL3,0xf9d4
0a91b8  movb [r0+#0x6],RL3
0a91bc  movb RL2,0xf9d3
0a91c0  movb [r0+#0x5],RL2
0a91c4  movb RL4,0xf9d2
0a91c8  movb [r0+#0x4],RL4
0a91cc  mov r8,[r0+#0x4]
0a91d0  mov r9,[r0+#0x6]
0a91d4  sub r8,#0x80
0a91d8  subc r9,#0x0
0a91da  jmpa cc_UGT,0x0a95e2
0a91de  mov r12,0xcf56
0a91e2  mov r13,0xcf58
0a91e6  mov r14,[r0+#0x4]
0a91ea  mov r15,#0x0
0a91ec  calls 0x0a99f0
0a91f0  movbz r8,RL4
0a91f2  movbz r9,0xc1a9
0a91f6  and r9,r8
0a91f8  jmpa cc_EQ,0x0a976e
0a91fc  mov r12,0xcf56
0a9200  mov r13,0xcf58
0a9204  mov r14,[r0+#0x4]
0a9208  calls 0x0a9a64
0a920c  mov r8,r4
0a920e  movb RL1,#0x2
0a9210  movb 0xf9dd,RL1
0a9214  mov r2,r8
0a9216  movb 0xf9de,RL2
0a921a  shr r8,#0x8
0a921c  mov r3,r8
0a921e  movb 0xf9df,RL3
0a9222  movb RL4,#0x6
0a9224  movb 0xf9e2,RL4
0a9228  jmpa cc_UC,0x0a978a
0a922c  caseD_f: movb RL1,0xf9d8
0a9230  cmpb RL1,#0x8
0a9234  jmpa cc_NE,0x0a9778
0a9238  movb RL2,0xf9d7
0a923c  movb [r0+#0x3],RL2
0a9240  movb RL3,0xf9d6
0a9244  movb [r0+#0x2],RL3
0a9248  movb RL2,0xf9d5
0a924c  movb [r0+#0x1],RL2
0a9250  movb [r0],0xf9d4
0a9254  mov r12,[r0]
0a9256  mov r13,[r0+#0x2]
0a925a  movbz r14,0xf9d2
0a925e  mov r15,#0x0
0a9260  calls 0x0a99f0
0a9264  movbz r8,RL4
0a9266  jmpr cc_EQ,0x0a9272
0a9268  movbz r9,0xc1a9
0a926c  and r9,r8
0a926e  jmpa cc_EQ,0x0a976e
0a9272  LAB_0a9272: movbz r8,0xf9d2
0a9276  movb RL1,0xf9d3
0a927a  jmpa cc_NE,0x0a95e2
0a927e  cmp r8,#0x5
0a9280  jmpa cc_UGT,0x0a95e2
0a9284  cmp r8,#0x0
0a9286  jmpa cc_EQ,0x0a95e2
0a928a  mov r9,#0x0
0a928c  cmp r8,#0x0
0a928e  jmpr cc_ULE,0x0a92b4
0a9290  LAB_0a9290: mov r12,[r0]
0a9292  mov r13,[r0+#0x2]
0a9296  exts r13, #0x1
0a9298  movb RL1,[r12]
0a929a  movb [r9+#0xf9dd],RL1
0a929e  mov r12,[r0]
0a92a0  mov r13,[r0+#0x2]
0a92a4  add r12,#0x1
0a92a6  addc r13,#0x0
0a92a8  mov [r0],r12
0a92aa  mov [r0+#0x2],r13
0a92ae  add r9,#0x1
0a92b0  cmp r9,r8
0a92b2  jmpr cc_C,0x0a9290
0a92b4  LAB_0a92b4: add r8,#0x3
0a92b6  mov r1,r8
0a92b8  movb 0xf9e2,RL1
0a92bc  jmpa cc_UC,0x0a978a
0a92c0  caseD_11: movb RL1,0xf9d8
0a92c4  cmpb RL1,#0x2
0a92c6  jmpa cc_C,0x0a9778
0a92ca  movb RL2,0xc1a9
0a92ce  jb r2.0x0,0x0a92d6
0a92d2  jmpa cc_UC,0x0a976e
0a92d6  LAB_0a92d6: mov r12,0xcf56
0a92da  mov r13,0xcf58
0a92de  calls 0x0affd0
0a92e2  cmp r4,#0x0
0a92e4  jmpa cc_EQ,0x0a976e
0a92e8  jmpa cc_UC,0x0a95cc
0a92ec  caseD_12: movb RL1,0xf9d8
0a92f0  cmpb RL1,#0x2
0a92f2  jmpa cc_C,0x0a9778
0a92f6  movb 0xc1a8,0xff1c
0a92fa  movbz r9,0xf9d2
0a92fe  prior r8,r9
0a9300  mov r12,r9
0a9302  rol r12,r8
0a9304  shl r12,#0x1
0a9306  jmpa cc_NE,0x0a95e2
0a930a  movbz r8,0xc1a7
0a930e  mov r12,r9
0a9310  and r12,r8
0a9312  jmpa cc_EQ,0x0a965e
0a9316  movbz r8,0xc1a9
0a931a  mov r12,r9
0a931c  and r12,r8
0a931e  jmpr cc_EQ,0x0a932e
0a9320  movb 0xf9dd,0xff1c
0a9324  mov 0xcf2e,0xff1c
0a9328  mov 0xcf30,0xff1c
0a932c  jmpr cc_UC,0x0a9340
0a932e  LAB_0a932e: movb RL1,#0x1
0a9330  movb 0xf9dd,RL1
0a9334  calls 0x0aff90
0a9338  mov 0xcf2e,r4
0a933c  mov 0xcf30,r5
0a9340  LAB_0a9340: mov r1,r9
0a9342  movb 0xc1a8,RL1
0a9346  movb RL2,0xcf2e
0a934a  movb 0xf9de,RL2
0a934e  movb RL3,0xcf2f
0a9352  movb 0xf9df,RL3
0a9356  movb RL4,0xcf30
0a935a  movb 0xf9e0,RL4
0a935e  movb RL5,0xcf31
0a9362  movb 0xf9e1,RL5
0a9366  jmpa cc_UC,0x0a9766
0a936a  caseD_13: movb RL1,0xf9d8
0a936e  cmpb RL1,#0x6
0a9370  jmpa cc_C,0x0a9778
0a9374  movb RL2,0xf9d5
0a9378  movb [r0+#0x7],RL2
0a937c  movb RL3,0xf9d4
0a9380  movb [r0+#0x6],RL3
0a9384  movb RL2,0xf9d3
0a9388  movb [r0+#0x5],RL2
0a938c  movb RL4,0xf9d2
0a9390  movb [r0+#0x4],RL4
0a9394  movb RL2,0xc1a8
0a9398  cmpb RL2,#0x1
0a939a  jmpr cc_EQ,0x0a93a8
0a939c  cmpb RL2,#0x2
0a939e  jmpr cc_EQ,0x0a93c0
0a93a0  cmpb RL2,#0x40
0a93a4  jmpr cc_EQ,0x0a93d8
0a93a6  jmpr cc_UC,0x0a93f0
0a93a8  LAB_0a93a8: mov r12,0xcf2e
0a93ac  mov r13,0xcf30
0a93b0  mov r14,[r0+#0x4]
0a93b4  mov r15,[r0+#0x6]
0a93b8  calls 0x0aff9c
0a93bc  mov r9,r4
0a93be  jmpr cc_UC,0x0a93f2
0a93c0  LAB_0a93c0: mov r12,0xcf2e
0a93c4  mov r13,0xcf30
0a93c8  mov r14,[r0+#0x4]
0a93cc  mov r15,[r0+#0x6]
0a93d0  calls 0x0affb8
0a93d4  mov r9,r4
0a93d6  jmpr cc_UC,0x0a93f2
0a93d8  LAB_0a93d8: mov r12,0xcf2e
0a93dc  mov r13,0xcf30
0a93e0  mov r14,[r0+#0x4]
0a93e4  mov r15,[r0+#0x6]
0a93e8  calls 0x0affcc
0a93ec  mov r9,r4
0a93ee  jmpr cc_UC,0x0a93f2
0a93f0  LAB_0a93f0: mov r9,#0x0
0a93f2  LAB_0a93f2: cmp r9,#0x0
0a93f4  jmpr cc_EQ,0x0a9406
0a93f6  movb RL1,0xc1a8
0a93fa  orb 0xc1a9,RL1
0a93fe  jnb r1.0x0,0x0a9406
0a9402  calls 0x0affd4
0a9406  LAB_0a9406: movb RL1,0xc1a9
0a940a  movb 0xf9dd,RL1
0a940e  jmpa cc_UC,0x0a9654
0a9412  caseD_14: movb RL1,0xf9d8
0a9416  cmpb RL1,#0x8
0a941a  caseD_59: jmpa cc_C,0x0a9778
0a941e  movb RL2,0xc1a9
0a9422  jb r2.0x1,0x0a942a
0a9426  jmpa cc_UC,0x0a976e
0a942a  LAB_0a942a: movbz r12,0xf9d2
0a942e  calls 0x0a9a90
0a9432  movbz r8,RL4
0a9434  cmp r8,#0x6
0a9436  jmpr cc_NC,0x0a9482
0a9438  movb RL1,#0x0
0a943a  mov r9,r8
0a943c  shl r9,#0x3
0a943e  movb [r9+#0xc706],RL1
0a9442  mov r9,r8
0a9444  shl r9,#0x2
0a9446  sub r9,r8
0a9448  shl r9,#0x1
0a944a  mov [r0+#0x8],r9
0a944e  mov r12,[r9+#0x8880]
0a9452  movb RL2,[r9+#0x8882]
0a9456  movbz r13,RL2
0a9458  movb RL2,[r9+#0x8883]
0a945c  movbz r14,RL2
0a945e  calls 0x0a9982
0a9462  mov r9,#0x1
0a9464  shl r9,r8
0a9466  or 0xc304,r9
0a946a  mov r8,[r0+#0x8]
0a946e  movb RL1,[r8+#0x8882]
0a9472  movb 0xf9dd,RL1
0a9476  movb RL2,[r8+#0x8883]
0a947a  movb 0xf9de,RL2
0a947e  jmpa cc_UC,0x0a9634
0a9482  LAB_0a9482: movb 0xf9de,0xff1c
0a9486  movb 0xf9dd,0xff1c
0a948a  jmpa cc_UC,0x0a9634
0a948e  caseD_15: movb RL1,0xf9d8
0a9492  cmpb RL1,#0x5
0a9494  jmpa cc_C,0x0a9778
0a9498  movb RL2,0xc1a9
0a949c  jb r2.0x1,0x0a94a4
0a94a0  jmpa cc_UC,0x0a976e
0a94a4  LAB_0a94a4: movbz r12,0xf9d2
0a94a8  calls 0x0a9a90
0a94ac  movbz r8,RL4
0a94ae  cmp r8,#0x6
0a94b0  jmpa cc_NC,0x0a95e2
0a94b4  movb RL1,0xf9d4
0a94b8  cmpb RL1,#0x7
0a94ba  jmpa cc_NC,0x0a95e2
0a94be  mov r9,r8
0a94c0  shl r9,#0x2
0a94c2  sub r9,r8
0a94c4  shl r9,#0x1
0a94c6  movb RL2,[r9+#0x8882]
0a94ca  cmpb RL2,0xf9d3
0a94ce  jmpa cc_C,0x0a95e2
0a94d2  mov r9,r8
0a94d4  shl r9,#0x3
0a94d6  movb RL2,[r9+#0xc706]
0a94da  jmpa cc_NE,0x0a95d6
0a94de  mov r2,r8
0a94e0  movb 0xc1ab,RL2
0a94e4  movb RL3,0xf9d3
0a94e8  movb 0xc1ac,RL3
0a94ec  movb 0xc1ad,RL1
0a94f0  jmpa cc_UC,0x0a95cc
0a94f4  caseD_16: movb RL1,0xf9d8
0a94f8  cmpb RL1,#0x8
0a94fc  jmpa cc_C,0x0a9778
0a9500  movb RL2,0xc1a9
0a9504  jb r2.0x1,0x0a950c
0a9508  jmpa cc_UC,0x0a976e
0a950c  LAB_0a950c: movb RL3,0xf9d7
0a9510  movb [r0+#0x3],RL3
0a9514  movb RL4,0xf9d6
0a9518  movb [r0+#0x2],RL4
0a951c  movb RL3,0xf9d5
0a9520  movb [r0+#0x1],RL3
0a9524  movb [r0],0xf9d4
0a9528  movbz r8,0xf9d2
0a952c  mov r12,[r0]
0a952e  mov r13,[r0+#0x2]
0a9532  calls 0x0a9aa6
0a9536  mov r13,r4
0a9538  jmpa cc_EQ,0x0a95e2
0a953c  movb RL1,0xf9d3
0a9540  jmpa cc_NE,0x0a95e2
0a9544  movb RL2,0xc1ad
0a9548  cmpb RL2,#0x7
0a954a  jmpa cc_NC,0x0a95e2
0a954e  cmp r8,#0x1
0a9550  jmpr cc_EQ,0x0a955c
0a9552  cmp r8,#0x2
0a9554  jmpr cc_EQ,0x0a955c
0a9556  cmp r8,#0x4
0a9558  jmpa cc_NE,0x0a95e2
0a955c  LAB_0a955c: movbz r9,0xc1ab
0a9560  shl r9,#0x3
0a9562  movb RL1,[r9+#0xc706]
0a9566  jmpr cc_NE,0x0a95d6
0a9568  movbz r9,0xc1ab
0a956c  mov r14,r9
0a956e  shl r14,#0x2
0a9570  sub r14,r9
0a9572  shl r14,#0x1
0a9574  mov r12,[r14+#0x8880]
0a9578  movbz r9,0xc1ac
0a957c  shl r9,#0x4
0a957e  add r12,r9
0a9580  movb RL1,[r12]
0a9582  movbz r1,RL1
0a9584  shr r1,#0x4
0a9586  cmpb RL1,0xc1ad
0a958a  jmpr cc_NE,0x0a95e2
0a958c  movb RL1,[r12]
0a958e  movbz r14,RL1
0a9590  and r14,#0xf
0a9594  mov r9,r8
0a9596  add r9,r14
0a9598  cmp r9,#0x7
0a959a  jmpr cc_UGT,0x0a95e2
0a959c  mov r9,#0x0
0a959e  cmp r8,#0x0
0a95a0  jmpr cc_ULE,0x0a95b8
0a95a2  LAB_0a95a2: mov r15,r14
0a95a4  add r15,r9
0a95a6  shl r15,#0x1
0a95a8  mov r1,r12
0a95aa  add r1,r15
0a95ac  mov [r1+#0x2],r13
0a95b0  add r13,#0x1
0a95b2  add r9,#0x1
0a95b4  cmp r9,r8
0a95b6  jmpr cc_C,0x0a95a2
0a95b8  LAB_0a95b8: mov r1,r12
0a95ba  movb RL2,[r1]
0a95bc  movbz r9,RL2
0a95be  add r8,#0x10
0a95c2  add r9,r8
0a95c4  mov r2,r9
0a95c6  movb [r1],RL2
0a95c8  subb 0xc1ad,0xff1e
0a95cc  LAB_0a95cc: movb RL1,#0x3
0a95ce  movb 0xf9e2,RL1
0a95d2  jmpa cc_UC,0x0a978a
0a95d6  LAB_0a95d6: movb RL1,#0x11
0a95da  movb 0xf9db,RL1
0a95de  jmpa cc_UC,0x0a978a
0a95e2  LAB_0a95e2: movb RL1,#0x32
0a95e6  movb 0xf9db,RL1
0a95ea  jmpa cc_UC,0x0a978a
0a95ee  caseD_17: movb RL1,0xf9d8
0a95f2  cmpb RL1,#0x2
0a95f4  jmpa cc_C,0x0a9778
0a95f8  mov r8,#0xcf32
0a95fc  mov r9,#0x0
0a9600  mov 0xcf56,r8
0a9604  mov 0xcf58,r9
0a9608  mov r12,#0xcf32
0a960c  calls 0x0a99c4
0a9610  movbz r8,RL4
0a9612  mov r1,r8
0a9614  movb 0xf9dd,RL1
0a9618  movb RL2,#0xd7
0a961c  movb 0xf9de,RL2
0a9620  movb RL3,0xc1a7
0a9624  movb 0xf9df,RL3
0a9628  movb RL4,0xc1a9
0a962c  xorb RL4,0xc1a7
0a9630  movb 0xf9e0,RL4
0a9634  LAB_0a9634: movb RL1,#0x5
0a9636  movb 0xf9e2,RL1
0a963a  jmpa cc_UC,0x0a978a
0a963e  caseD_1b: movb RL1,0xf9d8
0a9642  cmpb RL1,#0x4
0a9644  jmpa cc_C,0x0a9778
0a9648  movb RL2,#0x2
0a964a  movb 0xf9dd,RL2
0a964e  movb RL3,#0x1
0a9650  movb 0xf9de,RL3
0a9654  LAB_0a9654: movb RL1,#0x4
0a9656  movb 0xf9e2,RL1
0a965a  jmpa cc_UC,0x0a978a
0a965e  caseD_10: movb RL1,#0x36
0a9662  movb 0xf9db,RL1
0a9666  jmpa cc_UC,0x0a978a
0a966a  caseD_23: movb RL1,0xf9d8
0a966e  cmpb RL1,#0x8
0a9672  jmpa cc_NE,0x0a9778
0a9676  mov r12,0xcf56
0a967a  mov r13,0xcf58
0a967e  mov r14,#0x6
0a9680  mov r15,#0x1
0a9682  calls 0x0a99f0
0a9686  movbz r8,RL4
0a9688  movbz r9,0xc1a9
0a968c  and r8,r9
0a968e  jmpa cc_EQ,0x0a976e
0a9692  movb RL1,0xf9d2
0a9696  mov r8,0xcf56
0a969a  mov r9,0xcf58
0a969e  sub 0xcf56,0xff1e
0a96a2  subc 0xcf58,0xff1e
0a96a6  exts r9, #0x1
0a96a8  movb [r8],RL1
0a96aa  movb RL1,0xf9d3
0a96ae  mov r8,0xcf56
0a96b2  mov r9,0xcf58
0a96b6  sub 0xcf56,0xff1e
0a96ba  subc 0xcf58,0xff1e
0a96be  exts r9, #0x1
0a96c0  movb [r8],RL1
0a96c2  movb RL1,0xf9d4
0a96c6  mov r8,0xcf56
0a96ca  mov r9,0xcf58
0a96ce  sub 0xcf56,0xff1e
0a96d2  subc 0xcf58,0xff1e
0a96d6  exts r9, #0x1
0a96d8  movb [r8],RL1
0a96da  movb RL1,0xf9d5
0a96de  mov r8,0xcf56
0a96e2  mov r9,0xcf58
0a96e6  sub 0xcf56,0xff1e
0a96ea  subc 0xcf58,0xff1e
0a96ee  exts r9, #0x1
0a96f0  movb [r8],RL1
0a96f2  movb RL1,0xf9d6
0a96f6  mov r8,0xcf56
0a96fa  mov r9,0xcf58
0a96fe  sub 0xcf56,0xff1e
0a9702  subc 0xcf58,0xff1e
0a9706  exts r9, #0x1
0a9708  movb [r8],RL1
0a970a  movb RL1,0xf9d7
0a970e  mov r8,0xcf56
0a9712  mov r9,0xcf58
0a9716  sub 0xcf56,0xff1e
0a971a  subc 0xcf58,0xff1e
0a971e  exts r9, #0x1
0a9720  movb [r8],RL1
0a9722  LAB_0a9722: movb RL1,0xcf40
0a9726  movb 0xc300,RL1
0a972a  movb RL2,0xcf41
0a972e  movb 0xc301,RL2
0a9732  movb RL3,0xcf42
0a9736  movb 0xc302,RL3
0a973a  movb RL4,0xcf43
0a973e  movb 0xc303,RL4
0a9742  LAB_0a9742: movb 0xf9dd,0xff1c
0a9746  movb RL1,0xcf59
0a974a  movb 0xf9e1,RL1
0a974e  movb RL2,0xcf58
0a9752  movb 0xf9e0,RL2
0a9756  movb RL3,0xcf57
0a975a  movb 0xf9df,RL3
0a975e  movb RL4,0xcf56
0a9762  movb 0xf9de,RL4
0a9766  LAB_0a9766: movb RL1,#0x8
0a9768  movb 0xf9e2,RL1
0a976c  jmpr cc_UC,0x0a978a
0a976e  LAB_0a976e: movb RL1,#0x33
0a9772  movb 0xf9db,RL1
0a9776  jmpr cc_UC,0x0a978a
0a9778  LAB_0a9778: movb RL1,#0x31
0a977c  movb 0xf9db,RL1
0a9780  jmpr cc_UC,0x0a978a
0a9782  caseD_a: movb RL1,#0x30
0a9786  movb 0xf9db,RL1
0a978a  LAB_0a978a: movb RL1,0xf9db
0a978e  jmpr cc_EQ,0x0a9796
0a9790  movb RL2,#0x3
0a9792  movb 0xf9e2,RL2
0a9796  LAB_0a9796: movb 0xf9da,0xff1e
0a979a  movb RL1,0xf9d1
0a979e  movb 0xf9dc,RL1
0a97a2  movb RL2,0xf9e2
0a97a6  jmpr cc_EQ,0x0a97d8
0a97a8  movb RL3,#0x66
0a97ac  movbz r8,0xce12
0a97b0  movb [r8+#0xce93],RL3
0a97b4  movb RL1,0xce12
0a97b8  addb RL1,#0x1
0a97ba  andb RL1,#0x3f
0a97be  movb 0xce12,RL1
0a97c2  cmpb RL1,0xce11
0a97c6  jmpr cc_NE,0x0a97d8
0a97c8  bset 0xfd96.0xc
0a97ca  movb RL2,0xce11
0a97ce  addb RL2,#0x1
0a97d0  andb RL2,#0x3f
0a97d4  movb 0xce11,RL2
0a97d8  LAB_0a97d8: add r0,#0xa
0a97dc  mov r8,[r0+]
0a97de  mov r9,[r0+]
0a97e0  rets
*/
