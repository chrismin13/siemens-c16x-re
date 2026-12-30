// ccp_cmd_proc @ 0a38b6  (272 bytes)

/* Task 0x23 (Q2 from 0a49ba, spans 0x0A38B6..0x0A49B9 across switch table) CCP 2.1 command
   processor (station addr 0x0001): implements 23 CCP commands (CONNECT, SET_MTA, DNLOAD/6, UPLOAD,
   SHORT_UP, TEST, START_STOP/_ALL, DISCONNECT, CAL_PAGE, S_STATUS, BUILD_CHKSUM, GET_SEED, UNLOCK,
   DAQ_SIZE/PTR/WRITE, EXCHANGE_ID, GET_CCP_VERSION, ACTION_SERVICE); 5 flash/diag cmds
   (0x10/18/19/20/22) stubbed to err 0x30 */

void ccp_cmd_proc(void)

{
  bool bVar1;
  undefined1 uVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  byte bVar6;
  char cVar7;
  undefined2 uVar8;
  short sVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  undefined4 uVar13;
  undefined2 uStack_14;
  undefined2 uStack_12;
  undefined2 uStack_10;
  undefined2 uStack_e;
  
  uVar10 = 0;
  do {
    (&DAT_00e56d)[uVar10] = 0x55;
    uVar10 = uVar10 + 1;
  } while (uVar10 < 5);
  DAT_00e572 = 0;
  DAT_00e56b = 0;
  cVar7 = v_ccp_conn_state;
  if (cVar7 == '\0') {
    uVar2 = DAT_00e563;
    uVar5 = DAT_00e562;
    cVar7 = v_ccp_cro_buf;
    if (cVar7 == '\x01') {
      bVar6 = DAT_00e568;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      if ((3 < bVar6) && (_uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850), CONCAT11(uVar2,uVar5) == 1)
         ) {
        DAT_00e572 = 3;
        v_ccp_conn_state = 1;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    else {
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      if (((cVar7 == '\x05') &&
          (bVar6 = DAT_00e568, _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850), 3 < bVar6)) &&
         (_uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850), CONCAT11(uVar2,uVar5) == 1)) {
        DAT_00e572 = 3;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    goto LAB_0a495a;
  }
  _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
  if (cVar7 != '\x01') goto LAB_0a495a;
  uVar5 = v_ccp_cro_buf;
  switch(uVar5) {
  case 1:
    bVar6 = DAT_00e568;
    _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    if (3 < bVar6) {
      uVar2 = DAT_00e563;
      uVar5 = DAT_00e562;
      if (CONCAT11(uVar2,uVar5) == 1) {
        DAT_00e572 = 3;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
      else {
        v_ccp_conn_state = 0;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 2:
    bVar6 = DAT_00e568;
    if (bVar6 < 8) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      bVar6 = DAT_00e562;
      if ((bVar6 < 2) && (cVar7 = DAT_00e563, cVar7 == '\0')) {
        uVar2 = UNK_00e567;
        uVar5 = UNK_00e566;
        uStack_12 = CONCAT11(uVar2,uVar5);
        uVar2 = UNK_00e565;
        uVar5 = UNK_00e564;
        uStack_14 = CONCAT11(uVar2,uVar5);
        if (bVar6 == 0) {
          uRam0ff844 = uStack_14;
          sRam0ff846 = uStack_12;
        }
        else if (bVar6 == 1) {
          uRam0ff848 = uStack_14;
          sRam0ff84a = uStack_12;
        }
        DAT_00e572 = 3;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
      else {
        DAT_00e56b = 0x32;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 3:
    bVar6 = DAT_00e562;
    if (bVar6 < 6) {
      bVar4 = DAT_00e568;
      bVar6 = DAT_00e562;
      if (bVar6 + 3 <= (ushort)bVar4) {
        bVar6 = DAT_00e562;
        uVar10 = (ushort)bVar6;
        if (uVar10 != 0) {
          bVar4 = ccp_addr_perm_check(uRam0ff844,sRam0ff846,uVar10,1);
          if ((bVar4 & DAT_0ff802._1_1_) == 0) {
            DAT_00e56b = 0x33;
            _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
            break;
          }
        }
        if (uVar10 != 0) {
          uVar11 = DAT_00fd20;
          if ((uVar11 & 0x4000) == 0) {
            uVar11 = DAT_00fd20;
            if ((uVar11 & 0x2000) != 0) {
              uVar11 = DAT_00e454;
              sVar9 = DAT_00e456;
              bVar1 = CARRY2(uRam0ff844,uVar11);
              uRam0ff844 = uRam0ff844 + uVar11;
              sRam0ff846 = sRam0ff846 + sVar9 + (ushort)bVar1;
            }
            if (((uRam0ff844 & 1) == 0) && ((bVar6 & 1) == 0)) {
              if (uVar10 == 4) {
                uVar2 = UNK_00e566;
                uVar5 = UNK_00e565;
                uStack_e = CONCAT11(uVar2,uVar5);
                uVar2 = UNK_00e564;
                uVar5 = DAT_00e563;
                uStack_10 = CONCAT11(uVar2,uVar5);
                ccp_far_write_u32(uRam0ff844,sRam0ff846,uStack_10,uStack_e);
                bVar1 = 0xfffb < uRam0ff844;
                uRam0ff844 = uRam0ff844 + 4;
                sRam0ff846 = sRam0ff846 + (ushort)bVar1;
              }
              else {
                for (uVar11 = 1; uVar11 <= uVar10; uVar11 = uVar11 + 2) {
                  uStack_10 = CONCAT11((&DAT_00e563)[uVar11],(&DAT_00e562)[uVar11]);
                  *(ushort *)((uint3)(uRam0ff844 & 0x3fff) + 0xf0000) = uStack_10;
                  bVar1 = 0xfffd < uRam0ff844;
                  uRam0ff844 = uRam0ff844 + 2;
                  sRam0ff846 = sRam0ff846 + (ushort)bVar1;
                }
              }
            }
            else {
              for (uVar11 = 1; uVar11 <= uVar10; uVar11 = uVar11 + 1) {
                sRam0ff846 = (sRam0ff846 + 1) - (ushort)(uRam0ff844 != 0xffff);
                uVar12 = uRam0ff844 & 0x3fff;
                uRam0ff844 = uRam0ff844 + 1;
                *(undefined1 *)((uint3)uVar12 + 0xf0000) = (&DAT_00e562)[uVar11];
              }
            }
            uVar10 = DAT_00fd20;
            if ((uVar10 & 0x2000) != 0) {
              uVar10 = DAT_00e454;
              sVar9 = DAT_00e456;
              bVar1 = uRam0ff844 < uVar10;
              uRam0ff844 = uRam0ff844 - uVar10;
              sRam0ff846 = (sRam0ff846 - sVar9) - (ushort)bVar1;
            }
            uRam0ff854 = uRam0ff816;
            uRam0ff855 = uRam0ff817;
            uRam0ff856 = uRam0ff818;
            uRam0ff857 = uRam0ff819;
          }
          else {
            cVar7 = diag_ram_dl_write(uRam0ff844,sRam0ff846,0xe563,uVar10);
            if (cVar7 == '\0') {
              bVar1 = CARRY2(uRam0ff844,uVar10);
              uRam0ff844 = uRam0ff844 + uVar10;
              sRam0ff846 = sRam0ff846 + (ushort)bVar1;
            }
            else {
              uVar10 = DAT_00fd20;
              DAT_00fd20 = uVar10 & 0xbfff;
              DAT_00e56b = 0x32;
            }
          }
        }
        cVar7 = DAT_00e56b;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        if (cVar7 == '\0') {
          DAT_00e56d = 0;
          DAT_00e571 = sRam0ff846._1_1_;
          DAT_00e570 = (undefined1)sRam0ff846;
          DAT_00e56f = uRam0ff844._1_1_;
          DAT_00e56e = (undefined1)uRam0ff844;
          DAT_00e572 = 8;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        break;
      }
    }
    DAT_00e56b = 0x31;
    _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    break;
  case 4:
    bVar6 = DAT_00e568;
    if (bVar6 < 3) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      uVar5 = DAT_00e562;
      bVar6 = ccp_addr_perm_check(uRam0ff844,sRam0ff846,uVar5,0);
      if ((bVar6 == 0) || ((DAT_0ff802._1_1_ & bVar6) != 0)) {
        bVar6 = DAT_00e562;
        uVar10 = (ushort)bVar6;
        if ((uVar10 == 0) || (5 < uVar10)) {
          DAT_00e56b = 0x32;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          uVar11 = DAT_00fd20;
          if ((uVar11 & 0x2000) != 0) {
            uVar11 = DAT_00e454;
            sVar9 = DAT_00e456;
            bVar1 = CARRY2(uRam0ff844,uVar11);
            uRam0ff844 = uRam0ff844 + uVar11;
            sRam0ff846 = sRam0ff846 + sVar9 + (ushort)bVar1;
          }
          for (uVar11 = 0; uVar11 < uVar10; uVar11 = uVar11 + 1) {
            (&DAT_00e56d)[uVar11] = *(undefined1 *)((uint3)(uRam0ff844 & 0x3fff) + 0xf0000);
            bVar1 = uRam0ff844 != 0xffff;
            uRam0ff844 = uRam0ff844 + 1;
            sRam0ff846 = (sRam0ff846 + 1) - (ushort)bVar1;
          }
          uVar10 = DAT_00fd20;
          if ((uVar10 & 0x2000) != 0) {
            uVar10 = DAT_00e454;
            sVar9 = DAT_00e456;
            bVar1 = uRam0ff844 < uVar10;
            uRam0ff844 = uRam0ff844 - uVar10;
            sRam0ff846 = (sRam0ff846 - sVar9) - (ushort)bVar1;
          }
          cVar7 = DAT_00e562;
          DAT_00e572 = cVar7 + '\x03';
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
      }
      else {
        DAT_00e56b = 0x33;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 5:
    bVar6 = DAT_00e568;
    _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    if (3 < bVar6) {
      uVar2 = DAT_00e563;
      uVar5 = DAT_00e562;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      if (CONCAT11(uVar2,uVar5) == 1) {
        DAT_00e572 = 3;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 6:
    bVar6 = DAT_00e568;
    if (bVar6 < 8) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      break;
    }
    if ((DAT_0ff802._1_1_ & 2) == 0) {
      DAT_00e56b = 0x33;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      break;
    }
    uVar5 = DAT_00e563;
    uVar10 = ccp_daq_list_find(uVar5);
    uVar10 = uVar10 & 0xff;
    bVar4 = UNK_00e567;
    bVar6 = UNK_00e566;
    sVar9 = (ushort)bVar4 * 0x100 + (ushort)bVar6;
    cVar7 = DAT_00e562;
    if (cVar7 == '\0') {
code_r0x0a3d0c:
      if (uVar10 < 6) {
        if ((1 << uVar10 & uRam0ff84c) == 0) {
          DAT_00e56b = 0x22;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          cVar7 = DAT_00e562;
          if (cVar7 == '\0') {
            uVar10 = uVar10 << 3;
            *(undefined1 *)((uint3)uVar10 + 0xfff38) = 0;
            *(undefined2 *)((uint3)uVar10 + 0xfff3e) = 0;
            *(undefined2 *)((uint3)uVar10 + 0xfff3c) = 0;
            *(undefined1 *)((uint3)uVar10 + 0xfff3a) = 0;
            *(undefined1 *)((uint3)uVar10 + 0xfff39) = 0;
          }
          else if (cVar7 == '\x01') {
            uVar10 = uVar10 << 3;
            *(undefined1 *)((uint3)uVar10 + 0xfff38) = 1;
            uVar5 = UNK_00e564;
            *(undefined1 *)((uint3)uVar10 + 0xfff39) = uVar5;
            *(undefined1 *)((uint3)uVar10 + 0xfff3a) = 0;
            *(short *)((uint3)uVar10 + 0xfff3c) = sVar9;
            *(undefined2 *)((uint3)uVar10 + 0xfff3e) = 0;
          }
          else if (cVar7 == '\x02') {
            uVar10 = uVar10 << 3;
            *(undefined1 *)((uint3)uVar10 + 0xfff38) = 2;
            uVar5 = UNK_00e564;
            *(undefined1 *)((uint3)uVar10 + 0xfff39) = uVar5;
            *(undefined1 *)((uint3)uVar10 + 0xfff3a) = 0;
            *(short *)((uint3)uVar10 + 0xfff3c) = sVar9;
            *(undefined2 *)((uint3)uVar10 + 0xfff3e) = 0;
          }
          DAT_00e572 = 3;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
      }
      else {
        DAT_00e56b = 0x33;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    else {
      if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
        cVar7 = DAT_00e563;
        cVar3 = UNK_00e565;
        if ((cVar7 == cVar3) &&
           ((bVar6 = UNK_00e564, bVar6 <= *(byte *)((uint3)(uVar10 * 6) + 0x91c6c) && (sVar9 != 0)))
           ) goto code_r0x0a3d0c;
      }
      DAT_00e56b = 0x32;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    break;
  case 7:
    bVar6 = DAT_00e568;
    if (bVar6 < 6) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      uVar2 = UNK_00e565;
      uVar5 = UNK_00e564;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      if (CONCAT11(uVar2,uVar5) == 1) {
        cVar7 = DAT_00e562;
        if (cVar7 == '\x01') {
          DAT_0ff802._1_1_ = 0;
          uVar10 = DAT_00fd20;
          DAT_00fd20 = uVar10 & 0xdfff;
          DAT_00e454 = 0;
          DAT_00e456 = 0;
          uVar10 = 0;
          do {
            uVar11 = uVar10 * 8 + 0xbf38;
            if (*(char *)((uint3)(uVar11 & 0x3fff) + 0xf0000) == '\x01') {
              *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0xf0000) = 3;
            }
            else {
              *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0xf0000) = 0;
            }
            uVar10 = uVar10 + 1;
          } while (uVar10 < 6);
        }
        v_ccp_conn_state = 0;
        DAT_00e572 = 3;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 8:
    bVar6 = DAT_00e568;
    if (bVar6 < 3) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else if ((DAT_0ff802._1_1_ & 2) == 0) {
      DAT_00e56b = 0x33;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      cVar7 = DAT_00e562;
      if (cVar7 == '\0') {
        uVar10 = 0;
        do {
          *(undefined1 *)((uint3)(uVar10 << 3) + 0xfff38) = 0;
          uVar10 = uVar10 + 1;
        } while (uVar10 < 6);
      }
      else if (cVar7 == '\x01') {
        uVar10 = 0;
        do {
          uVar11 = uVar10 * 8 + 0xbf38;
          if (*(char *)((uint3)(uVar11 & 0x3fff) + 0xf0000) == '\x02') {
            *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0xf0000) = 1;
          }
          uVar10 = uVar10 + 1;
        } while (uVar10 < 6);
      }
      else {
        DAT_00e56b = 0x32;
      }
      DAT_00e572 = 3;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    break;
  case 9:
    bVar6 = DAT_00e568;
    if (bVar6 < 2) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      uVar13 = ccp_cal_page_get();
      DAT_00e56d = 0;
      uStack_12._1_1_ = (undefined1)((uint)uVar13 >> 0x18);
      DAT_00e571 = uStack_12._1_1_;
      uStack_12._0_1_ = (undefined1)((uint)uVar13 >> 0x10);
      DAT_00e570 = (undefined1)uStack_12;
      uStack_14._1_1_ = (undefined1)((uint)uVar13 >> 8);
      DAT_00e56f = uStack_14._1_1_;
      uStack_14._0_1_ = (undefined1)uVar13;
      DAT_00e56e = (undefined1)uStack_14;
      DAT_00e572 = 8;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    break;
  default:
    DAT_00e56b = 0x30;
    _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    break;
  case 0xc:
    bVar6 = DAT_00e568;
    if (bVar6 < 3) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      bVar6 = DAT_00e562;
      if (bVar6 == (bVar6 & 199)) {
        if (((bVar6 & 0x40) == 0) || ((DAT_0ff802._1_1_ & 1) == 0)) {
          uVar10 = DAT_00fdaa;
          DAT_00fdaa = uVar10 & 0xfffb;
        }
        else {
          uVar10 = DAT_00fdaa;
          DAT_00fdaa = uVar10 | 4;
        }
        if (((bVar6 & 4) == 0) || ((DAT_0ff802._1_1_ & 2) == 0)) {
          uVar10 = DAT_00fdaa;
          DAT_00fdaa = uVar10 & 0xfff7;
          DAT_00e093 = 0;
          v_ccp_resume_flag = 0;
        }
        else {
          uVar10 = DAT_00fdaa;
          DAT_00fdaa = uVar10 | 8;
          v_ccp_resume_flag = 1;
          DAT_00e093 = 0;
        }
        DAT_00e572 = 3;
        DAT_0ff804 = bVar6;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
      else {
        DAT_00e56b = 0x32;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 0xd:
    bVar6 = DAT_00e568;
    if (bVar6 < 2) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      DAT_00e56d = DAT_0ff804;
      DAT_00e56e = 0;
      DAT_00e572 = 5;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    break;
  case 0xe:
    bVar6 = DAT_00e568;
    if (bVar6 < 6) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      uVar2 = UNK_00e565;
      uVar5 = UNK_00e564;
      uStack_e = CONCAT11(uVar2,uVar5);
      uVar2 = DAT_00e563;
      uVar5 = DAT_00e562;
      uStack_10 = CONCAT11(uVar2,uVar5);
      if (uStack_e == uStack_10 < 0x80 && uStack_10 == 0x80 || uStack_e == 0 && uStack_10 < 0x80) {
        bVar6 = ccp_addr_perm_check(uRam0ff844,sRam0ff846,uStack_10,0);
        if ((DAT_0ff802._1_1_ & bVar6) == 0) {
          DAT_00e56b = 0x33;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          uVar10 = DAT_00fd20;
          if ((uVar10 & 0x2000) != 0) {
            uVar10 = DAT_00e454;
            sVar9 = DAT_00e456;
            bVar1 = CARRY2(uRam0ff844,uVar10);
            uRam0ff844 = uRam0ff844 + uVar10;
            sRam0ff846 = sRam0ff846 + sVar9 + (ushort)bVar1;
          }
          uVar8 = ccp_crc16_ccitt(uRam0ff844,sRam0ff846,uStack_10);
          uVar10 = DAT_00fd20;
          if ((uVar10 & 0x2000) != 0) {
            uVar10 = DAT_00e454;
            sVar9 = DAT_00e456;
            bVar1 = uRam0ff844 < uVar10;
            uRam0ff844 = uRam0ff844 - uVar10;
            sRam0ff846 = (sRam0ff846 - sVar9) - (ushort)bVar1;
          }
          DAT_00e56d = 2;
          DAT_00e56e = (char)uVar8;
          DAT_00e56f = (char)((ushort)uVar8 >> 8);
          DAT_00e572 = 6;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
      }
      else {
        DAT_00e56b = 0x32;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 0xf:
    cVar7 = DAT_00e568;
    if (cVar7 == '\b') {
      uVar2 = UNK_00e567;
      uVar5 = UNK_00e566;
      uStack_12 = CONCAT11(uVar2,uVar5);
      uVar2 = UNK_00e565;
      uVar5 = UNK_00e564;
      uStack_14 = CONCAT11(uVar2,uVar5);
      uVar5 = DAT_00e562;
      bVar6 = ccp_addr_perm_check(uStack_14,uStack_12,uVar5,0);
      if ((bVar6 == 0) || ((DAT_0ff802._1_1_ & bVar6) != 0)) {
        bVar6 = DAT_00e562;
        uVar10 = (ushort)bVar6;
        cVar7 = DAT_00e563;
        if ((cVar7 == '\0') && ((uVar10 < 6 && (uVar10 != 0)))) {
          uVar11 = DAT_00fd20;
          if ((uVar11 & 0x2000) != 0) {
            sVar9 = DAT_00e454;
            uStack_14 = uStack_14 + sVar9;
            uVar8 = DAT_00e456;
          }
          for (uVar11 = 0; uVar11 < uVar10; uVar11 = uVar11 + 1) {
            (&DAT_00e56d)[uVar11] = *(undefined1 *)((uint3)(uStack_14 & 0x3fff) + 0xf0000);
            uStack_14 = uStack_14 + 1;
          }
          DAT_00e572 = bVar6 + 3;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          DAT_00e56b = 0x32;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
      }
      else {
        DAT_00e56b = 0x33;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    else {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    break;
  case 0x10:
    DAT_00e56b = 0x36;
    _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    break;
  case 0x11:
    bVar6 = DAT_00e568;
    if (bVar6 < 2) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      if ((DAT_0ff802._1_1_ & 1) != 0) {
        sVar9 = ccp_cal_page_select(uRam0ff844,sRam0ff846);
        if (sVar9 != 0) {
          DAT_00e572 = 3;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
          break;
        }
      }
      DAT_00e56b = 0x33;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    break;
  case 0x12:
    bVar6 = DAT_00e568;
    if (bVar6 < 2) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      DAT_0ff802._0_1_ = 0;
      bVar6 = DAT_00e562;
      uVar10 = (ushort)bVar6;
      sVar9 = 0;
      if (uVar10 != 0) {
        sVar9 = LZCOUNT(uVar10);
      }
      if ((uVar10 << sVar9 & 0x7fff) == 0 && bVar6 >> 0x10 - sVar9 == 0) {
        if ((DAT_0ff800._1_1_ & bVar6) == 0) {
          DAT_00e56b = 0x36;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          if ((DAT_0ff802._1_1_ & bVar6) == 0) {
            DAT_00e56d = 1;
            uVar13 = ccp_cal_page_magic();
          }
          else {
            DAT_00e56d = 0;
            uVar13 = 0;
          }
          uRam0ff850._0_1_ = (undefined1)uVar13;
          DAT_00e56e = (undefined1)uRam0ff850;
          uRam0ff850._1_1_ = (undefined1)((uint)uVar13 >> 8);
          DAT_00e56f = uRam0ff850._1_1_;
          uRam0ff852._0_1_ = (undefined1)((uint)uVar13 >> 0x10);
          DAT_00e570 = (undefined1)uRam0ff852;
          uRam0ff852._1_1_ = (undefined1)((uint)uVar13 >> 0x18);
          DAT_00e571 = uRam0ff852._1_1_;
          DAT_00e572 = 8;
          DAT_0ff802._0_1_ = bVar6;
          _uRam0ff850 = uVar13;
        }
      }
      else {
        DAT_00e56b = 0x32;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 0x13:
    bVar6 = DAT_00e568;
    if (bVar6 < 6) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      uVar2 = UNK_00e565;
      uVar5 = UNK_00e564;
      uStack_e = CONCAT11(uVar2,uVar5);
      uVar2 = DAT_00e563;
      uVar5 = DAT_00e562;
      uStack_10 = CONCAT11(uVar2,uVar5);
      if ((byte)DAT_0ff802 == 1) {
        sVar9 = ccp_cal_page_cap_a(uRam0ff850,uRam0ff852,uStack_10,uStack_e);
      }
      else if ((byte)DAT_0ff802 == 2) {
        sVar9 = ccp_cal_page_cap_b(uRam0ff850,uRam0ff852,uStack_10,uStack_e);
      }
      else if ((byte)DAT_0ff802 == 0x40) {
        sVar9 = ccp_cal_page_cap_c(uRam0ff850,uRam0ff852,uStack_10,uStack_e);
      }
      else {
        sVar9 = 0;
      }
      if ((sVar9 != 0) &&
         (DAT_0ff802._1_1_ = DAT_0ff802._1_1_ | (byte)DAT_0ff802, ((byte)DAT_0ff802 & 1) != 0)) {
        ccp_cal_page_to_flash();
      }
      DAT_00e56d = DAT_0ff802._1_1_;
      DAT_00e572 = 4;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    break;
  case 0x14:
    bVar6 = DAT_00e568;
    if (bVar6 < 8) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else if ((DAT_0ff802._1_1_ & 2) == 0) {
      DAT_00e56b = 0x33;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      uVar5 = DAT_00e562;
      uVar10 = ccp_daq_list_find(uVar5);
      uVar10 = uVar10 & 0xff;
      if (uVar10 < 6) {
        *(undefined1 *)((uint3)(uVar10 << 3) + 0xfff38) = 0;
        uVar11 = uVar10 * 6 + 0x5c6c;
        uVar12 = uVar10 * 6 + 0x5c6d;
        ccp_odt_init_entry(*(undefined2 *)((uint3)(uVar10 * 6) + 0x91c6a),
                           *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0xf0000),
                           *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0xf0000));
        uRam0ff84c = uRam0ff84c | 1 << uVar10;
        DAT_00e56d = *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
        DAT_00e56e = *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0xf0000);
      }
      else {
        DAT_00e56e = 0;
        DAT_00e56d = 0;
      }
      DAT_00e572 = 5;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    break;
  case 0x15:
    bVar6 = DAT_00e568;
    if (bVar6 < 5) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else if ((DAT_0ff802._1_1_ & 2) == 0) {
      DAT_00e56b = 0x33;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      uVar5 = DAT_00e562;
      bVar6 = ccp_daq_list_find(uVar5);
      if (((bVar6 < 6) && (bVar4 = UNK_00e564, bVar4 < 7)) &&
         (bVar4 = DAT_00e563, bVar4 <= *(byte *)((uint3)((ushort)bVar6 * 6) + 0x91c6c))) {
        if (*(char *)((uint3)bVar6 * 8 + 0xfff38) == '\0') {
          bRam0ff806 = DAT_00e563;
          bRam0ff807 = UNK_00e564;
          DAT_00e572 = 3;
          bRam0ff805 = bVar6;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          DAT_00e56b = 0x11;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
      }
      else {
        DAT_00e56b = 0x32;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 0x16:
    bVar6 = DAT_00e568;
    if (bVar6 < 8) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else if ((DAT_0ff802._1_1_ & 2) == 0) {
      DAT_00e56b = 0x33;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      uVar2 = UNK_00e567;
      uVar5 = UNK_00e566;
      uStack_12 = CONCAT11(uVar2,uVar5);
      uVar2 = UNK_00e565;
      uVar5 = UNK_00e564;
      uStack_14 = CONCAT11(uVar2,uVar5);
      bVar6 = DAT_00e562;
      uVar10 = (ushort)bVar6;
      sVar9 = ccp_far_to_dpp_ptr(uStack_14,uStack_12);
      if (((sVar9 == 0) || (cVar7 = DAT_00e563, cVar7 != '\0')) ||
         ((6 < bRam0ff807 || (((uVar10 != 1 && (uVar10 != 2)) && (uVar10 != 4)))))) {
        DAT_00e56b = 0x32;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
      else if (*(char *)((uint3)bRam0ff805 * 8 + 0xfff38) == '\0') {
        uVar11 = *(short *)((uint3)((ushort)bRam0ff805 * 6) + 0x91c6a) + (ushort)bRam0ff806 * 0x10;
        if ((*(byte *)((uint3)(uVar11 & 0x3fff) + 0xf0000) >> 4 == bRam0ff807) &&
           ((*(byte *)((uint3)(uVar11 & 0x3fff) + 0xf0000) & 0xf) + uVar10 < 8)) {
          for (uVar12 = 0; uVar12 < uVar10; uVar12 = uVar12 + 1) {
            *(short *)((uint3)(uVar11 + 2 +
                               ((*(byte *)((uint3)(uVar11 & 0x3fff) + 0xf0000) & 0xf) + uVar12) * 2
                              & 0x3fff) + 0xf0000) = sVar9;
            sVar9 = sVar9 + 1;
          }
          *(byte *)((uint3)(uVar11 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(uVar11 & 0x3fff) + 0xf0000) + bVar6 + 0x10;
          bRam0ff807 = bRam0ff807 + 1;
          DAT_00e572 = 3;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          DAT_00e56b = 0x32;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
      }
      else {
        DAT_00e56b = 0x11;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 0x17:
    bVar6 = DAT_00e568;
    if (bVar6 < 2) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      uRam0ff844 = 0xf808;
      sRam0ff846 = 0xf;
      uVar5 = ccp_copy_ranges(0xb808,0x59a2);
      DAT_00e56d = uVar5;
      DAT_00e56e = 0xd7;
      DAT_00e56f = DAT_0ff800._1_1_;
      DAT_00e570 = DAT_0ff802._1_1_ ^ DAT_0ff800._1_1_;
      DAT_00e572 = 5;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    break;
  case 0x18:
    DAT_00e56b = 0x36;
    _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    break;
  case 0x19:
    DAT_00e56b = 0x36;
    _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    break;
  case 0x1b:
    bVar6 = DAT_00e568;
    if (bVar6 < 4) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      DAT_00e56d = 2;
      DAT_00e56e = 1;
      DAT_00e572 = 5;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    break;
  case 0x20:
    DAT_00e56b = 0x36;
    _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    break;
  case 0x21:
    bVar6 = DAT_00e568;
    if (bVar6 < 4) {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
    else {
      uVar2 = DAT_00e563;
      uVar5 = DAT_00e562;
      sVar9 = CONCAT11(uVar2,uVar5);
      if (sVar9 == -0x3cee) {
        if ((DAT_0ff802._1_1_ & 0x40) == 0) {
          DAT_00e56b = 0x33;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          DAT_0ff800._0_1_ = diag_flash_precond_check();
          if ((char)DAT_0ff800 == '\0') {
            uVar10 = DAT_00fd20;
            DAT_00fd20 = uVar10 | 0x8000;
          }
          uRam0ff844 = 0xf800;
          sRam0ff846 = 0xf;
          DAT_00e56d = 1;
          DAT_00e56e = 0xd1;
          DAT_00e572 = 5;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
      }
      else if (sVar9 == -0x3ced) {
        if ((DAT_0ff802._1_1_ & 0x40) == 0) {
          DAT_00e56b = 0x33;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          uVar10 = DAT_00fd20;
          if ((uVar10 & 0x8000) == 0) {
            DAT_00e56b = 0x32;
            _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
          }
          else {
            cVar7 = diag_ram_dl_addr_check(uRam0ff844,sRam0ff846);
            if (cVar7 == '\0') {
              uVar10 = DAT_00fd20;
              DAT_00fd20 = uVar10 | 0x4000;
              sys_wdm_flash_entry();
              DAT_00e56d = 0;
              DAT_00e56e = 0;
              DAT_00e572 = 5;
              _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
            }
            else {
              DAT_00e56b = 0x32;
              _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
            }
          }
        }
      }
      else if (sVar9 == -0x3cec) {
        if ((DAT_0ff802._1_1_ & 0x40) == 0) {
          DAT_00e56b = 0x33;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          uVar10 = PSW;
          if ((uVar10 & 2) == 0) {
            DAT_00e56b = 0x32;
            _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
          }
          else {
            sys_wdm_flash_entry();
            sVar9 = v_wdm_flash_st;
            if (sVar9 == 1) {
              DAT_00e56b = 0x32;
              _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
            }
            else {
              uVar5 = DAT_00e561;
              DAT_0ff800._0_1_ = diag_ram_dl_exec(uVar5);
              uVar10 = DAT_00fd20;
              DAT_00fd20 = uVar10 & 0xbfff;
              uRam0ff844 = 0xf800;
              sRam0ff846 = 0xf;
              DAT_00e56d = 1;
              DAT_00e56e = 0xd2;
              DAT_00e572 = 5;
              _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
            }
          }
        }
      }
      else if (sVar9 == -0x3ceb) {
        if ((DAT_0ff802._1_1_ & 0x40) == 0) {
          DAT_00e56b = 0x33;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
        else {
          uRam0ff844 = 0xf808;
          sRam0ff846 = 0xf;
          uVar5 = ccp_copy_ranges(0xb808,23000);
          DAT_00e56d = uVar5;
          DAT_00e56e = 0xd3;
          DAT_00e572 = 5;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
      }
      else {
        DAT_00e56b = 0x32;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
    }
    break;
  case 0x22:
    DAT_00e56b = 0x36;
    _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    break;
  case 0x23:
    cVar7 = DAT_00e568;
    if (cVar7 == '\b') {
      bVar6 = ccp_addr_perm_check(uRam0ff844,sRam0ff846,6,1);
      if ((DAT_0ff802._1_1_ & bVar6) == 0) {
        DAT_00e56b = 0x33;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
      }
      else {
        uVar10 = DAT_00fd20;
        if ((uVar10 & 0x4000) == 0) {
          uVar10 = DAT_00fd20;
          if ((uVar10 & 0x2000) != 0) {
            uVar10 = DAT_00e454;
            sVar9 = DAT_00e456;
            bVar1 = CARRY2(uRam0ff844,uVar10);
            uRam0ff844 = uRam0ff844 + uVar10;
            sRam0ff846 = sRam0ff846 + sVar9 + (ushort)bVar1;
          }
          uVar5 = DAT_00e562;
          sRam0ff846 = (sRam0ff846 + 1) - (ushort)(uRam0ff844 != 0xffff);
          uVar10 = uRam0ff844 & 0x3fff;
          uRam0ff844 = uRam0ff844 + 1;
          *(undefined1 *)((uint3)uVar10 + 0xf0000) = uVar5;
          uVar5 = DAT_00e563;
          sRam0ff846 = (sRam0ff846 + 1) - (ushort)(uRam0ff844 != 0xffff);
          uVar10 = uRam0ff844 & 0x3fff;
          uRam0ff844 = uRam0ff844 + 1;
          *(undefined1 *)((uint3)uVar10 + 0xf0000) = uVar5;
          uVar5 = UNK_00e564;
          sRam0ff846 = (sRam0ff846 + 1) - (ushort)(uRam0ff844 != 0xffff);
          uVar10 = uRam0ff844 & 0x3fff;
          uRam0ff844 = uRam0ff844 + 1;
          *(undefined1 *)((uint3)uVar10 + 0xf0000) = uVar5;
          uVar5 = UNK_00e565;
          sRam0ff846 = (sRam0ff846 + 1) - (ushort)(uRam0ff844 != 0xffff);
          uVar10 = uRam0ff844 & 0x3fff;
          uRam0ff844 = uRam0ff844 + 1;
          *(undefined1 *)((uint3)uVar10 + 0xf0000) = uVar5;
          uVar5 = UNK_00e566;
          sRam0ff846 = (sRam0ff846 + 1) - (ushort)(uRam0ff844 != 0xffff);
          uVar10 = uRam0ff844 & 0x3fff;
          uRam0ff844 = uRam0ff844 + 1;
          *(undefined1 *)((uint3)uVar10 + 0xf0000) = uVar5;
          uVar5 = UNK_00e567;
          sRam0ff846 = (sRam0ff846 + 1) - (ushort)(uRam0ff844 != 0xffff);
          uVar10 = uRam0ff844 & 0x3fff;
          uRam0ff844 = uRam0ff844 + 1;
          *(undefined1 *)((uint3)uVar10 + 0xf0000) = uVar5;
          uVar10 = DAT_00fd20;
          if ((uVar10 & 0x2000) != 0) {
            uVar10 = DAT_00e454;
            sVar9 = DAT_00e456;
            bVar1 = uRam0ff844 < uVar10;
            uRam0ff844 = uRam0ff844 - uVar10;
            sRam0ff846 = (sRam0ff846 - sVar9) - (ushort)bVar1;
          }
          uRam0ff854 = uRam0ff816;
          uRam0ff855 = uRam0ff817;
          uRam0ff856 = uRam0ff818;
          uRam0ff857 = uRam0ff819;
        }
        else {
          cVar7 = diag_ram_dl_write(uRam0ff844,sRam0ff846,0xe562,6);
          if (cVar7 == '\0') {
            bVar1 = 0xfff9 < uRam0ff844;
            uRam0ff844 = uRam0ff844 + 6;
            sRam0ff846 = sRam0ff846 + (ushort)bVar1;
          }
          else {
            uVar10 = DAT_00fd20;
            DAT_00fd20 = uVar10 & 0xbfff;
            DAT_00e56b = 0x32;
          }
        }
        cVar7 = DAT_00e56b;
        _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        if (cVar7 == '\0') {
          DAT_00e56d = 0;
          DAT_00e571 = sRam0ff846._1_1_;
          DAT_00e570 = (undefined1)sRam0ff846;
          DAT_00e56f = uRam0ff844._1_1_;
          DAT_00e56e = (undefined1)uRam0ff844;
          DAT_00e572 = 8;
          _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
        }
      }
    }
    else {
      DAT_00e56b = 0x31;
      _uRam0ff850 = CONCAT22(uRam0ff852,uRam0ff850);
    }
  }
LAB_0a495a:
  cVar7 = DAT_00e56b;
  if (cVar7 != '\0') {
    DAT_00e572 = 3;
  }
  v_ccp_dto_buf = 0xff;
  uVar5 = DAT_00e561;
  DAT_00e56c = uVar5;
  cVar7 = DAT_00e572;
  uVar13 = _uRam0ff850;
  if (cVar7 != '\0') {
    *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 3;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    uVar13 = _uRam0ff850;
    if (DAT_00f433 == v_sched_q2_head) {
      uVar10 = DAT_00fd96;
      DAT_00fd96 = uVar10 | 0x80;
      v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
    }
  }
  uRam0ff852 = (undefined2)((uint)uVar13 >> 0x10);
  uRam0ff850 = (undefined2)uVar13;
  return;
}


/* ---- disassembly ----
0a38b6  mov [-r0],r9
0a38b8  mov [-r0],r8
0a38ba  mov [-r0],r7
0a38bc  mov [-r0],r6
0a38be  sub r0,#0x4
0a38c0  sub r0,#0x8
0a38c4  mov r8,#0x0
0a38c6  LAB_0a38c6: movb RL4,#0x55
0a38ca  movb [r8+#0xe56d],RL4
0a38ce  add r8,#0x1
0a38d0  cmp r8,#0x5
0a38d2  jmpr cc_C,0x0a38c6
0a38d4  movb 0xe572,0xff1c
0a38d8  movb 0xe56b,0xff1c
0a38dc  movb RL4,0xe094
0a38e0  cmpb RL4,#0x0
0a38e2  jmpr cc_EQ,0x0a38ec
0a38e4  cmpb RL4,#0x1
0a38e6  jmpr cc_EQ,0x0a3944
0a38e8  jmpa cc_UC,0x0a495a
0a38ec  LAB_0a38ec: movbz r9,0xe563
0a38f0  shl r9,#0x8
0a38f2  movbz r4,0xe562
0a38f6  or r9,r4
0a38f8  movb RL4,0xe560
0a38fc  cmpb RL4,#0x1
0a38fe  jmpr cc_EQ,0x0a3908
0a3900  cmpb RL4,#0x5
0a3902  jmpr cc_EQ,0x0a391a
0a3904  jmpa cc_UC,0x0a495a
0a3908  LAB_0a3908: movb RL4,0xe568
0a390c  cmpb RL4,#0x4
0a390e  jmpa cc_C,0x0a495a
0a3912  cmp r9,#0x1
0a3914  jmpa cc_NE,0x0a495a
0a3918  jmpr cc_UC,0x0a3934
0a391a  LAB_0a391a: movb RL4,0xe568
0a391e  cmpb RL4,#0x4
0a3920  jmpa cc_C,0x0a495a
0a3924  cmp r9,#0x1
0a3926  jmpa cc_NE,0x0a495a
0a392a  movb RL5,#0x3
0a392c  movb 0xe572,RL5
0a3930  jmpa cc_UC,0x0a495a
0a3934  LAB_0a3934: movb RL4,#0x3
0a3936  movb 0xe572,RL4
0a393a  movb RL5,#0x1
0a393c  movb 0xe094,RL5
0a3940  jmpa cc_UC,0x0a495a
0a3944  LAB_0a3944: movb RL4,0xe560
0a3948  subb RL4,#0x1
0a394a  cmpb RL4,#0x22
0a394e  jmpa cc_UGT,0x0a4952
0a3952  movbz r4,RL4
0a3954  shl r4,#0x1
0a3956  add r4,#0x5cbc
0a395a  mov r4,[r4]
0a395c  jmpi cc_UC,[r4]
0a4952  LAB_0a4952: movb RL4,#0x30
0a4956  movb 0xe56b,RL4
0a495a  LAB_0a495a: movb RL4,0xe56b
0a495e  cmpb RL4,#0x0
0a4960  jmpr cc_EQ,0x0a4968
0a4962  movb RL5,#0x3
0a4964  movb 0xe572,RL5
0a4968  LAB_0a4968: movb 0xe56a,0xff1e
0a496c  movb RL4,0xe561
0a4970  movb 0xe56c,RL4
0a4974  movb RL5,0xe572
0a4978  cmpb RL5,#0x0
0a497a  jmpr cc_EQ,0x0a49aa
0a497c  movb RL3,#0x3
0a497e  movbz r4,0xf433
0a4982  movb [r4+#0xf456],RL3
0a4986  movb RL4,0xf433
0a498a  addb RL4,#0x1
0a498c  andb RL4,#0x7f
0a4990  movb 0xf433,RL4
0a4994  cmpb RL4,0xf432
0a4998  jmpr cc_NE,0x0a49aa
0a499a  bset 0xfd96.0x7
0a499c  movb RL5,0xf432
0a49a0  addb RL5,#0x1
0a49a2  andb RL5,#0x7f
0a49a6  movb 0xf432,RL5
0a49aa  LAB_0a49aa: add r0,#0x8
0a49ae  add r0,#0x4
0a49b0  mov r6,[r0+]
0a49b2  mov r7,[r0+]
0a49b4  mov r8,[r0+]
0a49b6  mov r9,[r0+]
0a49b8  rets
*/
