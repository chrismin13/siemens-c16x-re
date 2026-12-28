// can_rx_488 @ 0b149e  (1660 bytes)

/* CAN 0x488 rx from the immobiliser side. Single frame 07 66 b2 b3 r0..r3 = start response (r ==
   cipher result 0xCCC5..8 -> 0xCCA3 = 0xA5 release). With engine stopped (0xFDBE.0), $3B frames 10
   30 3B <type> c0..c3 + 21..26: 0x61 verify (code + whole block compared), 0x63 learn (accepted
   only if 0xCCF2&3 or boot 0x3D00 == 0xFF; then imm_load_secret_block), single frame 0x6C export
   (code check -> imm_tx_490). Responses on 0x490. See notes/16 */

void can_rx_488(void)

{
  char cVar1;
  ushort uVar2;
  
  DAT_00c790 = v_can_tx_buf;
  if (v_can_tx_buf == 0x10) {
    DAT_00c793 = DAT_00d127;
  }
  else if ((v_can_tx_buf & 0xf0) == 0) {
    if (DAT_00d125 == 'f') {
      DAT_00c793 = 0x66;
    }
    else {
      DAT_00c793 = DAT_00d126;
    }
  }
  if (DAT_00c793 == 0x61) {
    if ((v_eng_flags & 1) != 0) {
      switch(v_can_tx_buf & 0xf) {
      case 0:
        if (v_can_tx_buf == 0x10) {
          if (DAT_00d125 == '0') {
            c_misf_adapt_dis_hi_m = DAT_00d128;
            c_cut_ramp_max_rpm32 = DAT_00d129;
            c_revlim_overheat_rpm32 = DAT_00d12a;
            c_thr_adapt_max_rpm32 = DAT_00d12b;
            DAT_00d14e = 0xc283;
            v_can_flags = v_can_flags | 8;
            DAT_00c792 = 0x20;
            cVar1 = imm_diag_write_check(0xc27f);
            if (cVar1 == '\0') {
              v_diag_resp_req = v_diag_resp_req | 2;
            }
          }
          else {
            v_diag_resp_req = v_diag_resp_req | 1;
            DAT_00c792 = 0;
          }
          DAT_00f60e = 0;
          return;
        }
        break;
      case 1:
        if (DAT_00c792 + 1 == (ushort)v_can_tx_buf) {
          if ((DAT_00d125 != DAT_00ccec._1_1_) || (DAT_00d126 != (byte)DAT_00ccec)) {
            v_diag_resp_req = v_diag_resp_req | 0x10;
          }
          uVar2 = 3;
          do {
            if ((&v_can_tx_buf)[uVar2] != (&DAT_00cc81)[0xe - uVar2]) {
              v_diag_resp_req = v_diag_resp_req | 0x10;
            }
            uVar2 = uVar2 + 1;
          } while (uVar2 < 8);
          DAT_00c792 = v_can_tx_buf;
          return;
        }
        break;
      case 2:
        if (DAT_00c792 + 1 == (ushort)v_can_tx_buf) {
          uVar2 = 1;
          do {
            if ((&v_can_tx_buf)[uVar2] != (&DAT_00cc81)[7 - uVar2]) {
              v_diag_resp_req = v_diag_resp_req | 0x10;
            }
            uVar2 = uVar2 + 1;
          } while (uVar2 < 8);
          DAT_00c792 = v_can_tx_buf;
          return;
        }
        break;
      case 3:
        if (DAT_00c792 + 1 == (ushort)v_can_tx_buf) {
          uVar2 = 1;
          do {
            if ((&v_can_tx_buf)[uVar2] != (&DAT_00cc8d)[0xc - uVar2]) {
              v_diag_resp_req = v_diag_resp_req | 0x10;
            }
            uVar2 = uVar2 + 1;
          } while (uVar2 < 8);
          DAT_00c792 = v_can_tx_buf;
          return;
        }
        break;
      case 4:
        if (DAT_00c792 + 1 == (ushort)v_can_tx_buf) {
          uVar2 = 1;
          do {
            if ((&v_can_tx_buf)[uVar2] != (&DAT_00cc8d)[5 - uVar2]) {
              v_diag_resp_req = v_diag_resp_req | 0x10;
            }
            uVar2 = uVar2 + 1;
          } while (uVar2 < 6);
          if ((DAT_00d12a == DAT_00ccbc) && (DAT_00d12b == DAT_00ccbb)) {
            DAT_00c792 = v_can_tx_buf;
            return;
          }
          DAT_00c792 = v_can_tx_buf;
          v_diag_resp_req = v_diag_resp_req | 0x10;
          return;
        }
        break;
      case 5:
        if (DAT_00c792 + 1 == (ushort)v_can_tx_buf) {
          uVar2 = 1;
          do {
            if ((&v_can_tx_buf)[uVar2] != (&DAT_00ccad)[0xe - uVar2]) {
              v_diag_resp_req = v_diag_resp_req | 0x10;
            }
            uVar2 = uVar2 + 1;
          } while (uVar2 < 8);
          DAT_00c792 = v_can_tx_buf;
          return;
        }
        break;
      case 6:
        if (DAT_00c792 + 1 == (ushort)v_can_tx_buf) {
          uVar2 = 1;
          do {
            if ((&v_can_tx_buf)[uVar2] != (&DAT_00ccad)[7 - uVar2]) {
              v_diag_resp_req = v_diag_resp_req | 0x10;
            }
            uVar2 = uVar2 + 1;
          } while (uVar2 < 8);
          if (v_diag_resp_req == 0) {
            v_diag_resp_req = 0x20;
          }
          diag_send_resp_3b_ae(v_diag_resp_req);
          imm_queue_tx_480();
          DAT_00c792 = 0xff;
          return;
        }
        break;
      default:
        v_diag_resp_req = v_diag_resp_req | 0x100;
        goto LAB_0b1b0c;
      }
      DAT_00c792 = 0;
      v_diag_resp_req = v_diag_resp_req | 0x100;
      goto LAB_0b1afc;
    }
  }
  else if (DAT_00c793 == 99) {
    if ((v_eng_flags & 1) != 0) {
      switch(v_can_tx_buf & 0xf) {
      case 0:
        if (v_can_tx_buf == 0x10) {
          if ((DAT_00d125 == '0') && (DAT_00d127 == 99)) {
            c_misf_adapt_dis_hi_m = DAT_00d128;
            c_cut_ramp_max_rpm32 = DAT_00d129;
            c_revlim_overheat_rpm32 = DAT_00d12a;
            c_thr_adapt_max_rpm32 = DAT_00d12b;
            DAT_00d14e = 0xc283;
            DAT_00c792 = 0x20;
          }
          else {
            v_diag_resp_req = v_diag_resp_req | 1;
            diag_send_resp_3b_ae(v_diag_resp_req);
            DAT_00c792 = 0;
          }
          DAT_00f60e = 0;
        }
        else {
LAB_0b1904:
          DAT_00c792 = 0;
          v_diag_resp_req = v_diag_resp_req | 0x100;
          diag_send_resp_3b_ae(v_diag_resp_req);
        }
        break;
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
        if (DAT_00c792 + 1 != (ushort)v_can_tx_buf) goto LAB_0b1904;
        *(char *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d125;
        DAT_00d14e = DAT_00d14e + 1;
        *(byte *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d126;
        DAT_00d14e = DAT_00d14e + 1;
        *(byte *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d127;
        DAT_00d14e = DAT_00d14e + 1;
        *(char *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d128;
        DAT_00d14e = DAT_00d14e + 1;
        *(char *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d129;
        DAT_00d14e = DAT_00d14e + 1;
        *(char *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d12a;
        DAT_00d14e = DAT_00d14e + 1;
        *(char *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d12b;
        DAT_00d14e = DAT_00d14e + 1;
        DAT_00c792 = DAT_00c790;
        break;
      case 6:
        if (DAT_00c792 + 1 != (ushort)v_can_tx_buf) goto LAB_0b1904;
        *(char *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d125;
        DAT_00d14e = DAT_00d14e + 1;
        *(byte *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d126;
        DAT_00d14e = DAT_00d14e + 1;
        *(byte *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d127;
        DAT_00d14e = DAT_00d14e + 1;
        *(char *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d128;
        DAT_00d14e = DAT_00d14e + 1;
        *(char *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d129;
        DAT_00d14e = DAT_00d14e + 1;
        *(char *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d12a;
        DAT_00d14e = DAT_00d14e + 1;
        *(char *)((uint3)(DAT_00d14e & 0x3fff) + 0x70000) = DAT_00d12b;
        DAT_00d14e = DAT_00d14e + 1;
        DAT_00cca1 = DAT_00cca1 + '\x01';
        DAT_00cca2 = 0;
        DAT_00c792 = 0xff;
        break;
      default:
        v_diag_resp_req = v_diag_resp_req | 0x100;
        diag_send_resp_3b_ae(v_diag_resp_req);
        DAT_00c792 = 0;
      }
      if (DAT_00c792 != 0xff) {
        return;
      }
      if (((DAT_00ccf2 & 3) != 0) || (DAT_003d00 == -1)) {
        cVar1 = imm_diag_write_check(0xc27f);
        if (cVar1 == '\0') {
          return;
        }
        if (v_imm_state == -0x34) {
          v_imm_state = '2';
        }
        imm_load_secret_block(0xc27f);
        imm_queue_tx_480();
        return;
      }
      v_diag_resp_req = v_diag_resp_req | 4;
LAB_0b1afc:
      diag_send_resp_3b_ae(v_diag_resp_req);
      return;
    }
  }
  else {
    if (DAT_00c793 == 0x66) {
      if (v_can_tx_buf != 7) {
        return;
      }
      if ((DAT_00fd34 & 0x400) == 0) {
        return;
      }
      DAT_00cc9c = DAT_00d126;
      DAT_00cc9b = DAT_00d127;
      if (((DAT_00d126 & 1) != 0) && (DAT_00f60e == 0)) {
        (&v_sched_q3)[v_sched_q3_wr] = 0x55;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        DAT_00f60e = 10;
      }
      if (DAT_00ccac != '\x04') {
        return;
      }
      if (DAT_00f60a == 0) {
        return;
      }
      if ((((DAT_00d128 == '\0') && (DAT_00d129 == '\0')) && (DAT_00d12a == '\0')) &&
         (DAT_00d12b == '\0')) {
        DAT_00fd34 = DAT_00fd34 | 0x4000;
      }
      else {
        DAT_00fd34 = DAT_00fd34 & 0xbfff;
      }
      if (v_imm_crypto_out != DAT_00d128) {
        return;
      }
      if (DAT_00ccc6 != DAT_00d129) {
        return;
      }
      if (DAT_00ccc7 != DAT_00d12a) {
        return;
      }
      if (DAT_00ccc8 != DAT_00d12b) {
        return;
      }
      if ((DAT_00ccf2 & 2) != 0) {
        return;
      }
      DAT_00fd34 = DAT_00fd34 & 0xf7ff | 0x1000;
      imm_release_engine();
      DAT_00cca3 = 0xa5;
      sys_pair16_write(0xe7e8,0xe7ea,0x1092);
      DAT_00f60a = 0;
      DAT_00fd34 = DAT_00fd34 | 0x2000;
      DAT_00cc9e = DAT_00cc9e & 0xbb | 8;
      return;
    }
    if (DAT_00c793 == 0x6c) {
      if ((v_can_tx_buf == 7) && ((v_eng_flags & 1) != 0)) {
        c_misf_adapt_dis_hi_m = DAT_00d128;
        c_cut_ramp_max_rpm32 = DAT_00d129;
        c_revlim_overheat_rpm32 = DAT_00d12a;
        c_thr_adapt_max_rpm32 = DAT_00d12b;
        DAT_00d14e = 0xc283;
        DAT_00f60e = 0;
        cVar1 = imm_diag_write_check(0xc27f);
        if (cVar1 == '\0') {
          return;
        }
        DAT_00c791 = 0;
        imm_queue_tx_490();
        return;
      }
      v_diag_resp_req = v_diag_resp_req | 1;
      goto LAB_0b1afc;
    }
  }
  v_diag_resp_req = v_diag_resp_req | 1;
LAB_0b1b0c:
  diag_send_resp_3b_ae(v_diag_resp_req);
  DAT_00c792 = 0;
  return;
}


/* ---- disassembly ----
0b149e  movb RL1,0xd124
0b14a2  movb 0xc790,RL1
0b14a6  cmpb RL1,#0x10
0b14aa  jmpr cc_NE,0x0b14b6
0b14ac  movb RL2,0xd127
0b14b0  movb 0xc793,RL2
0b14b4  jmpr cc_UC,0x0b14dc
0b14b6  LAB_0b14b6: movb RL1,0xc790
0b14ba  andb RL1,#0xf0
0b14be  jmpr cc_NE,0x0b14dc
0b14c0  movb RL1,0xd125
0b14c4  cmpb RL1,#0x66
0b14c8  jmpr cc_NE,0x0b14d4
0b14ca  movb RL2,#0x66
0b14ce  movb 0xc793,RL2
0b14d2  jmpr cc_UC,0x0b14dc
0b14d4  LAB_0b14d4: movb RL1,0xd126
0b14d8  movb 0xc793,RL1
0b14dc  LAB_0b14dc: movb RL1,0xc793
0b14e0  cmpb RL1,#0x61
0b14e4  jmpr cc_EQ,0x0b1502
0b14e6  cmpb RL1,#0x63
0b14ea  jmpa cc_EQ,0x0b175a
0b14ee  cmpb RL1,#0x66
0b14f2  jmpa cc_EQ,0x0b1988
0b14f6  cmpb RL1,#0x6c
0b14fa  jmpa cc_EQ,0x0b1a90
0b14fe  jmpa cc_UC,0x0b1b06
0b1502  LAB_0b1502: jb 0xfdbe.0x0,0x0b150a
0b1506  jmpa cc_UC,0x0b1b06
0b150a  LAB_0b150a: movb RL1,0xc790
0b150e  andb RL1,#0xf
0b1512  cmpb RL1,#0x6
0b1514  default: jmpa cc_UGT,0x0b174e
0b1518  movbz r12,RL1
0b151a  shl r12,#0x1
0b151c  add r12,#0x8c34
0b1520  mov r12,[r12]
0b1522  switchD: jmpi cc_UC,[r12]
0b1524  caseD_0: movb RL1,0xc790
0b1528  cmpb RL1,#0x10
0b152c  jmpa cc_NE,0x0b173e
0b1530  movb RL2,0xd125
0b1534  cmpb RL2,#0x30
0b1538  jmpr cc_NE,0x0b1598
0b153a  mov r12,#0xc27f
0b153e  mov 0xd14e,r12
0b1542  movb [r12],0xd128
0b1546  mov r12,0xd14e
0b154a  add r12,#0x1
0b154c  mov 0xd14e,r12
0b1550  movb [r12],0xd129
0b1554  mov r12,0xd14e
0b1558  add r12,#0x1
0b155a  mov 0xd14e,r12
0b155e  movb [r12],0xd12a
0b1562  mov r12,0xd14e
0b1566  add r12,#0x1
0b1568  mov 0xd14e,r12
0b156c  movb [r12],0xd12b
0b1570  mov r12,0xd14e
0b1574  add r12,#0x1
0b1576  mov 0xd14e,r12
0b157a  bset 0xfd36.0x3
0b157c  movb RL1,#0x20
0b1580  movb 0xc792,RL1
0b1584  mov r12,#0xc27f
0b1588  calls 0x0b1f80
0b158c  cmpb RL4,#0x0
0b158e  jmpr cc_NE,0x0b15a2
0b1590  mov r12,#0x2
0b1592  or 0xd150,r12
0b1596  jmpr cc_UC,0x0b15a2
0b1598  LAB_0b1598: mov r12,#0x1
0b159a  or 0xd150,r12
0b159e  movb 0xc792,0xff1c
0b15a2  LAB_0b15a2: mov 0xf60e,0xff1c
0b15a6  rets
0b15a8  caseD_1: movbz r12,0xc792
0b15ac  add r12,#0x1
0b15ae  movbz r13,0xc790
0b15b2  cmp r12,r13
0b15b4  jmpa cc_NE,0x0b173e
0b15b8  movb RL1,0xd125
0b15bc  cmpb RL1,0xcced
0b15c0  jmpr cc_NE,0x0b15cc
0b15c2  movb RL2,0xd126
0b15c6  cmpb RL2,0xccec
0b15ca  jmpr cc_EQ,0x0b15d4
0b15cc  LAB_0b15cc: mov r12,#0x10
0b15d0  or 0xd150,r12
0b15d4  LAB_0b15d4: mov r12,#0x3
0b15d6  LAB_0b15d6: movb RL1,[r12+#0xd124]
0b15da  mov r13,#0xe
0b15dc  sub r13,r12
0b15de  movb RL2,[r13+#0xcc81]
0b15e2  cmpb RL1,RL2
0b15e4  jmpr cc_EQ,0x0b15ee
0b15e6  mov r13,#0x10
0b15ea  or 0xd150,r13
0b15ee  LAB_0b15ee: add r12,#0x1
0b15f0  cmp r12,#0x7
0b15f2  jmpr cc_ULE,0x0b15d6
0b15f4  jmpa cc_UC,0x0b16e4
0b15f8  caseD_2: movbz r12,0xc792
0b15fc  add r12,#0x1
0b15fe  movbz r13,0xc790
0b1602  cmp r12,r13
0b1604  jmpa cc_NE,0x0b173e
0b1608  mov r12,#0x1
0b160a  LAB_0b160a: movb RL1,[r12+#0xd124]
0b160e  mov r13,#0x7
0b1610  sub r13,r12
0b1612  movb RL2,[r13+#0xcc81]
0b1616  cmpb RL1,RL2
0b1618  jmpr cc_EQ,0x0b1622
0b161a  mov r13,#0x10
0b161e  or 0xd150,r13
0b1622  LAB_0b1622: add r12,#0x1
0b1624  cmp r12,#0x8
0b1628  jmpr cc_C,0x0b160a
0b162a  jmpa cc_UC,0x0b16e4
0b162e  caseD_3: movbz r12,0xc792
0b1632  add r12,#0x1
0b1634  movbz r13,0xc790
0b1638  cmp r12,r13
0b163a  jmpa cc_NE,0x0b173e
0b163e  mov r12,#0x1
0b1640  LAB_0b1640: movb RL1,[r12+#0xd124]
0b1644  mov r13,#0xc
0b1646  sub r13,r12
0b1648  movb RL2,[r13+#0xcc8d]
0b164c  cmpb RL1,RL2
0b164e  jmpr cc_EQ,0x0b1658
0b1650  mov r13,#0x10
0b1654  or 0xd150,r13
0b1658  LAB_0b1658: add r12,#0x1
0b165a  cmp r12,#0x8
0b165e  jmpr cc_C,0x0b1640
0b1660  jmpa cc_UC,0x0b16e4
0b1664  caseD_4: movbz r12,0xc792
0b1668  add r12,#0x1
0b166a  movbz r13,0xc790
0b166e  cmp r12,r13
0b1670  jmpa cc_NE,0x0b173e
0b1674  mov r12,#0x1
0b1676  LAB_0b1676: movb RL1,[r12+#0xd124]
0b167a  mov r13,#0x5
0b167c  sub r13,r12
0b167e  caseD_20: movb RL2,[r13+#0xcc8d]
0b1682  cmpb RL1,RL2
0b1684  jmpr cc_EQ,0x0b168e
0b1686  mov r13,#0x10
0b168a  or 0xd150,r13
0b168e  LAB_0b168e: add r12,#0x1
0b1690  cmp r12,#0x6
0b1692  jmpr cc_C,0x0b1676
0b1694  movb RL1,0xd12a
0b1698  cmpb RL1,0xccbc
0b169c  jmpr cc_NE,0x0b16a8
0b169e  movb RL2,0xd12b
0b16a2  cmpb RL2,0xccbb
0b16a6  jmpr cc_EQ,0x0b16e4
0b16a8  LAB_0b16a8: mov r12,#0x10
0b16ac  or 0xd150,r12
0b16b0  jmpr cc_UC,0x0b16e4
0b16b2  caseD_5: movbz r12,0xc792
0b16b6  add r12,#0x1
0b16b8  movbz r13,0xc790
0b16bc  cmp r12,r13
0b16be  jmpa cc_NE,0x0b173e
0b16c2  mov r12,#0x1
0b16c4  LAB_0b16c4: movb RL1,[r12+#0xd124]
0b16c8  mov r13,#0xe
0b16ca  sub r13,r12
0b16cc  movb RL2,[r13+#0xccad]
0b16d0  cmpb RL1,RL2
0b16d2  jmpr cc_EQ,0x0b16dc
0b16d4  mov r13,#0x10
0b16d8  or 0xd150,r13
0b16dc  LAB_0b16dc: add r12,#0x1
0b16de  cmp r12,#0x8
0b16e2  jmpr cc_C,0x0b16c4
0b16e4  LAB_0b16e4: movb RL1,0xc790
0b16e8  movb 0xc792,RL1
0b16ec  rets
0b16ee  caseD_6: movbz r12,0xc792
0b16f2  add r12,#0x1
0b16f4  movbz r13,0xc790
0b16f8  cmp r12,r13
0b16fa  jmpr cc_NE,0x0b173e
0b16fc  mov r12,#0x1
0b16fe  LAB_0b16fe: movb RL1,[r12+#0xd124]
0b1702  mov r13,#0x7
0b1704  sub r13,r12
0b1706  movb RL2,[r13+#0xccad]
0b170a  cmpb RL1,RL2
0b170c  jmpr cc_EQ,0x0b1716
0b170e  mov r13,#0x10
0b1712  or 0xd150,r13
0b1716  LAB_0b1716: add r12,#0x1
0b1718  cmp r12,#0x8
0b171c  jmpr cc_C,0x0b16fe
0b171e  mov r12,0xd150
0b1722  jmpr cc_NE,0x0b172c
0b1724  mov r13,#0x20
0b1728  or 0xd150,r13
0b172c  LAB_0b172c: mov r12,0xd150
0b1730  calls 0x0b20e6
0b1734  calls 0x0b1b1a
0b1738  movb 0xc792,0xff1e
0b173c  rets
0b173e  LAB_0b173e: movb 0xc792,0xff1c
0b1742  mov r12,#0x100
0b1746  or 0xd150,r12
0b174a  jmpa cc_UC,0x0b1afc
0b174e  LAB_0b174e: mov r12,#0x100
0b1752  or 0xd150,r12
0b1756  jmpa cc_UC,0x0b1b0c
0b175a  LAB_0b175a: jb 0xfdbe.0x0,0x0b1762
0b175e  jmpa cc_UC,0x0b1b06
0b1762  LAB_0b1762: movb RL1,0xc790
0b1766  andb RL1,#0xf
0b176a  cmpb RL1,#0x6
0b176c  default: jmpa cc_UGT,0x0b191a
0b1770  movbz r12,RL1
0b1772  shl r12,#0x1
0b1774  add r12,#0x8c42
0b1778  mov r12,[r12]
0b177a  switchD: jmpi cc_UC,[r12]
0b177c  caseD_0: movb RL1,0xc790
0b1780  cmpb RL1,#0x10
0b1784  jmpa cc_NE,0x0b1904
0b1788  movb RL2,0xd125
0b178c  cmpb RL2,#0x30
0b1790  jmpr cc_NE,0x0b17e6
0b1792  movb RL3,0xd127
0b1796  cmpb RL3,#0x63
0b179a  jmpr cc_NE,0x0b17e6
0b179c  mov r12,#0xc27f
0b17a0  mov 0xd14e,r12
0b17a4  movb [r12],0xd128
0b17a8  mov r12,0xd14e
0b17ac  add r12,#0x1
0b17ae  mov 0xd14e,r12
0b17b2  movb [r12],0xd129
0b17b6  mov r12,0xd14e
0b17ba  add r12,#0x1
0b17bc  mov 0xd14e,r12
0b17c0  movb [r12],0xd12a
0b17c4  mov r12,0xd14e
0b17c8  add r12,#0x1
0b17ca  mov 0xd14e,r12
0b17ce  movb [r12],0xd12b
0b17d2  mov r12,0xd14e
0b17d6  add r12,#0x1
0b17d8  mov 0xd14e,r12
0b17dc  movb RL1,#0x20
0b17e0  movb 0xc792,RL1
0b17e4  jmpr cc_UC,0x0b17f8
0b17e6  LAB_0b17e6: mov r12,#0x1
0b17e8  or 0xd150,r12
0b17ec  mov r12,0xd150
0b17f0  calls 0x0b20e6
0b17f4  movb 0xc792,0xff1c
0b17f8  LAB_0b17f8: mov 0xf60e,0xff1c
0b17fc  jmpa cc_UC,0x0b192e
0b1800  caseD_1: movbz r12,0xc792
0b1804  add r12,#0x1
0b1806  movbz r13,0xc790
0b180a  cmp r12,r13
0b180c  jmpa cc_NE,0x0b1904
0b1810  mov r12,0xd14e
0b1814  movb [r12],0xd125
0b1818  mov r12,0xd14e
0b181c  add r12,#0x1
0b181e  mov 0xd14e,r12
0b1822  movb [r12],0xd126
0b1826  mov r12,0xd14e
0b182a  add r12,#0x1
0b182c  mov 0xd14e,r12
0b1830  movb [r12],0xd127
0b1834  mov r12,0xd14e
0b1838  add r12,#0x1
0b183a  mov 0xd14e,r12
0b183e  movb [r12],0xd128
0b1842  mov r12,0xd14e
0b1846  add r12,#0x1
0b1848  mov 0xd14e,r12
0b184c  movb [r12],0xd129
0b1850  mov r12,0xd14e
0b1854  add r12,#0x1
0b1856  mov 0xd14e,r12
0b185a  movb [r12],0xd12a
0b185e  mov r12,0xd14e
0b1862  add r12,#0x1
0b1864  mov 0xd14e,r12
0b1868  movb [r12],0xd12b
0b186c  mov r12,0xd14e
0b1870  add r12,#0x1
0b1872  mov 0xd14e,r12
0b1876  movb RL1,0xc790
0b187a  movb 0xc792,RL1
0b187e  jmpa cc_UC,0x0b192e
0b1882  caseD_6: movbz r12,0xc792
0b1886  add r12,#0x1
0b1888  movbz r13,0xc790
0b188c  cmp r12,r13
0b188e  jmpr cc_NE,0x0b1904
0b1890  mov r12,0xd14e
0b1894  movb [r12],0xd125
0b1898  mov r12,0xd14e
0b189c  add r12,#0x1
0b189e  mov 0xd14e,r12
0b18a2  movb [r12],0xd126
0b18a6  mov r12,0xd14e
0b18aa  add r12,#0x1
0b18ac  mov 0xd14e,r12
0b18b0  movb [r12],0xd127
0b18b4  mov r12,0xd14e
0b18b8  add r12,#0x1
0b18ba  mov 0xd14e,r12
0b18be  movb [r12],0xd128
0b18c2  mov r12,0xd14e
0b18c6  add r12,#0x1
0b18c8  mov 0xd14e,r12
0b18cc  movb [r12],0xd129
0b18d0  mov r12,0xd14e
0b18d4  add r12,#0x1
0b18d6  mov 0xd14e,r12
0b18da  movb [r12],0xd12a
0b18de  mov r12,0xd14e
0b18e2  add r12,#0x1
0b18e4  mov 0xd14e,r12
0b18e8  movb [r12],0xd12b
0b18ec  mov r12,0xd14e
0b18f0  add r12,#0x1
0b18f2  mov 0xd14e,r12
0b18f6  subb 0xcca1,0xff1e
0b18fa  movb 0xcca2,0xff1c
0b18fe  movb 0xc792,0xff1e
0b1902  jmpr cc_UC,0x0b192e
0b1904  LAB_0b1904: movb 0xc792,0xff1c
0b1908  mov r12,#0x100
0b190c  or 0xd150,r12
0b1910  mov r12,0xd150
0b1914  calls 0x0b20e6
0b1918  jmpr cc_UC,0x0b192e
0b191a  LAB_0b191a: mov r12,#0x100
0b191e  or 0xd150,r12
0b1922  mov r12,0xd150
0b1926  calls 0x0b20e6
0b192a  movb 0xc792,0xff1c
0b192e  LAB_0b192e: movb RL1,0xc792
0b1932  cmpb RL1,#0xff
0b1936  jmpa cc_NE,0x0b1b18
0b193a  mov r12,0xccf2
0b193e  and r12,#0x3
0b1940  jmpr cc_NE,0x0b1950
0b1942  extp 0x0, #0x1
0b1946  movb RL2,0x3d00
0b194a  cmpb RL2,#0xff
0b194e  jmpr cc_NE,0x0b197e
0b1950  LAB_0b1950: mov r12,#0xc27f
0b1954  calls 0x0b1f80
0b1958  cmpb RL4,#0x0
0b195a  jmpa cc_EQ,0x0b1b18
0b195e  movb RL1,0xcc9f
0b1962  cmpb RL1,#0xcc
0b1966  jmpr cc_NE,0x0b1970
0b1968  movb RL2,#0x32
0b196c  movb 0xcc9f,RL2
0b1970  LAB_0b1970: mov r12,#0xc27f
0b1974  calls 0x0b1ed6
0b1978  calls 0x0b1b1a
0b197c  rets
0b197e  LAB_0b197e: mov r12,#0x4
0b1980  or 0xd150,r12
0b1984  jmpa cc_UC,0x0b1afc
0b1988  LAB_0b1988: movb RL1,0xc790
0b198c  cmpb RL1,#0x7
0b198e  jmpa cc_NE,0x0b1b18
0b1992  jb 0xfd34.0xa,0x0b199a
0b1996  jmpa cc_UC,0x0b1b18
0b199a  LAB_0b199a: movb RL2,0xd126
0b199e  movb 0xcc9c,RL2
0b19a2  movb RL3,0xd127
0b19a6  movb 0xcc9b,RL3
0b19aa  jnb r2.0x0,0x0b19ea
0b19ae  mov r12,0xf60e
0b19b2  jmpr cc_NE,0x0b19ea
0b19b4  movb RL4,#0x55
0b19b8  movbz r13,0xce12
0b19bc  movb [r13+#0xce93],RL4
0b19c0  movb RL1,0xce12
0b19c4  addb RL1,#0x1
0b19c6  andb RL1,#0x3f
0b19ca  movb 0xce12,RL1
0b19ce  cmpb RL1,0xce11
0b19d2  jmpr cc_NE,0x0b19e4
0b19d4  bset 0xfd96.0xc
0b19d6  movb RL2,0xce11
0b19da  addb RL2,#0x1
0b19dc  andb RL2,#0x3f
0b19e0  movb 0xce11,RL2
0b19e4  LAB_0b19e4: mov r12,#0xa
0b19e6  mov 0xf60e,r12
0b19ea  LAB_0b19ea: movb RL1,0xccac
0b19ee  cmpb RL1,#0x4
0b19f0  jmpa cc_NE,0x0b1b18
0b19f4  mov r12,0xf60a
0b19f8  jmpa cc_EQ,0x0b1b18
0b19fc  movb RL2,0xd128
0b1a00  jmpr cc_NE,0x0b1a14
0b1a02  movb RL3,0xd129
0b1a06  jmpr cc_NE,0x0b1a14
0b1a08  movb RL4,0xd12a
0b1a0c  jmpr cc_NE,0x0b1a14
0b1a0e  movb RL5,0xd12b
0b1a12  jmpr cc_EQ,0x0b1a18
0b1a14  LAB_0b1a14: bclr 0xfd34.0xe
0b1a16  jmpr cc_UC,0x0b1a1a
0b1a18  LAB_0b1a18: bset 0xfd34.0xe
0b1a1a  LAB_0b1a1a: movb RL1,0xccc5
0b1a1e  cmpb RL1,0xd128
0b1a22  jmpa cc_NE,0x0b1b18
0b1a26  movb RL2,0xccc6
0b1a2a  cmpb RL2,0xd129
0b1a2e  jmpa cc_NE,0x0b1b18
0b1a32  movb RL3,0xccc7
0b1a36  cmpb RL3,0xd12a
0b1a3a  jmpa cc_NE,0x0b1b18
0b1a3e  movb RL4,0xccc8
0b1a42  cmpb RL4,0xd12b
0b1a46  jmpa cc_NE,0x0b1b18
0b1a4a  mov r12,0xccf2
0b1a4e  jb r12.0x1,0x0b1b18
0b1a52  bclr 0xfd34.0xb
0b1a54  bset 0xfd34.0xc
0b1a56  calls 0x0b1442
0b1a5a  movb RL1,#0xa5
0b1a5e  movb 0xcca3,RL1
0b1a62  mov r12,#0xe7e8
0b1a66  mov r13,#0xe7ea
0b1a6a  mov r14,#0x1092
0b1a6e  calls 0x099a4c
0b1a72  mov 0xf60a,0xff1c
0b1a76  bset 0xfd34.0xd
0b1a78  movb RL1,#0x8
0b1a7a  orb 0xcc9e,RL1
0b1a7e  movb RL2,#0xfb
0b1a82  andb 0xcc9e,RL2
0b1a86  movb RL3,#0xbf
0b1a8a  andb 0xcc9e,RL3
0b1a8e  rets
0b1a90  LAB_0b1a90: movb RL1,0xd124
0b1a94  cmpb RL1,#0x7
0b1a96  jmpr cc_NE,0x0b1af6
0b1a98  jnb 0xfdbe.0x0,0x0b1af6
0b1a9c  mov r12,#0xc27f
0b1aa0  mov 0xd14e,r12
0b1aa4  movb [r12],0xd128
0b1aa8  mov r12,0xd14e
0b1aac  add r12,#0x1
0b1aae  mov 0xd14e,r12
0b1ab2  movb [r12],0xd129
0b1ab6  mov r12,0xd14e
0b1aba  add r12,#0x1
0b1abc  mov 0xd14e,r12
0b1ac0  movb [r12],0xd12a
0b1ac4  mov r12,0xd14e
0b1ac8  add r12,#0x1
0b1aca  mov 0xd14e,r12
0b1ace  movb [r12],0xd12b
0b1ad2  mov r12,0xd14e
0b1ad6  add r12,#0x1
0b1ad8  mov 0xd14e,r12
0b1adc  mov 0xf60e,0xff1c
0b1ae0  mov r12,#0xc27f
0b1ae4  calls 0x0b1f80
0b1ae8  cmpb RL4,#0x0
0b1aea  jmpr cc_EQ,0x0b1b18
0b1aec  movb 0xc791,0xff1c
0b1af0  calls 0x0b1bec
0b1af4  rets
0b1af6  LAB_0b1af6: mov r12,#0x1
0b1af8  or 0xd150,r12
0b1afc  LAB_0b1afc: mov r12,0xd150
0b1b00  calls 0x0b20e6
0b1b04  rets
0b1b06  LAB_0b1b06: mov r12,#0x1
0b1b08  or 0xd150,r12
0b1b0c  LAB_0b1b0c: mov r12,0xd150
0b1b10  calls 0x0b20e6
0b1b14  movb 0xc792,0xff1c
0b1b18  LAB_0b1b18: rets
*/
