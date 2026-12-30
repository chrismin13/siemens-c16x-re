// obd_modes_01_04_07_proc @ 0be0d2  (3276 bytes)

/* WARNING: Removing unreachable block (ram,0x0bf05e) */
/* WARNING: Removing unreachable block (ram,0x0bf048) */
/* WARNING: Removing unreachable block (ram,0x0bf026) */
/* WARNING: Removing unreachable block (ram,0x0be6ec) */
/* WARNING: Removing unreachable block (ram,0x0be5aa) */
/* WARNING: Removing unreachable block (ram,0x0be5cc) */
/* WARNING: Removing unreachable block (ram,0x0be728) */
/* WARNING: Removing unreachable block (ram,0x0be764) */
/* WARNING: Removing unreachable block (ram,0x0bf066) */
/* WARNING: Removing unreachable block (ram,0x0bf06a) */
/* WARNING: Removing unreachable block (ram,0x0bf07c) */
/* WARNING: Removing unreachable block (ram,0x0be76c) */
/* WARNING: Removing unreachable block (ram,0x0be5e2) */
/* WARNING: Removing unreachable block (ram,0x0be5ea) */
/* WARNING: Removing unreachable block (ram,0x0be5ee) */
/* WARNING: Removing unreachable block (ram,0x0bf084) */
/* WARNING: Removing unreachable block (ram,0x0bf088) */
/* WARNING: Removing unreachable block (ram,0x0be608) */
/* WARNING: Removing unreachable block (ram,0x0be600) */
/* WARNING: Removing unreachable block (ram,0x0be60c) */
/* WARNING: Removing unreachable block (ram,0x0bf0d0) */
/* WARNING: Removing unreachable block (ram,0x0be626) */
/* WARNING: Removing unreachable block (ram,0x0be61e) */
/* WARNING: Removing unreachable block (ram,0x0be62a) */
/* WARNING: Removing unreachable block (ram,0x0bf0ec) */
/* WARNING: Removing unreachable block (ram,0x0bf102) */
/* WARNING: Removing unreachable block (ram,0x0be63c) */
/* WARNING: Removing unreachable block (ram,0x0be644) */
/* WARNING: Removing unreachable block (ram,0x0be648) */
/* WARNING: Removing unreachable block (ram,0x0bf10a) */
/* WARNING: Removing unreachable block (ram,0x0bf10e) */
/* WARNING: Removing unreachable block (ram,0x0bf120) */
/* WARNING: Removing unreachable block (ram,0x0be65a) */
/* WARNING: Removing unreachable block (ram,0x0be662) */
/* WARNING: Removing unreachable block (ram,0x0be666) */
/* WARNING: Removing unreachable block (ram,0x0bf128) */
/* WARNING: Removing unreachable block (ram,0x0bf12c) */
/* WARNING: Removing unreachable block (ram,0x0bf13e) */
/* WARNING: Removing unreachable block (ram,0x0be678) */
/* WARNING: Removing unreachable block (ram,0x0be680) */
/* WARNING: Removing unreachable block (ram,0x0be684) */
/* WARNING: Removing unreachable block (ram,0x0bf146) */
/* WARNING: Removing unreachable block (ram,0x0bf14a) */
/* WARNING: Removing unreachable block (ram,0x0bf15c) */
/* WARNING: Removing unreachable block (ram,0x0be69c) */
/* WARNING: Removing unreachable block (ram,0x0bf164) */
/* WARNING: Removing unreachable block (ram,0x0bf168) */
/* WARNING: Removing unreachable block (ram,0x0bf17a) */
/* WARNING: Removing unreachable block (ram,0x0be6b8) */
/* WARNING: Removing unreachable block (ram,0x0bf182) */
/* WARNING: Removing unreachable block (ram,0x0bf186) */
/* WARNING: Removing unreachable block (ram,0x0bf198) */
/* WARNING: Removing unreachable block (ram,0x0be6ce) */
/* WARNING: Removing unreachable block (ram,0x0be6d6) */
/* WARNING: Removing unreachable block (ram,0x0be6da) */
/* WARNING: Removing unreachable block (ram,0x0bf1a0) */
/* WARNING: Removing unreachable block (ram,0x0bf1a4) */
/* WARNING: Removing unreachable block (ram,0x0be6f4) */
/* WARNING: Removing unreachable block (ram,0x0be70a) */
/* WARNING: Removing unreachable block (ram,0x0be712) */
/* WARNING: Removing unreachable block (ram,0x0be716) */
/* WARNING: Removing unreachable block (ram,0x0be730) */
/* WARNING: Removing unreachable block (ram,0x0be746) */
/* WARNING: Removing unreachable block (ram,0x0be74e) */
/* WARNING: Removing unreachable block (ram,0x0be752) */
/* Main OBD-II processor for Modes $01 (live PIDs & masks), $02 (freeze frame), $03 (stored DTCs),
   $04 (clear), $07 (pending DTCs) */

void obd_modes_01_04_07_proc
               (ushort param_1,byte param_2,ushort param_3,ushort param_4,ushort unaff_00000000)

{
  byte bVar1;
  short sVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  undefined1 uVar9;
  char cVar10;
  ushort uVar11;
  undefined2 uVar12;
  
  if (unaff_00000000 < 0x100) {
    DAT_00e1b3 = (char)unaff_00000000;
  }
  else {
    DAT_00e1b3 = 0xff;
  }
  v_obd_resp_start = param_1 + param_2;
  v_obd_resp_len = 0;
  v_obd_resp_ptr = param_1 + param_2;
  uVar12 = v_obd_resp_start;
  *(undefined2 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = uVar12;
  DAT_00e1b6 = 0;
  DAT_00e1b7 = 0;
  DAT_00e1c1 = 0;
  DAT_00e1b5 = 0;
  uVar12 = 0;
  switch(*(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000)) {
  case 1:
    if (((1 < param_2) && (param_2 < 8)) && (0x22 < unaff_00000000)) {
      DAT_00e1b8 = 1;
      while( true ) {
        bVar1 = DAT_00e1b8;
        bVar3 = DAT_00e1b8;
        if (param_2 == bVar3 || param_2 < bVar1) break;
        bVar1 = DAT_00e1b8;
        cVar10 = *(char *)((uint3)(param_1 + bVar1 & 0x3fff) + 0xf0000);
        if (cVar10 == '\0') {
          if ((DAT_0f1d58 & 1) == 0) {
            uVar9 = 0xfb;
          }
          else {
            uVar9 = 0xff;
          }
          DAT_00e1cc = uVar9;
          if ((DAT_0f1d58 & 2) == 0) {
            uVar9 = 0xfd;
          }
          else {
            uVar9 = 0xff;
          }
          DAT_00e1cd = uVar9;
          DAT_00e1ce = 0xfe;
          DAT_00e1cf = 0x7f;
          if (c_obd_pid_mask_opt == '\0') {
            uVar9 = 0xbf;
          }
          else {
            uVar9 = 0xff;
          }
          DAT_00e1d0 = uVar9;
          if (DAT_0f1d58 == 0) {
            uVar9 = 0xdf;
          }
          else {
            uVar9 = 0xff;
          }
          DAT_00e1d1 = uVar9;
          if ((DAT_0f1d58 & 1) == 0) {
            uVar9 = 0xef;
          }
          else {
            uVar9 = 0xff;
          }
          DAT_00e1d3 = uVar9;
          if ((DAT_0f1d58 & 2) == 0) {
            uVar9 = 0xf7;
          }
          else {
            uVar9 = 0xff;
          }
          DAT_00e1d4 = uVar9;
          DAT_00e1d5 = 0xfb;
          DAT_00e1d6 = 0xfd;
          DAT_00e1d7 = 0xfe;
          DAT_00e1d8 = 0x7f;
          DAT_00e1d9 = 0xbf;
          DAT_00e1da = 0xdf;
          if (DAT_0f1d59 == '\0') {
            uVar9 = 0xf7;
          }
          else {
            uVar9 = 0xff;
          }
          DAT_00e1d2 = uVar9;
          bVar1 = DAT_00e1cc;
          bVar3 = DAT_00e1cd;
          bVar4 = DAT_00e1ce;
          DAT_00e1be = DAT_0f1c26 & bVar1 & bVar3 & bVar4 & 0xbe;
          bVar1 = DAT_00e1cf;
          DAT_00e1bd = DAT_0f1c27 & bVar1 & 0x1f;
          bVar1 = DAT_00e1d0;
          bVar3 = DAT_00e1d1;
          bVar4 = DAT_00e1d3;
          bVar5 = DAT_00e1d4;
          bVar6 = DAT_00e1d5;
          bVar7 = DAT_00e1d6;
          bVar8 = DAT_00e1d7;
          DAT_00e1bc = DAT_0f1c28 & bVar1 & bVar3 & bVar4 & bVar5 & bVar6 & bVar7 & bVar8 & 0xb8;
          bVar3 = DAT_00e1d8;
          bVar4 = DAT_00e1d9;
          bVar5 = DAT_00e1da;
          bVar1 = DAT_00e1d2;
          DAT_00e1bb = DAT_0f1c29 & bVar3 & bVar4 & bVar5 & bVar1 & 0x11;
          obd_resp_append_be(0xe1bb,4,1,0);
        }
        else if (cVar10 == '\x01') {
          if ((DAT_0f1c26 & 0x80) != 0) {
            uVar9 = obd_pid01_mil_dtc_cnt();
            DAT_00e1be = uVar9;
            obd_rdy_byte_b(0xe1bd);
            obd_rdy_byte_c(0xe1bc);
            obd_rdy_byte_d(0xe1bb);
            obd_resp_append_be(0xe1bb,4,1,1);
          }
        }
        else if (cVar10 == '\x03') {
          if ((DAT_0f1c26 & 0x20) != 0) {
            uVar11 = obd_pid_read_scale(1,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bc = (char)uVar12;
            DAT_00e1cb = 2;
            DAT_00e1bb = 0;
            obd_resp_append_be(0xe1bb,2,1,3);
          }
        }
        else if (cVar10 == '\x04') {
          if ((DAT_0f1c26 & 0x10) != 0) {
            uVar11 = obd_pid_read_scale(2,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            obd_resp_append_be(0xe1bb,1,1,4);
          }
        }
        else if (cVar10 == '\x05') {
          if ((DAT_0f1c26 & 8) != 0) {
            uVar11 = obd_pid_read_scale(3,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            obd_resp_append_be(0xe1bb,1,1,5);
          }
        }
        else if (cVar10 == '\x06') {
          if (((DAT_0f1c26 & 4) != 0) && ((DAT_0f1d58 & 1) != 0)) {
            uVar11 = obd_pid_read_scale(4,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bc = (char)uVar12;
            DAT_00e1cb = 1;
            uVar9 = DAT_00e1bc;
            DAT_00e1bb = uVar9;
            obd_resp_append_be(0xe1bb,1,1,6);
          }
        }
        else if (cVar10 == '\a') {
          if (((DAT_0f1c26 & 2) != 0) && ((DAT_0f1d58 & 2) != 0)) {
            uVar11 = obd_pid_read_scale(5,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bc = (char)uVar12;
            DAT_00e1cb = 1;
            uVar9 = DAT_00e1bc;
            DAT_00e1bb = uVar9;
            obd_resp_append_be(0xe1bb,1,1,7);
          }
        }
        else if (cVar10 == '\f') {
          if ((DAT_0f1c27 & 0x10) != 0) {
            uVar11 = obd_pid_read_scale(6,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            DAT_00e1bc = (char)((ushort)uVar12 >> 8);
            obd_resp_append_be(0xe1bb,2,1,0xc);
          }
        }
        else if (cVar10 == '\r') {
          if ((DAT_0f1c27 & 8) != 0) {
            uVar11 = obd_pid_read_scale(7,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            obd_resp_append_be(0xe1bb,1,1,0xd);
          }
        }
        else if (cVar10 == '\x0e') {
          if ((DAT_0f1c27 & 4) != 0) {
            uVar11 = obd_pid_read_scale(8,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            obd_resp_append_be(0xe1bb,1,1,0xe);
          }
        }
        else if (cVar10 == '\x0f') {
          if ((DAT_0f1c27 & 2) != 0) {
            uVar11 = obd_pid_read_scale(9,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            obd_resp_append_be(0xe1bb,1,1,0xf);
          }
        }
        else if (cVar10 == '\x10') {
          if ((DAT_0f1c27 & 1) != 0) {
            uVar11 = obd_pid_read_scale(10,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            DAT_00e1bc = (char)((ushort)uVar12 >> 8);
            obd_resp_append_be(0xe1bb,2,1,0x10);
          }
        }
        else if (cVar10 == '\x11') {
          if ((DAT_0f1c28 & 0x80) != 0) {
            uVar11 = obd_pid_read_scale(0xb,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            obd_resp_append_be(0xe1bb,1,1,0x11);
          }
        }
        else if (cVar10 == '\x13') {
          if (DAT_0f1d58 != 0) {
            DAT_00e1bb = DAT_0f1d58 & 3;
            obd_resp_append_be(0xe1bb,1,1,0x13);
          }
        }
        else if (cVar10 == '\x14') {
          if (((DAT_0f1c28 & 0x10) != 0) && ((DAT_0f1d58 & 1) != 0)) {
            uVar11 = obd_pid_read_scale(0xc,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bc = (char)uVar12;
            DAT_00e1cb = 2;
            uVar11 = obd_pid_read_scale(0xd,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            uVar9 = DAT_00e1cb;
            obd_resp_append_be(0xe1bb,uVar9,1,0x14);
          }
        }
        else if (cVar10 == '\x15') {
          if (((DAT_0f1c28 & 8) != 0) && ((DAT_0f1d58 & 2) != 0)) {
            uVar11 = obd_pid_read_scale(0xe,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bc = (char)uVar12;
            DAT_00e1cb = 2;
            DAT_00e1bb = 0xff;
            obd_resp_append_be(0xe1bb,2,1,0x15);
          }
        }
        else if (cVar10 == '\x1c') {
          if ((DAT_0f1c29 & 0x10) != 0) {
            obd_fuel_sys_status_fmt(DAT_0f1d3c,0xe1bb);
            obd_resp_append_be(0xe1bb,1,1,0x1c);
          }
        }
        else if (cVar10 == ' ') {
          if ((DAT_0f1c29 & 1) != 0) {
            if ((DAT_0f1d58 & 1) == 0) {
              uVar9 = 0xef;
            }
            else {
              uVar9 = 0xff;
            }
            DAT_00e1db = uVar9;
            if ((DAT_0f1d58 & 2) == 0) {
              uVar9 = 0xf7;
            }
            else {
              uVar9 = 0xff;
            }
            DAT_00e1dc = uVar9;
            DAT_00e1dd = 0xfb;
            DAT_00e1de = 0xfd;
            DAT_00e1df = 0xfe;
            DAT_00e1e0 = 0x7f;
            DAT_00e1e1 = 0xbf;
            DAT_00e1e2 = 0xdf;
            if ((DAT_0f1d58 & 1) == 0) {
              uVar9 = 0xef;
            }
            else {
              uVar9 = 0xff;
            }
            DAT_00e1e3 = uVar9;
            if ((DAT_0f1d58 & 2) == 0) {
              uVar9 = 0xf7;
            }
            else {
              uVar9 = 0xff;
            }
            DAT_00e1e4 = uVar9;
            DAT_00e1e5 = 0xfb;
            DAT_00e1e6 = 0xfd;
            DAT_00e1e7 = 0xfe;
            DAT_00e1e8 = 0x7f;
            DAT_00e1e9 = 0xbf;
            DAT_00e1ea = 0xdf;
            bVar1 = DAT_00e1db;
            bVar3 = DAT_00e1dc;
            bVar4 = DAT_00e1dd;
            bVar5 = DAT_00e1de;
            bVar6 = DAT_00e1df;
            DAT_00e1be = DAT_0f1c2a & bVar1 & bVar3 & bVar4 & bVar5 & bVar6 & 0x80;
            bVar1 = DAT_00e1e0;
            bVar3 = DAT_00e1e1;
            bVar4 = DAT_00e1e2;
            DAT_00e1bd = DAT_0f1c2b & bVar1 & bVar3 & bVar4 & 6;
            bVar1 = DAT_00e1e3;
            bVar3 = DAT_00e1e4;
            bVar4 = DAT_00e1e5;
            bVar5 = DAT_00e1e6;
            bVar6 = DAT_00e1e7;
            DAT_00e1bc = DAT_0f1c2c & bVar1 & bVar3 & bVar4 & bVar5 & bVar6 & 0x20;
            bVar1 = DAT_00e1e8;
            bVar3 = DAT_00e1e9;
            bVar4 = DAT_00e1ea;
            DAT_00e1bb = DAT_0f1c2d & bVar1 & bVar3 & bVar4 & 0x15;
            obd_resp_append_be(0xe1bb,4,1,0x20);
          }
        }
        else if (cVar10 == '!') {
          if ((DAT_0f1c2a & 0x80) != 0) {
            uVar11 = obd_pid_read_scale(0xf,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            DAT_00e1bc = (char)((ushort)uVar12 >> 8);
          }
          obd_resp_append_be(0xe1bb,2,1,0x21);
        }
        else if (cVar10 == '.') {
          if ((DAT_0f1c2b & 4) != 0) {
            uVar11 = obd_pid_read_scale(0x10,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            obd_resp_append_be(0xe1bb,1,1,0x2e);
          }
        }
        else if (cVar10 == '/') {
          if ((DAT_0f1c2b & 2) != 0) {
            uVar11 = obd_pid_read_scale(0x11,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            obd_resp_append_be(0xe1bb,1,1,0x2f);
          }
        }
        else if (cVar10 == '3') {
          if ((DAT_0f1c2c & 0x20) != 0) {
            uVar11 = obd_pid_read_scale(0x12,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            obd_resp_append_be(0xe1bb,1,1,0x33);
          }
        }
        else if (cVar10 == '<') {
          if ((DAT_0f1c2d & 0x10) != 0) {
            uVar11 = obd_pid_read_scale(0x13,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            DAT_00e1bc = (char)((ushort)uVar12 >> 8);
            obd_resp_append_be(0xe1bb,2,1,0x3c);
          }
        }
        else if (cVar10 == '>') {
          if ((DAT_0f1c2d & 4) != 0) {
            uVar11 = obd_pid_read_scale(0x14,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            DAT_00e1bc = (char)((ushort)uVar12 >> 8);
            obd_resp_append_be(0xe1bb,2,1,0x3e);
          }
        }
        else if (cVar10 == '@') {
          if ((DAT_0f1c2d & 1) != 0) {
            DAT_00e1be = DAT_0f1c2e & 0x54;
            DAT_00e1bd = 0;
            DAT_00e1bc = 0;
            DAT_00e1bb = 0;
            obd_resp_append_be(0xe1bb,4,1,0x40);
          }
        }
        else if (cVar10 == 'B') {
          if ((DAT_0f1c2e & 0x40) != 0) {
            uVar11 = obd_pid_read_scale(0x15,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            DAT_00e1bc = (char)((ushort)uVar12 >> 8);
            obd_resp_append_be(0xe1bb,2,1,0x42);
          }
        }
        else if (cVar10 == 'D') {
          if ((DAT_0f1c2e & 0x10) != 0) {
            uVar11 = obd_pid_read_scale(0x16,uVar12);
            uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
            DAT_00e1bb = (char)uVar12;
            DAT_00e1bc = (char)((ushort)uVar12 >> 8);
            obd_resp_append_be(0xe1bb,2,1,0x44);
          }
        }
        else if ((cVar10 == 'F') && ((DAT_0f1c2e & 4) != 0)) {
          uVar11 = obd_pid_read_scale(0x17,uVar12);
          uVar12 = *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
          DAT_00e1bb = (char)uVar12;
          obd_resp_append_be(0xe1bb,1,1,0x46);
        }
        cVar10 = DAT_00e1b8;
        DAT_00e1b8 = cVar10 + '\x01';
      }
    }
    uVar12 = v_obd_resp_start;
    obd_nrc_write(uVar12);
    break;
  case 2:
    if (((2 < param_2) && (param_2 < 8)) && (0x15 < unaff_00000000)) {
      DAT_00e1b8 = 1;
      uVar9 = *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
      DAT_00e1c2 = uVar9;
      DAT_00e1b0 = 1;
      obd_freeze_frame_read(uVar9);
      while( true ) {
        bVar1 = DAT_00e1b8;
        bVar3 = DAT_00e1b8;
        if (param_2 == bVar3 || param_2 < bVar1) break;
        bVar1 = DAT_00e1b8;
        bVar1 = *(byte *)((uint3)(param_1 + bVar1 & 0x3fff) + 0xf0000);
        if (bVar1 < 0x11) {
                    /* WARNING: Could not recover jumptable at 0x0bea5c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)((uint3)*(ushort *)((ushort)bVar1 * 2 + 0x7082 & 0x3fff) | 0xb0000))();
          return;
        }
        cVar10 = DAT_00e1b8;
        DAT_00e1b8 = cVar10 + '\x02';
        bVar1 = DAT_00e1b8;
        uVar11 = param_1 + 1 + (ushort)bVar1;
        cVar10 = DAT_00e1c2;
        if (*(char *)((uint3)(uVar11 & 0x3fff) + 0xf0000) != cVar10) {
          DAT_00e1c2 = *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
          DAT_00e1b0 = 1;
          uVar9 = DAT_00e1c2;
          obd_freeze_frame_read(uVar9);
        }
      }
    }
    uVar12 = v_obd_resp_start;
    obd_nrc_write(uVar12);
    break;
  case 3:
    if ((param_2 == 1) && (9 < unaff_00000000)) {
      uVar11 = v_obd_resp_ptr;
      sVar2 = v_obd_resp_ptr;
      v_obd_resp_ptr = sVar2 + 1;
      *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0xf0000) = 0x43;
      uVar12 = v_obd_resp_ptr;
      obd_mode03_read_dtcs(uVar12,unaff_00000000 - 1 & 0xff,0xe1b4);
    }
    break;
  case 4:
    if ((param_2 == 1) && (3 < unaff_00000000)) {
      cVar10 = obd_mode04_clear_dtcs();
      if (cVar10 == '\"') {
        obd_nrc_latch(0x22,4);
      }
      else {
        uVar11 = v_obd_resp_ptr;
        sVar2 = v_obd_resp_ptr;
        v_obd_resp_ptr = sVar2 + 1;
        *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0xf0000) = 0x44;
        v_obd_resp_len = 1;
        DAT_00e1b5 = 1;
      }
    }
    uVar12 = v_obd_resp_start;
    obd_nrc_write(uVar12);
    break;
  case 7:
    if ((param_2 == 1) && (9 < unaff_00000000)) {
      uVar11 = v_obd_resp_ptr;
      sVar2 = v_obd_resp_ptr;
      v_obd_resp_ptr = sVar2 + 1;
      *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0xf0000) = 0x47;
      uVar12 = v_obd_resp_ptr;
      obd_mode07_read_dtcs(uVar12,unaff_00000000 - 1 & 0xff,0xe1b4,0);
    }
  }
  uVar9 = v_obd_resp_len;
  *(undefined1 *)((uint3)(param_4 & 0x3fff) + 0xf0000) = uVar9;
  return;
}


/* ---- disassembly ----
0be0d2  mov [-r0],r15
0be0d4  mov [-r0],r14
0be0d6  mov [-r0],r9
0be0d8  mov [-r0],r8
0be0da  mov [-r0],r7
0be0dc  mov [-r0],r6
0be0de  sub r0,#0x2
0be0e0  mov r7,r13
0be0e2  mov r8,r12
0be0e4  mov r9,[r0+#0xe]
0be0e8  cmp r9,#0xff
0be0ec  jmpr cc_ULE,0x0be0f4
0be0ee  movb 0xe1b3,0xff1e
0be0f2  jmpr cc_UC,0x0be0fa
0be0f4  LAB_0be0f4: mov r4,r9
0be0f6  movb 0xe1b3,RL4
0be0fa  LAB_0be0fa: movbz r4,RL7
0be0fc  mov r1,r8
0be0fe  add r1,r4
0be100  mov 0xcdda,r1
0be104  movb 0xe1b4,0xff1c
0be108  mov 0xcdd8,r1
0be10c  mov r4,0xcdda
0be110  mov r5,[r0+#0xa]
0be114  mov [r5],r4
0be116  movb 0xe1b6,0xff1c
0be11a  movb 0xe1b7,0xff1c
0be11e  movb 0xe1c1,0xff1c
0be122  movb 0xe1b5,0xff1c
0be126  mov r4,#0x0
0be128  mov [r0],r4
0be12a  movb RL4,[r8]
0be12c  subb RL4,#0x1
0be12e  cmpb RL4,#0x6
0be130  jmpa cc_UGT,0x0bf258
0be134  movbz r4,RL4
0be136  shl r4,#0x1
0be138  add r4,#0x7074
0be13c  mov r4,[r4]
0be13e  switchD: jmpi cc_UC,[r4]
0be140  caseD_1: movbz r4,RL7
0be142  cmp r4,#0x1
0be144  jmpa cc_SLE,0x0bf250
0be148  cmpb RL7,#0x7
0be14a  jmpa cc_UGT,0x0bf250
0be14e  cmp r9,#0x23
0be152  jmpa cc_C,0x0bf250
0be156  movb RL4,#0x1
0be158  movb 0xe1b8,RL4
0be15c  jmpa cc_UC,0x0bf248
0be160  LAB_0be160: movbz r4,0xe1b8
0be164  mov r5,r8
0be166  add r5,r4
0be168  movb RL4,[r5]
0be16a  cmpb RL4,#0x0
0be16c  jmpa cc_EQ,0x0bf016
0be170  cmpb RL4,#0x1
0be172  jmpr cc_EQ,0x0be23e
0be174  cmpb RL4,#0x3
0be176  jmpa cc_EQ,0x0be27e
0be17a  cmpb RL4,#0x4
0be17c  jmpa cc_EQ,0x0be2b4
0be180  cmpb RL4,#0x5
0be182  jmpa cc_EQ,0x0be2e0
0be186  cmpb RL4,#0x6
0be188  jmpa cc_EQ,0x0be30c
0be18c  cmpb RL4,#0x7
0be18e  jmpa cc_EQ,0x0be350
0be192  cmpb RL4,#0xc
0be196  jmpa cc_EQ,0x0be394
0be19a  cmpb RL4,#0xd
0be19e  jmpa cc_EQ,0x0be3c8
0be1a2  cmpb RL4,#0xe
0be1a6  jmpa cc_EQ,0x0be3f4
0be1aa  cmpb RL4,#0xf
0be1ae  jmpa cc_EQ,0x0be41e
0be1b2  cmpb RL4,#0x10
0be1b6  jmpa cc_EQ,0x0be448
0be1ba  cmpb RL4,#0x11
0be1be  jmpa cc_EQ,0x0be47c
0be1c2  cmpb RL4,#0x13
0be1c6  jmpa cc_EQ,0x0be4aa
0be1ca  cmpb RL4,#0x14
0be1ce  jmpa cc_EQ,0x0be4ce
0be1d2  cmpb RL4,#0x15
0be1d6  jmpa cc_EQ,0x0be51c
0be1da  cmpb RL4,#0x1c
0be1de  jmpa cc_EQ,0x0be560
0be1e2  cmpb RL4,#0x20
0be1e6  jmpa cc_EQ,0x0be58e
0be1ea  cmpb RL4,#0x21
0be1ee  jmpa cc_EQ,0x0be800
0be1f2  cmpb RL4,#0x2e
0be1f6  jmpa cc_EQ,0x0be834
0be1fa  cmpb RL4,#0x2f
0be1fe  jmpa cc_EQ,0x0be862
0be202  cmpb RL4,#0x33
0be206  jmpa cc_EQ,0x0be890
0be20a  cmpb RL4,#0x3c
0be20e  jmpa cc_EQ,0x0be8c0
0be212  cmpb RL4,#0x3e
0be216  jmpa cc_EQ,0x0be8f8
0be21a  cmpb RL4,#0x40
0be21e  jmpa cc_EQ,0x0be92e
0be222  cmpb RL4,#0x42
0be226  jmpa cc_EQ,0x0be96c
0be22a  cmpb RL4,#0x44
0be22e  jmpa cc_EQ,0x0be9a4
0be232  cmpb RL4,#0x46
0be236  jmpa cc_EQ,0x0be9dc
0be23a  jmpa cc_UC,0x0bf244
0be23e  LAB_0be23e: movbz r4,0x1c26
0be242  and r4,#0x80
0be246  cmp r4,#0x0
0be248  jmpa cc_EQ,0x0bf244
0be24c  calls 0x0bda94
0be250  movb 0xe1be,RL4
0be254  mov r12,#0xe1bd
0be258  calls 0x0bdac8
0be25c  mov r12,#0xe1bc
0be260  calls 0x0bdaf2
0be264  mov r12,#0xe1bb
0be268  calls 0x0bdb1c
0be26c  mov r12,#0xe1bb
0be270  mov r13,#0x4
0be272  mov r14,#0x1
0be274  mov r15,#0x1
0be276  calls 0x0bf2e8
0be27a  jmpa cc_UC,0x0bf244
0be27e  LAB_0be27e: movbz r4,0x1c26
0be282  and r4,#0x20
0be286  cmp r4,#0x0
0be288  jmpa cc_EQ,0x0bf244
0be28c  mov r12,#0x1
0be28e  calls 0x0bd784
0be292  mov [r0],[r4]
0be294  movb 0xe1bc,[r0]
0be298  movb RL4,#0x2
0be29a  movb 0xe1cb,RL4
0be29e  movb 0xe1bb,0xff1c
0be2a2  mov r12,#0xe1bb
0be2a6  mov r13,#0x2
0be2a8  mov r14,#0x1
0be2aa  mov r15,#0x3
0be2ac  calls 0x0bf2e8
0be2b0  jmpa cc_UC,0x0bf244
0be2b4  LAB_0be2b4: movbz r4,0x1c26
0be2b8  and r4,#0x10
0be2bc  cmp r4,#0x0
0be2be  jmpa cc_EQ,0x0bf244
0be2c2  mov r12,#0x2
0be2c4  calls 0x0bd784
0be2c8  mov [r0],[r4]
0be2ca  movb 0xe1bb,[r0]
0be2ce  mov r12,#0xe1bb
0be2d2  mov r13,#0x1
0be2d4  mov r14,#0x1
0be2d6  mov r15,#0x4
0be2d8  calls 0x0bf2e8
0be2dc  jmpa cc_UC,0x0bf244
0be2e0  LAB_0be2e0: movbz r4,0x1c26
0be2e4  and r4,#0x8
0be2e8  cmp r4,#0x0
0be2ea  jmpa cc_EQ,0x0bf244
0be2ee  mov r12,#0x3
0be2f0  calls 0x0bd784
0be2f4  mov [r0],[r4]
0be2f6  movb 0xe1bb,[r0]
0be2fa  mov r12,#0xe1bb
0be2fe  mov r13,#0x1
0be300  mov r14,#0x1
0be302  mov r15,#0x5
0be304  calls 0x0bf2e8
0be308  jmpa cc_UC,0x0bf244
0be30c  LAB_0be30c: movb RL4,0x1c26
0be310  andb RL4,#0x4
0be312  cmpb RL4,#0x0
0be314  jmpa cc_EQ,0x0bf244
0be318  movb RL4,0x1d58
0be31c  andb RL4,#0x1
0be31e  cmpb RL4,#0x0
0be320  jmpa cc_EQ,0x0bf244
0be324  mov r12,#0x4
0be326  calls 0x0bd784
0be32a  mov [r0],[r4]
0be32c  movb 0xe1bc,[r0]
0be330  movb RL4,#0x1
0be332  movb 0xe1cb,RL4
0be336  movb RL5,0xe1bc
0be33a  movb 0xe1bb,RL5
0be33e  mov r12,#0xe1bb
0be342  mov r13,#0x1
0be344  mov r14,#0x1
0be346  mov r15,#0x6
0be348  calls 0x0bf2e8
0be34c  jmpa cc_UC,0x0bf244
0be350  LAB_0be350: movb RL4,0x1c26
0be354  andb RL4,#0x2
0be356  cmpb RL4,#0x0
0be358  jmpa cc_EQ,0x0bf244
0be35c  movb RL4,0x1d58
0be360  andb RL4,#0x2
0be362  cmpb RL4,#0x0
0be364  jmpa cc_EQ,0x0bf244
0be368  mov r12,#0x5
0be36a  calls 0x0bd784
0be36e  mov [r0],[r4]
0be370  movb 0xe1bc,[r0]
0be374  movb RL4,#0x1
0be376  movb 0xe1cb,RL4
0be37a  movb RL5,0xe1bc
0be37e  movb 0xe1bb,RL5
0be382  mov r12,#0xe1bb
0be386  mov r13,#0x1
0be388  mov r14,#0x1
0be38a  mov r15,#0x7
0be38c  calls 0x0bf2e8
0be390  jmpa cc_UC,0x0bf244
0be394  LAB_0be394: movbz r4,0x1c27
0be398  and r4,#0x10
0be39c  cmp r4,#0x0
0be39e  jmpa cc_EQ,0x0bf244
0be3a2  mov r12,#0x6
0be3a4  calls 0x0bd784
0be3a8  mov [r0],[r4]
0be3aa  movb 0xe1bb,[r0]
0be3ae  movb RL4,[r0+#0x1]
0be3b2  movb 0xe1bc,RL4
0be3b6  mov r12,#0xe1bb
0be3ba  mov r13,#0x2
0be3bc  mov r14,#0x1
0be3be  mov r15,#0xc
0be3c0  calls 0x0bf2e8
0be3c4  jmpa cc_UC,0x0bf244
0be3c8  LAB_0be3c8: movbz r4,0x1c27
0be3cc  and r4,#0x8
0be3d0  cmp r4,#0x0
0be3d2  jmpa cc_EQ,0x0bf244
0be3d6  mov r12,#0x7
0be3d8  calls 0x0bd784
0be3dc  mov [r0],[r4]
0be3de  movb 0xe1bb,[r0]
0be3e2  mov r12,#0xe1bb
0be3e6  mov r13,#0x1
0be3e8  mov r14,#0x1
0be3ea  mov r15,#0xd
0be3ec  calls 0x0bf2e8
0be3f0  jmpa cc_UC,0x0bf244
0be3f4  LAB_0be3f4: movbz r4,0x1c27
0be3f8  and r4,#0x4
0be3fa  cmp r4,#0x0
0be3fc  jmpa cc_EQ,0x0bf244
0be400  mov r12,#0x8
0be402  calls 0x0bd784
0be406  mov [r0],[r4]
0be408  movb 0xe1bb,[r0]
0be40c  mov r12,#0xe1bb
0be410  mov r13,#0x1
0be412  mov r14,#0x1
0be414  mov r15,#0xe
0be416  calls 0x0bf2e8
0be41a  jmpa cc_UC,0x0bf244
0be41e  LAB_0be41e: movbz r4,0x1c27
0be422  and r4,#0x2
0be424  cmp r4,#0x0
0be426  jmpa cc_EQ,0x0bf244
0be42a  mov r12,#0x9
0be42c  calls 0x0bd784
0be430  mov [r0],[r4]
0be432  movb 0xe1bb,[r0]
0be436  mov r12,#0xe1bb
0be43a  mov r13,#0x1
0be43c  mov r14,#0x1
0be43e  mov r15,#0xf
0be440  calls 0x0bf2e8
0be444  jmpa cc_UC,0x0bf244
0be448  LAB_0be448: movbz r4,0x1c27
0be44c  and r4,#0x1
0be44e  cmp r4,#0x0
0be450  jmpa cc_EQ,0x0bf244
0be454  mov r12,#0xa
0be456  calls 0x0bd784
0be45a  mov [r0],[r4]
0be45c  movb 0xe1bb,[r0]
0be460  movb RL4,[r0+#0x1]
0be464  movb 0xe1bc,RL4
0be468  mov r12,#0xe1bb
0be46c  mov r13,#0x2
0be46e  mov r14,#0x1
0be470  mov r15,#0x10
0be474  calls 0x0bf2e8
0be478  jmpa cc_UC,0x0bf244
0be47c  LAB_0be47c: movbz r4,0x1c28
0be480  and r4,#0x80
0be484  cmp r4,#0x0
0be486  jmpa cc_EQ,0x0bf244
0be48a  mov r12,#0xb
0be48c  calls 0x0bd784
0be490  mov [r0],[r4]
0be492  movb 0xe1bb,[r0]
0be496  mov r12,#0xe1bb
0be49a  mov r13,#0x1
0be49c  mov r14,#0x1
0be49e  mov r15,#0x11
0be4a2  calls 0x0bf2e8
0be4a6  jmpa cc_UC,0x0bf244
0be4aa  LAB_0be4aa: movb RL4,0x1d58
0be4ae  cmpb RL4,#0x0
0be4b0  jmpa cc_EQ,0x0bf244
0be4b4  andb RL4,#0x3
0be4b6  movb 0xe1bb,RL4
0be4ba  mov r12,#0xe1bb
0be4be  mov r13,#0x1
0be4c0  mov r14,#0x1
0be4c2  mov r15,#0x13
0be4c6  calls 0x0bf2e8
0be4ca  jmpa cc_UC,0x0bf244
0be4ce  LAB_0be4ce: movb RL4,0x1c28
0be4d2  andb RL4,#0x10
0be4d6  cmpb RL4,#0x0
0be4d8  jmpa cc_EQ,0x0bf244
0be4dc  movb RL4,0x1d58
0be4e0  andb RL4,#0x1
0be4e2  cmpb RL4,#0x0
0be4e4  jmpa cc_EQ,0x0bf244
0be4e8  mov r12,#0xc
0be4ea  calls 0x0bd784
0be4ee  mov [r0],[r4]
0be4f0  movb 0xe1bc,[r0]
0be4f4  movb RL4,#0x2
0be4f6  movb 0xe1cb,RL4
0be4fa  mov r12,#0xd
0be4fc  calls 0x0bd784
0be500  mov [r0],[r4]
0be502  movb 0xe1bb,[r0]
0be506  mov r12,#0xe1bb
0be50a  movbz r13,0xe1cb
0be50e  mov r14,#0x1
0be510  mov r15,#0x14
0be514  calls 0x0bf2e8
0be518  jmpa cc_UC,0x0bf244
0be51c  LAB_0be51c: movb RL4,0x1c28
0be520  andb RL4,#0x8
0be524  cmpb RL4,#0x0
0be526  jmpa cc_EQ,0x0bf244
0be52a  movb RL4,0x1d58
0be52e  andb RL4,#0x2
0be530  cmpb RL4,#0x0
0be532  jmpa cc_EQ,0x0bf244
0be536  mov r12,#0xe
0be538  calls 0x0bd784
0be53c  mov [r0],[r4]
0be53e  movb 0xe1bc,[r0]
0be542  movb RL4,#0x2
0be544  movb 0xe1cb,RL4
0be548  movb 0xe1bb,0xff1e
0be54c  mov r12,#0xe1bb
0be550  movbz r13,RL4
0be552  mov r14,#0x1
0be554  mov r15,#0x15
0be558  calls 0x0bf2e8
0be55c  jmpa cc_UC,0x0bf244
0be560  LAB_0be560: movbz r4,0x1c29
0be564  and r4,#0x10
0be568  cmp r4,#0x0
0be56a  jmpa cc_EQ,0x0bf244
0be56e  movbz r12,0x1d3c
0be572  mov r13,#0xe1bb
0be576  calls 0x0bdb3c
0be57a  mov r12,#0xe1bb
0be57e  mov r13,#0x1
0be580  mov r14,#0x1
0be582  mov r15,#0x1c
0be586  calls 0x0bf2e8
0be58a  jmpa cc_UC,0x0bf244
0be58e  LAB_0be58e: movbz r4,0x1c29
0be592  and r4,#0x1
0be594  cmp r4,#0x0
0be596  jmpa cc_EQ,0x0bf244
0be59a  movb RL1,0x1d58
0be59e  andb RL1,#0x1
0be5a0  cmpb RL1,#0x0
0be5a2  jmpr cc_NE,0x0be5ae
0be5a4  jmpr cc_UC,0x0be5a6
0be5a6  LAB_0be5a6: movb RL4,#0x0
0be5a8  cmpb RL4,#0x0
0be5aa  jmpr cc_NE,0x0be5ae
0be5ac  jmpr cc_UC,0x0be5b4
0be5ae  LAB_0be5ae: movb RL4,#0xff
0be5b2  jmpr cc_UC,0x0be5b8
0be5b4  LAB_0be5b4: movb RL4,#0xef
0be5b8  LAB_0be5b8: movb 0xe1db,RL4
0be5bc  movb RL2,0x1d58
0be5c0  andb RL2,#0x2
0be5c2  cmpb RL2,#0x0
0be5c4  jmpr cc_NE,0x0be5d0
0be5c6  jmpr cc_UC,0x0be5c8
0be5c8  LAB_0be5c8: movb RL4,#0x0
0be5ca  cmpb RL4,#0x0
0be5cc  jmpr cc_NE,0x0be5d0
0be5ce  jmpr cc_UC,0x0be5d6
0be5d0  LAB_0be5d0: movb RL4,#0xff
0be5d4  jmpr cc_UC,0x0be5da
0be5d6  LAB_0be5d6: movb RL4,#0xf7
0be5da  LAB_0be5da: movb 0xe1dc,RL4
0be5de  movb RL5,#0x0
0be5e0  cmpb RL5,#0x0
0be5e2  jmpr cc_NE,0x0be5ee
0be5e4  jmpr cc_UC,0x0be5e6
0be5e6  LAB_0be5e6: movb RL4,#0x0
0be5e8  cmpb RL4,#0x0
0be5ea  jmpr cc_NE,0x0be5ee
0be5ec  jmpr cc_UC,0x0be5f4
0be5ee  LAB_0be5ee: movb RL4,#0xff
0be5f2  jmpr cc_UC,0x0be5f8
0be5f4  LAB_0be5f4: movb RL4,#0xfb
0be5f8  LAB_0be5f8: movb 0xe1dd,RL4
0be5fc  movb RL5,#0x0
0be5fe  cmpb RL5,#0x0
0be600  jmpr cc_NE,0x0be60c
0be602  jmpr cc_UC,0x0be604
0be604  LAB_0be604: movb RL4,#0x0
0be606  cmpb RL4,#0x0
0be608  jmpr cc_NE,0x0be60c
0be60a  jmpr cc_UC,0x0be612
0be60c  LAB_0be60c: movb RL4,#0xff
0be610  jmpr cc_UC,0x0be616
0be612  LAB_0be612: movb RL4,#0xfd
0be616  LAB_0be616: movb 0xe1de,RL4
0be61a  movb RL5,#0x0
0be61c  cmpb RL5,#0x0
0be61e  jmpr cc_NE,0x0be62a
0be620  jmpr cc_UC,0x0be622
0be622  LAB_0be622: movb RL4,#0x0
0be624  cmpb RL4,#0x0
0be626  jmpr cc_NE,0x0be62a
0be628  jmpr cc_UC,0x0be630
0be62a  LAB_0be62a: movb RL4,#0xff
0be62e  jmpr cc_UC,0x0be634
0be630  LAB_0be630: movb RL4,#0xfe
0be634  LAB_0be634: movb 0xe1df,RL4
0be638  movb RL5,#0x0
0be63a  cmpb RL5,#0x0
0be63c  jmpr cc_NE,0x0be648
0be63e  jmpr cc_UC,0x0be640
0be640  LAB_0be640: movb RL4,#0x0
0be642  cmpb RL4,#0x0
0be644  jmpr cc_NE,0x0be648
0be646  jmpr cc_UC,0x0be64e
0be648  LAB_0be648: movb RL4,#0xff
0be64c  jmpr cc_UC,0x0be652
0be64e  LAB_0be64e: movb RL4,#0x7f
0be652  LAB_0be652: movb 0xe1e0,RL4
0be656  movb RL5,#0x0
0be658  cmpb RL5,#0x0
0be65a  jmpr cc_NE,0x0be666
0be65c  jmpr cc_UC,0x0be65e
0be65e  LAB_0be65e: movb RL4,#0x0
0be660  cmpb RL4,#0x0
0be662  jmpr cc_NE,0x0be666
0be664  jmpr cc_UC,0x0be66c
0be666  LAB_0be666: movb RL4,#0xff
0be66a  jmpr cc_UC,0x0be670
0be66c  LAB_0be66c: movb RL4,#0xbf
0be670  LAB_0be670: movb 0xe1e1,RL4
0be674  movb RL5,#0x0
0be676  cmpb RL5,#0x0
0be678  jmpr cc_NE,0x0be684
0be67a  jmpr cc_UC,0x0be67c
0be67c  LAB_0be67c: movb RL4,#0x0
0be67e  cmpb RL4,#0x0
0be680  jmpr cc_NE,0x0be684
0be682  jmpr cc_UC,0x0be68a
0be684  LAB_0be684: movb RL4,#0xff
0be688  jmpr cc_UC,0x0be68e
0be68a  LAB_0be68a: movb RL4,#0xdf
0be68e  LAB_0be68e: movb 0xe1e2,RL4
0be692  cmpb RL1,#0x0
0be694  jmpr cc_NE,0x0be6a0
0be696  jmpr cc_UC,0x0be698
0be698  LAB_0be698: movb RL4,#0x0
0be69a  cmpb RL4,#0x0
0be69c  jmpr cc_NE,0x0be6a0
0be69e  jmpr cc_UC,0x0be6a6
0be6a0  LAB_0be6a0: movb RL4,#0xff
0be6a4  jmpr cc_UC,0x0be6aa
0be6a6  LAB_0be6a6: movb RL4,#0xef
0be6aa  LAB_0be6aa: movb 0xe1e3,RL4
0be6ae  cmpb RL2,#0x0
0be6b0  jmpr cc_NE,0x0be6bc
0be6b2  jmpr cc_UC,0x0be6b4
0be6b4  LAB_0be6b4: movb RL4,#0x0
0be6b6  cmpb RL4,#0x0
0be6b8  jmpr cc_NE,0x0be6bc
0be6ba  jmpr cc_UC,0x0be6c2
0be6bc  LAB_0be6bc: movb RL4,#0xff
0be6c0  jmpr cc_UC,0x0be6c6
0be6c2  LAB_0be6c2: movb RL4,#0xf7
0be6c6  LAB_0be6c6: movb 0xe1e4,RL4
0be6ca  movb RL5,#0x0
0be6cc  cmpb RL5,#0x0
0be6ce  jmpr cc_NE,0x0be6da
0be6d0  jmpr cc_UC,0x0be6d2
0be6d2  LAB_0be6d2: movb RL4,#0x0
0be6d4  cmpb RL4,#0x0
0be6d6  jmpr cc_NE,0x0be6da
0be6d8  jmpr cc_UC,0x0be6e0
0be6da  LAB_0be6da: movb RL4,#0xff
0be6de  jmpr cc_UC,0x0be6e4
0be6e0  LAB_0be6e0: movb RL4,#0xfb
0be6e4  LAB_0be6e4: movb 0xe1e5,RL4
0be6e8  movb RL5,#0x0
0be6ea  cmpb RL5,#0x0
0be6ec  jmpr cc_NE,0x0be6f8
0be6ee  jmpr cc_UC,0x0be6f0
0be6f0  LAB_0be6f0: movb RL4,#0x0
0be6f2  cmpb RL4,#0x0
0be6f4  jmpr cc_NE,0x0be6f8
0be6f6  jmpr cc_UC,0x0be6fe
0be6f8  LAB_0be6f8: movb RL4,#0xff
0be6fc  jmpr cc_UC,0x0be702
0be6fe  LAB_0be6fe: movb RL4,#0xfd
0be702  LAB_0be702: movb 0xe1e6,RL4
0be706  movb RL5,#0x0
0be708  cmpb RL5,#0x0
0be70a  jmpr cc_NE,0x0be716
0be70c  jmpr cc_UC,0x0be70e
0be70e  LAB_0be70e: movb RL4,#0x0
0be710  cmpb RL4,#0x0
0be712  jmpr cc_NE,0x0be716
0be714  jmpr cc_UC,0x0be71c
0be716  LAB_0be716: movb RL4,#0xff
0be71a  jmpr cc_UC,0x0be720
0be71c  LAB_0be71c: movb RL4,#0xfe
0be720  LAB_0be720: movb 0xe1e7,RL4
0be724  movb RL5,#0x0
0be726  cmpb RL5,#0x0
0be728  jmpr cc_NE,0x0be734
0be72a  jmpr cc_UC,0x0be72c
0be72c  LAB_0be72c: movb RL4,#0x0
0be72e  cmpb RL4,#0x0
0be730  jmpr cc_NE,0x0be734
0be732  jmpr cc_UC,0x0be73a
0be734  LAB_0be734: movb RL4,#0xff
0be738  jmpr cc_UC,0x0be73e
0be73a  LAB_0be73a: movb RL4,#0x7f
0be73e  LAB_0be73e: movb 0xe1e8,RL4
0be742  movb RL5,#0x0
0be744  cmpb RL5,#0x0
0be746  jmpr cc_NE,0x0be752
0be748  jmpr cc_UC,0x0be74a
0be74a  LAB_0be74a: movb RL4,#0x0
0be74c  cmpb RL4,#0x0
0be74e  jmpr cc_NE,0x0be752
0be750  jmpr cc_UC,0x0be758
0be752  LAB_0be752: movb RL4,#0xff
0be756  jmpr cc_UC,0x0be75c
0be758  LAB_0be758: movb RL4,#0xbf
0be75c  LAB_0be75c: movb 0xe1e9,RL4
0be760  movb RL5,#0x0
0be762  cmpb RL5,#0x0
0be764  jmpr cc_NE,0x0be770
0be766  jmpr cc_UC,0x0be768
0be768  LAB_0be768: movb RL4,#0x0
0be76a  cmpb RL4,#0x0
0be76c  jmpr cc_NE,0x0be770
0be76e  jmpr cc_UC,0x0be776
0be770  LAB_0be770: movb RL4,#0xff
0be774  jmpr cc_UC,0x0be77a
0be776  LAB_0be776: movb RL4,#0xdf
0be77a  LAB_0be77a: movb 0xe1ea,RL4
0be77e  movb RL5,0x1c2a
0be782  andb RL5,0xe1db
0be786  andb RL5,0xe1dc
0be78a  andb RL5,0xe1dd
0be78e  andb RL5,0xe1de
0be792  andb RL5,0xe1df
0be796  andb RL5,#0x80
0be79a  movb 0xe1be,RL5
0be79e  movb RL3,0x1c2b
0be7a2  andb RL3,0xe1e0
0be7a6  andb RL3,0xe1e1
0be7aa  andb RL3,0xe1e2
0be7ae  andb RL3,#0x6
0be7b0  movb 0xe1bd,RL3
0be7b4  movb RL2,0x1c2c
0be7b8  andb RL2,0xe1e3
0be7bc  andb RL2,0xe1e4
0be7c0  andb RL2,0xe1e5
0be7c4  andb RL2,0xe1e6
0be7c8  andb RL2,0xe1e7
0be7cc  andb RL2,#0x20
0be7d0  movb 0xe1bc,RL2
0be7d4  movb RL1,0x1c2d
0be7d8  andb RL1,0xe1e8
0be7dc  andb RL1,0xe1e9
0be7e0  andb RL1,0xe1ea
0be7e4  andb RL1,#0x15
0be7e8  movb 0xe1bb,RL1
0be7ec  mov r12,#0xe1bb
0be7f0  mov r13,#0x4
0be7f2  mov r14,#0x1
0be7f4  mov r15,#0x20
0be7f8  calls 0x0bf2e8
0be7fc  jmpa cc_UC,0x0bf244
0be800  LAB_0be800: movbz r4,0x1c2a
0be804  and r4,#0x80
0be808  cmp r4,#0x0
0be80a  jmpr cc_EQ,0x0be820
0be80c  mov r12,#0xf
0be80e  calls 0x0bd784
0be812  mov [r0],[r4]
0be814  movb 0xe1bb,[r0]
0be818  movb RL4,[r0+#0x1]
0be81c  movb 0xe1bc,RL4
0be820  LAB_0be820: mov r12,#0xe1bb
0be824  mov r13,#0x2
0be826  mov r14,#0x1
0be828  mov r15,#0x21
0be82c  calls 0x0bf2e8
0be830  jmpa cc_UC,0x0bf244
0be834  LAB_0be834: movbz r4,0x1c2b
0be838  and r4,#0x4
0be83a  cmp r4,#0x0
0be83c  jmpa cc_EQ,0x0bf244
0be840  mov r12,#0x10
0be844  calls 0x0bd784
0be848  mov [r0],[r4]
0be84a  movb 0xe1bb,[r0]
0be84e  mov r12,#0xe1bb
0be852  mov r13,#0x1
0be854  mov r14,#0x1
0be856  mov r15,#0x2e
0be85a  calls 0x0bf2e8
0be85e  jmpa cc_UC,0x0bf244
0be862  LAB_0be862: movbz r4,0x1c2b
0be866  and r4,#0x2
0be868  cmp r4,#0x0
0be86a  jmpa cc_EQ,0x0bf244
0be86e  mov r12,#0x11
0be872  calls 0x0bd784
0be876  mov [r0],[r4]
0be878  movb 0xe1bb,[r0]
0be87c  mov r12,#0xe1bb
0be880  mov r13,#0x1
0be882  mov r14,#0x1
0be884  mov r15,#0x2f
0be888  calls 0x0bf2e8
0be88c  jmpa cc_UC,0x0bf244
0be890  LAB_0be890: movbz r4,0x1c2c
0be894  and r4,#0x20
0be898  cmp r4,#0x0
0be89a  jmpa cc_EQ,0x0bf244
0be89e  mov r12,#0x12
0be8a2  calls 0x0bd784
0be8a6  mov [r0],[r4]
0be8a8  movb 0xe1bb,[r0]
0be8ac  mov r12,#0xe1bb
0be8b0  mov r13,#0x1
0be8b2  mov r14,#0x1
0be8b4  mov r15,#0x33
0be8b8  calls 0x0bf2e8
0be8bc  jmpa cc_UC,0x0bf244
0be8c0  LAB_0be8c0: movbz r4,0x1c2d
0be8c4  and r4,#0x10
0be8c8  cmp r4,#0x0
0be8ca  jmpa cc_EQ,0x0bf244
0be8ce  mov r12,#0x13
0be8d2  calls 0x0bd784
0be8d6  mov [r0],[r4]
0be8d8  movb 0xe1bb,[r0]
0be8dc  movb RL4,[r0+#0x1]
0be8e0  movb 0xe1bc,RL4
0be8e4  mov r12,#0xe1bb
0be8e8  mov r13,#0x2
0be8ea  mov r14,#0x1
0be8ec  mov r15,#0x3c
0be8f0  calls 0x0bf2e8
0be8f4  jmpa cc_UC,0x0bf244
0be8f8  LAB_0be8f8: movbz r4,0x1c2d
0be8fc  and r4,#0x4
0be8fe  cmp r4,#0x0
0be900  jmpa cc_EQ,0x0bf244
0be904  mov r12,#0x14
0be908  calls 0x0bd784
0be90c  mov [r0],[r4]
0be90e  movb 0xe1bb,[r0]
0be912  movb RL4,[r0+#0x1]
0be916  movb 0xe1bc,RL4
0be91a  mov r12,#0xe1bb
0be91e  mov r13,#0x2
0be920  mov r14,#0x1
0be922  mov r15,#0x3e
0be926  calls 0x0bf2e8
0be92a  jmpa cc_UC,0x0bf244
0be92e  LAB_0be92e: movbz r4,0x1c2d
0be932  and r4,#0x1
0be934  cmp r4,#0x0
0be936  jmpa cc_EQ,0x0bf244
0be93a  movb RL4,0x1c2e
0be93e  andb RL4,#0x54
0be942  movb 0xe1be,RL4
0be946  movb RL5,#0x0
0be948  movb 0xe1bd,RL5
0be94c  movb RL3,#0x0
0be94e  movb 0xe1bc,RL3
0be952  movb RL2,#0x0
0be954  movb 0xe1bb,RL2
0be958  mov r12,#0xe1bb
0be95c  mov r13,#0x4
0be95e  mov r14,#0x1
0be960  mov r15,#0x40
0be964  calls 0x0bf2e8
0be968  jmpa cc_UC,0x0bf244
0be96c  LAB_0be96c: movbz r4,0x1c2e
0be970  and r4,#0x40
0be974  cmp r4,#0x0
0be976  jmpa cc_EQ,0x0bf244
0be97a  mov r12,#0x15
0be97e  calls 0x0bd784
0be982  mov [r0],[r4]
0be984  movb 0xe1bb,[r0]
0be988  movb RL4,[r0+#0x1]
0be98c  movb 0xe1bc,RL4
0be990  mov r12,#0xe1bb
0be994  mov r13,#0x2
0be996  mov r14,#0x1
0be998  mov r15,#0x42
0be99c  calls 0x0bf2e8
0be9a0  jmpa cc_UC,0x0bf244
0be9a4  LAB_0be9a4: movbz r4,0x1c2e
0be9a8  and r4,#0x10
0be9ac  cmp r4,#0x0
0be9ae  jmpa cc_EQ,0x0bf244
0be9b2  mov r12,#0x16
0be9b6  calls 0x0bd784
0be9ba  mov [r0],[r4]
0be9bc  movb 0xe1bb,[r0]
0be9c0  movb RL4,[r0+#0x1]
0be9c4  movb 0xe1bc,RL4
0be9c8  mov r12,#0xe1bb
0be9cc  mov r13,#0x2
0be9ce  mov r14,#0x1
0be9d0  mov r15,#0x44
0be9d4  calls 0x0bf2e8
0be9d8  jmpa cc_UC,0x0bf244
0be9dc  LAB_0be9dc: movbz r4,0x1c2e
0be9e0  and r4,#0x4
0be9e2  cmp r4,#0x0
0be9e4  jmpa cc_EQ,0x0bf244
0be9e8  mov r12,#0x17
0be9ec  calls 0x0bd784
0be9f0  mov [r0],[r4]
0be9f2  movb 0xe1bb,[r0]
0be9f6  mov r12,#0xe1bb
0be9fa  mov r13,#0x1
0be9fc  mov r14,#0x1
0be9fe  mov r15,#0x46
0bea02  calls 0x0bf2e8
0bea06  jmpa cc_UC,0x0bf244
0bea0a  caseD_2: movbz r4,RL7
0bea0c  cmp r4,#0x3
0bea0e  jmpa cc_SLT,0x0bef62
0bea12  cmpb RL7,#0x7
0bea14  jmpa cc_UGT,0x0bef62
0bea18  cmp r9,#0x16
0bea1c  jmpa cc_C,0x0bef62
0bea20  movb RL4,#0x1
0bea22  movb 0xe1b8,RL4
0bea26  movb RL5,[r8+#0x2]
0bea2a  movb 0xe1c2,RL5
0bea2e  movb RL3,#0x1
0bea30  movb 0xe1b0,RL3
0bea34  movbz r12,RL5
0bea36  calls 0x0bd734
0bea3a  movb RL6,RL4
0bea3c  jmpa cc_UC,0x0bef5a
0bea40  LAB_0bea40: movbz r4,0xe1b8
0bea44  mov r5,r8
0bea46  add r5,r4
0bea48  movb RL4,[r5]
0bea4a  cmpb RL4,#0x10
0bea4e  jmpa cc_UGT,0x0bef2e
0bea52  movbz r4,RL4
0bea54  shl r4,#0x1
0bea56  add r4,#0x7082
0bea5a  mov r4,[r4]
0bea5c  jmpi cc_UC,[r4]
0bef2e  LAB_0bef2e: movb RL4,#0x2
0bef30  addb 0xe1b8,RL4
0bef34  mov r1,r8
0bef36  add r1,#0x1
0bef38  movbz r4,0xe1b8
0bef3c  add r1,r4
0bef3e  movb RL4,[r1]
0bef40  cmpb RL4,0xe1c2
0bef44  jmpr cc_EQ,0x0bef5a
0bef46  movb 0xe1c2,[r1]
0bef4a  movb RL4,#0x1
0bef4c  movb 0xe1b0,RL4
0bef50  movbz r12,0xe1c2
0bef54  calls 0x0bd734
0bef58  movb RL6,RL4
0bef5a  LAB_0bef5a: cmpb RL7,0xe1b8
0bef5e  jmpa cc_UGT,0x0bea40
0bef62  LAB_0bef62: mov r12,0xcdda
0bef66  calls 0x0bf26e
0bef6a  jmpa cc_UC,0x0bf258
0bef6e  caseD_3: cmpb RL7,#0x1
0bef70  jmpa cc_NE,0x0bf258
0bef74  cmp r9,#0xa
0bef78  jmpa cc_C,0x0bf258
0bef7c  movb RL4,#0x43
0bef80  mov r5,0xcdd8
0bef84  sub 0xcdd8,0xff1e
0bef88  movb [r5],RL4
0bef8a  mov r12,0xcdd8
0bef8e  mov r4,r9
0bef90  sub r4,#0x1
0bef92  movbz r13,RL4
0bef94  mov r14,#0xe1b4
0bef98  calls 0x0bd9aa
0bef9c  jmpa cc_UC,0x0bf258
0befa0  caseD_4: cmpb RL7,#0x1
0befa2  jmpr cc_NE,0x0befd8
0befa4  cmp r9,#0x4
0befa6  jmpr cc_C,0x0befd8
0befa8  calls 0x0bda08
0befac  cmpb RL4,#0x22
0befb0  jmpr cc_NE,0x0befbe
0befb2  mov r12,#0x22
0befb6  mov r13,#0x4
0befb8  calls 0x0bf2b8
0befbc  jmpr cc_UC,0x0befd8
0befbe  LAB_0befbe: movb RL4,#0x44
0befc2  mov r5,0xcdd8
0befc6  sub 0xcdd8,0xff1e
0befca  movb [r5],RL4
0befcc  movb RL4,#0x1
0befce  movb 0xe1b4,RL4
0befd2  movb RL5,#0x1
0befd4  movb 0xe1b5,RL5
0befd8  LAB_0befd8: mov r12,0xcdda
0befdc  calls 0x0bf26e
0befe0  jmpa cc_UC,0x0bf258
0befe4  caseD_7: cmpb RL7,#0x1
0befe6  jmpa cc_NE,0x0bf258
0befea  cmp r9,#0xa
0befee  jmpa cc_C,0x0bf258
0beff2  movb RL4,#0x47
0beff6  mov r5,0xcdd8
0beffa  sub 0xcdd8,0xff1e
0beffe  movb [r5],RL4
0bf000  mov r12,0xcdd8
0bf004  mov r4,r9
0bf006  sub r4,#0x1
0bf008  movbz r13,RL4
0bf00a  mov r14,#0xe1b4
0bf00e  calls 0x0bda36
0bf012  jmpa cc_UC,0x0bf258
0bf016  LAB_0bf016: movb RL1,0x1d58
0bf01a  andb RL1,#0x1
0bf01c  cmpb RL1,#0x0
0bf01e  jmpr cc_NE,0x0bf02a
0bf020  jmpr cc_UC,0x0bf022
0bf022  LAB_0bf022: movb RL4,#0x0
0bf024  cmpb RL4,#0x0
0bf026  jmpr cc_NE,0x0bf02a
0bf028  jmpr cc_UC,0x0bf030
0bf02a  LAB_0bf02a: movb RL4,#0xff
0bf02e  jmpr cc_UC,0x0bf034
0bf030  LAB_0bf030: movb RL4,#0xfb
0bf034  LAB_0bf034: movb 0xe1cc,RL4
0bf038  movb RL2,0x1d58
0bf03c  andb RL2,#0x2
0bf03e  cmpb RL2,#0x0
0bf040  jmpr cc_NE,0x0bf04c
0bf042  jmpr cc_UC,0x0bf044
0bf044  LAB_0bf044: movb RL4,#0x0
0bf046  cmpb RL4,#0x0
0bf048  jmpr cc_NE,0x0bf04c
0bf04a  jmpr cc_UC,0x0bf052
0bf04c  LAB_0bf04c: movb RL4,#0xff
0bf050  jmpr cc_UC,0x0bf056
0bf052  LAB_0bf052: movb RL4,#0xfd
0bf056  LAB_0bf056: movb 0xe1cd,RL4
0bf05a  movb RL5,#0x0
0bf05c  cmpb RL5,#0x0
0bf05e  jmpr cc_NE,0x0bf06a
0bf060  jmpr cc_UC,0x0bf062
0bf062  LAB_0bf062: movb RL4,#0x0
0bf064  cmpb RL4,#0x0
0bf066  jmpr cc_NE,0x0bf06a
0bf068  jmpr cc_UC,0x0bf070
0bf06a  LAB_0bf06a: movb RL4,#0xff
0bf06e  jmpr cc_UC,0x0bf074
0bf070  LAB_0bf070: movb RL4,#0xfe
0bf074  LAB_0bf074: movb 0xe1ce,RL4
0bf078  movb RL5,#0x0
0bf07a  cmpb RL5,#0x0
0bf07c  jmpr cc_NE,0x0bf088
0bf07e  jmpr cc_UC,0x0bf080
0bf080  LAB_0bf080: movb RL4,#0x0
0bf082  cmpb RL4,#0x0
0bf084  jmpr cc_NE,0x0bf088
0bf086  jmpr cc_UC,0x0bf08e
0bf088  LAB_0bf088: movb RL4,#0xff
0bf08c  jmpr cc_UC,0x0bf092
0bf08e  LAB_0bf08e: movb RL4,#0x7f
0bf092  LAB_0bf092: movb 0xe1cf,RL4
0bf096  movb RL5,0x22d0
0bf09a  cmpb RL5,#0x0
0bf09c  jmpr cc_EQ,0x0bf0a6
0bf09e  jmpr cc_UC,0x0bf0a0
0bf0a0  LAB_0bf0a0: movb RL4,#0xff
0bf0a4  jmpr cc_UC,0x0bf0aa
0bf0a6  LAB_0bf0a6: movb RL4,#0xbf
0bf0aa  LAB_0bf0aa: movb 0xe1d0,RL4
0bf0ae  movb RL5,0x1d58
0bf0b2  cmpb RL5,#0x0
0bf0b4  jmpr cc_EQ,0x0bf0be
0bf0b6  jmpr cc_UC,0x0bf0b8
0bf0b8  LAB_0bf0b8: movb RL4,#0xff
0bf0bc  jmpr cc_UC,0x0bf0c2
0bf0be  LAB_0bf0be: movb RL4,#0xdf
0bf0c2  LAB_0bf0c2: movb 0xe1d1,RL4
0bf0c6  cmpb RL1,#0x0
0bf0c8  jmpr cc_NE,0x0bf0d4
0bf0ca  jmpr cc_UC,0x0bf0cc
0bf0cc  LAB_0bf0cc: movb RL4,#0x0
0bf0ce  cmpb RL4,#0x0
0bf0d0  jmpr cc_NE,0x0bf0d4
0bf0d2  jmpr cc_UC,0x0bf0da
0bf0d4  LAB_0bf0d4: movb RL4,#0xff
0bf0d8  jmpr cc_UC,0x0bf0de
0bf0da  LAB_0bf0da: movb RL4,#0xef
0bf0de  LAB_0bf0de: movb 0xe1d3,RL4
0bf0e2  cmpb RL2,#0x0
0bf0e4  jmpr cc_NE,0x0bf0f0
0bf0e6  jmpr cc_UC,0x0bf0e8
0bf0e8  LAB_0bf0e8: movb RL4,#0x0
0bf0ea  cmpb RL4,#0x0
0bf0ec  jmpr cc_NE,0x0bf0f0
0bf0ee  jmpr cc_UC,0x0bf0f6
0bf0f0  LAB_0bf0f0: movb RL4,#0xff
0bf0f4  jmpr cc_UC,0x0bf0fa
0bf0f6  LAB_0bf0f6: movb RL4,#0xf7
0bf0fa  LAB_0bf0fa: movb 0xe1d4,RL4
0bf0fe  movb RL5,#0x0
0bf100  cmpb RL5,#0x0
0bf102  jmpr cc_NE,0x0bf10e
0bf104  jmpr cc_UC,0x0bf106
0bf106  LAB_0bf106: movb RL4,#0x0
0bf108  cmpb RL4,#0x0
0bf10a  jmpr cc_NE,0x0bf10e
0bf10c  jmpr cc_UC,0x0bf114
0bf10e  LAB_0bf10e: movb RL4,#0xff
0bf112  jmpr cc_UC,0x0bf118
0bf114  LAB_0bf114: movb RL4,#0xfb
0bf118  LAB_0bf118: movb 0xe1d5,RL4
0bf11c  movb RL5,#0x0
0bf11e  cmpb RL5,#0x0
0bf120  jmpr cc_NE,0x0bf12c
0bf122  jmpr cc_UC,0x0bf124
0bf124  LAB_0bf124: movb RL4,#0x0
0bf126  cmpb RL4,#0x0
0bf128  jmpr cc_NE,0x0bf12c
0bf12a  jmpr cc_UC,0x0bf132
0bf12c  LAB_0bf12c: movb RL4,#0xff
0bf130  jmpr cc_UC,0x0bf136
0bf132  LAB_0bf132: movb RL4,#0xfd
0bf136  LAB_0bf136: movb 0xe1d6,RL4
0bf13a  movb RL5,#0x0
0bf13c  cmpb RL5,#0x0
0bf13e  jmpr cc_NE,0x0bf14a
0bf140  jmpr cc_UC,0x0bf142
0bf142  LAB_0bf142: movb RL4,#0x0
0bf144  cmpb RL4,#0x0
0bf146  jmpr cc_NE,0x0bf14a
0bf148  jmpr cc_UC,0x0bf150
0bf14a  LAB_0bf14a: movb RL4,#0xff
0bf14e  jmpr cc_UC,0x0bf154
0bf150  LAB_0bf150: movb RL4,#0xfe
0bf154  LAB_0bf154: movb 0xe1d7,RL4
0bf158  movb RL5,#0x0
0bf15a  cmpb RL5,#0x0
0bf15c  jmpr cc_NE,0x0bf168
0bf15e  jmpr cc_UC,0x0bf160
0bf160  LAB_0bf160: movb RL4,#0x0
0bf162  cmpb RL4,#0x0
0bf164  jmpr cc_NE,0x0bf168
0bf166  jmpr cc_UC,0x0bf16e
0bf168  LAB_0bf168: movb RL4,#0xff
0bf16c  jmpr cc_UC,0x0bf172
0bf16e  LAB_0bf16e: movb RL4,#0x7f
0bf172  LAB_0bf172: movb 0xe1d8,RL4
0bf176  movb RL5,#0x0
0bf178  cmpb RL5,#0x0
0bf17a  jmpr cc_NE,0x0bf186
0bf17c  jmpr cc_UC,0x0bf17e
0bf17e  LAB_0bf17e: movb RL4,#0x0
0bf180  cmpb RL4,#0x0
0bf182  jmpr cc_NE,0x0bf186
0bf184  jmpr cc_UC,0x0bf18c
0bf186  LAB_0bf186: movb RL4,#0xff
0bf18a  jmpr cc_UC,0x0bf190
0bf18c  LAB_0bf18c: movb RL4,#0xbf
0bf190  LAB_0bf190: movb 0xe1d9,RL4
0bf194  movb RL5,#0x0
0bf196  cmpb RL5,#0x0
0bf198  jmpr cc_NE,0x0bf1a4
0bf19a  jmpr cc_UC,0x0bf19c
0bf19c  LAB_0bf19c: movb RL4,#0x0
0bf19e  cmpb RL4,#0x0
0bf1a0  jmpr cc_NE,0x0bf1a4
0bf1a2  jmpr cc_UC,0x0bf1aa
0bf1a4  LAB_0bf1a4: movb RL4,#0xff
0bf1a8  jmpr cc_UC,0x0bf1ae
0bf1aa  LAB_0bf1aa: movb RL4,#0xdf
0bf1ae  LAB_0bf1ae: movb 0xe1da,RL4
0bf1b2  movb RL5,0x1d59
0bf1b6  cmpb RL5,#0x0
0bf1b8  jmpr cc_EQ,0x0bf1c2
0bf1ba  jmpr cc_UC,0x0bf1bc
0bf1bc  LAB_0bf1bc: movb RL4,#0xff
0bf1c0  jmpr cc_UC,0x0bf1c6
0bf1c2  LAB_0bf1c2: movb RL4,#0xf7
0bf1c6  LAB_0bf1c6: movb 0xe1d2,RL4
0bf1ca  movb RL5,0x1c26
0bf1ce  andb RL5,0xe1cc
0bf1d2  andb RL5,0xe1cd
0bf1d6  andb RL5,0xe1ce
0bf1da  andb RL5,#0xbe
0bf1de  movb 0xe1be,RL5
0bf1e2  movb RL3,0x1c27
0bf1e6  andb RL3,0xe1cf
0bf1ea  andb RL3,#0x1f
0bf1ee  movb 0xe1bd,RL3
0bf1f2  movb RL2,0x1c28
0bf1f6  andb RL2,0xe1d0
0bf1fa  andb RL2,0xe1d1
0bf1fe  andb RL2,0xe1d3
0bf202  andb RL2,0xe1d4
0bf206  andb RL2,0xe1d5
0bf20a  andb RL2,0xe1d6
0bf20e  andb RL2,0xe1d7
0bf212  andb RL2,#0xb8
0bf216  movb 0xe1bc,RL2
0bf21a  movb RL1,0x1c29
0bf21e  andb RL1,0xe1d8
0bf222  andb RL1,0xe1d9
0bf226  andb RL1,0xe1da
0bf22a  andb RL1,0xe1d2
0bf22e  andb RL1,#0x11
0bf232  movb 0xe1bb,RL1
0bf236  mov r12,#0xe1bb
0bf23a  mov r13,#0x4
0bf23c  mov r14,#0x1
0bf23e  mov r15,#0x0
0bf240  calls 0x0bf2e8
0bf244  LAB_0bf244: subb 0xe1b8,0xff1e
0bf248  LAB_0bf248: cmpb RL7,0xe1b8
0bf24c  jmpa cc_UGT,0x0be160
0bf250  LAB_0bf250: mov r12,0xcdda
0bf254  calls 0x0bf26e
0bf258  caseD_5: mov r4,[r0+#0xc]
0bf25c  movb [r4],0xe1b4
0bf260  add r0,#0x2
0bf262  mov r6,[r0+]
0bf264  mov r7,[r0+]
0bf266  mov r8,[r0+]
0bf268  mov r9,[r0+]
0bf26a  add r0,#0x4
0bf26c  rets
*/
