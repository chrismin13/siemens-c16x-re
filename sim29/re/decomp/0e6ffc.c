// sys_wdm_task @ 0e6ffc  (1888 bytes)

/* 10 ms external watchdog monitor (WDM) Q/A state machine (called from task 0x0D 0d27d6; state
   v_wdm_state 0xE3E5): exchanges 8-byte SPI Q/A frames with monitor ASIC using sys_wdm_answer_0..3,
   triggers task 0x48 (0cc5ba) */

void sys_wdm_task(void)

{
  byte bVar1;
  short sVar2;
  byte bVar3;
  char cVar4;
  byte bVar5;
  char cVar6;
  undefined1 uVar7;
  undefined2 uVar8;
  ushort uVar9;
  
  cVar4 = v_wdm_state;
  if (cVar4 == '\0') {
    DAT_00e3e7 = 0x12;
    DAT_00e3e8 = 0x32;
    DAT_00e3e9 = 0;
    DAT_00e3ea = 0;
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    uVar7 = v_wdm_last_fault;
    DAT_00e3ed = uVar7;
    uVar7 = v_wdm_srst_cnt;
    DAT_00e3ee = uVar7;
    v_wdm_state = 0x12;
  }
  else {
    bVar1 = DAT_00e3d2;
    if ((bVar1 < 2) && (uVar9 = v_ssc_job_flags, (uVar9 & 0x40) == 0)) {
      sys_wdm_err_heal(0xe3d3);
      DAT_00e3d2 = 0;
      cVar6 = sys_wdm_frame_xor(0xe3f0);
      cVar4 = DAT_00e3f8;
      if (cVar6 == cVar4) {
        cVar4 = DAT_00e3f0;
        if (cVar4 == '\x12') {
          cVar4 = v_wdm_state;
          if (cVar4 == '\x12') {
            uVar7 = DAT_00e3f1;
            DAT_00e3df = uVar7;
            cVar4 = DAT_00e3f2;
            DAT_00e3e0 = cVar4;
            uVar7 = DAT_00e3f3;
            DAT_00e3e1 = uVar7;
            uVar7 = DAT_00e3f4;
            DAT_00e3e2 = uVar7;
            if (cVar4 == '2') {
              uVar7 = DAT_00e3f5;
              DAT_00e3cc = uVar7;
              bVar1 = DAT_00e3f6;
              DAT_00e3cd = bVar1;
              if ((1 < bVar1) && (cVar4 = DAT_00e3cc, cVar4 != '\0')) {
                uVar9 = v_mon_wdm_flags;
                v_mon_wdm_flags = uVar9 | 0x10;
              }
              uVar9 = Ram00fdca;
              if (((uVar9 & 0x10) == 0) || (uVar9 = DAT_00fd98, (uVar9 & 0x80) == 0)) {
                sys_wdm_fault_reset(4);
              }
              uVar9 = v_mon_wdm_flags;
              v_mon_wdm_flags = uVar9 & 0xfffb;
              DAT_00e3e7 = 0xcf;
              DAT_00e3e8 = 0;
              DAT_00e3e9 = 0;
              DAT_00e3ea = 0;
              DAT_00e3eb = 0;
              DAT_00e3ec = 0;
              DAT_00e3ed = 0;
              DAT_00e3ee = 0;
              v_wdm_state = 0xcf;
            }
            else {
              sys_wdm_fault_reset(5);
            }
          }
          else {
            cVar4 = v_wdm_state;
            if (cVar4 == -0x53) {
              sys_wdm_err_count(0xe3d4,3,0xc,3);
            }
            else {
              cVar4 = v_wdm_state;
              if (cVar4 != ';') {
                sys_wdm_fault_reset(3);
              }
            }
          }
        }
        else if (cVar4 == -0x31) {
          cVar4 = v_wdm_state;
          if ((cVar4 == -0x31) || (cVar4 == ';')) {
            bVar1 = DAT_00e3f4;
            DAT_00d500 = (ushort)bVar1 << 2;
            bVar1 = DAT_00e3f5;
            DAT_00d502 = (ushort)bVar1 << 2;
            bVar1 = DAT_00e3f6;
            DAT_00d504 = (ushort)bVar1 << 2;
            bVar1 = DAT_00e3f7;
            DAT_00d506 = (ushort)bVar1 << 2;
            uVar9 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar9 | 0x40;
            bVar1 = DAT_00e3f7;
            DAT_00e3ce = bVar1;
            DAT_00e3cf = ~bVar1;
            uVar7 = DAT_00e3d1;
            DAT_00e3d0 = uVar7;
            DAT_00d4da = DAT_090722;
            uVar8 = sys_wdm_answer_0(DAT_090722);
            DAT_00d4da = uVar8;
            uVar7 = DAT_00d4da._1_1_;
            DAT_00e3e8 = uVar7;
            uVar7 = DAT_00d4da._0_1_;
            DAT_00e3e9 = uVar7;
            DAT_00e3dc = 1;
            uVar7 = DAT_00e3f2;
            DAT_00d4da._0_1_ = uVar7;
            DAT_00d4da._1_1_ = uVar7;
            uVar8 = DAT_00d4da;
            v_mon_alive_bits = uVar8;
            DAT_00e3ea = uVar7;
            DAT_00e3dd = uVar7;
            DAT_00e3eb = 0;
            DAT_00e3ec = 0;
            DAT_00e3ed = 0;
            DAT_00e3ee = 0;
            v_wdm_state = 0xad;
            DAT_00e3e7 = 0xad;
          }
          else {
            cVar4 = v_wdm_state;
            if (cVar4 == -0x53) {
              sys_wdm_err_count(0xe3d4,3,0xc,3);
            }
            else {
              sys_wdm_fault_reset(3);
            }
          }
        }
        else if (cVar4 == -0x53) {
          bVar1 = v_wdm_srst_cnt;
          if (bVar1 < 8) {
            sys_wdm_err_heal(0xe3d4);
            cVar4 = v_wdm_state;
            if ((cVar4 == -0x53) || (cVar4 == ';')) {
              bVar1 = DAT_00e3f4;
              DAT_00d500 = (ushort)bVar1 << 2;
              bVar1 = DAT_00e3f5;
              DAT_00d502 = (ushort)bVar1 << 2;
              bVar1 = DAT_00e3f6;
              DAT_00d504 = (ushort)bVar1 << 2;
              bVar1 = DAT_00e3f7;
              DAT_00d506 = (ushort)bVar1 << 2;
              bVar1 = DAT_00e3f7;
              DAT_00e3ce = bVar1;
              DAT_00e3cf = ~bVar1;
              uVar7 = DAT_00e3d1;
              DAT_00e3d0 = uVar7;
              uVar9 = v_mon_wdm_flags;
              if ((uVar9 & 1) != 0) {
                bVar1 = DAT_00e3f1;
                if ((bVar1 & 0x80) == 0) {
                  uVar9 = v_mon_wdm_flags;
                  v_mon_wdm_flags = uVar9 & 0xfffe;
                  uVar9 = DAT_00fd98;
                  DAT_00fd98 = uVar9 & 0xff7f;
                  uVar9 = DAT_00fd98;
                  DAT_00fd98 = uVar9 & 0xffbf;
                }
                else {
                  uVar9 = v_mon_wdm_flags;
                  v_mon_wdm_flags = uVar9 | 0x10;
                }
              }
              bVar3 = DAT_00e3f1;
              bVar1 = bVar3 & 0x3f;
              if (bVar1 < 0x28) {
                DAT_00e3d9 = bVar3 & 3;
                DAT_00e3d8 = bVar1 >> 2;
                DAT_00d4da = *(undefined2 *)((uint3)(bVar1 >> 2) * 2 + 0x90722);
                cVar4 = DAT_00e3d9;
                if (cVar4 == '\0') {
                  uVar8 = DAT_00d4da;
                  uVar8 = sys_wdm_answer_0(uVar8);
                  DAT_00d4d8 = uVar8;
                }
                else if (cVar4 == '\x01') {
                  uVar8 = DAT_00d4da;
                  uVar8 = sys_wdm_answer_1(uVar8);
                  DAT_00d4d8 = uVar8;
                }
                else if (cVar4 == '\x02') {
                  uVar8 = DAT_00d4da;
                  uVar8 = sys_wdm_answer_2(uVar8);
                  DAT_00d4d8 = uVar8;
                }
                else if (cVar4 == '\x03') {
                  uVar8 = DAT_00d4da;
                  uVar8 = sys_wdm_answer_3(uVar8);
                  DAT_00d4d8 = uVar8;
                }
              }
              cVar4 = DAT_00e3d9;
              if ((cVar4 == '\x02') && (cVar4 = DAT_00e3f3, cVar4 == '\0')) {
                uVar7 = DAT_00e3d8;
                DAT_00e3cb = uVar7;
                *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
                DAT_00f431 = DAT_00f431 + 1 & 0x1f;
                if (DAT_00f431 == v_sched_q1_head) {
                  uVar9 = DAT_00fd96;
                  DAT_00fd96 = uVar9 | 0x40;
                  v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
                }
              }
              cVar4 = DAT_00e3d9;
              if (cVar4 == '\x03') {
                bVar3 = DAT_00e3cb;
                sVar2 = DAT_00d4d8;
                DAT_00d4d8 = sVar2 - (ushort)bVar3;
                uVar8 = v_wdm_qa_result;
                uVar9 = sys_wdm_answer_idx(uVar8);
                sVar2 = DAT_00d4d8;
                DAT_00d4d8 = sVar2 + (uVar9 & 0xff);
                cVar4 = DAT_00e3f3;
                if (cVar4 != '\0') {
                  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x48;
                  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
                  if (DAT_00f431 == v_sched_q1_head) {
                    uVar9 = DAT_00fd96;
                    DAT_00fd96 = uVar9 | 0x40;
                    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
                  }
                }
              }
              cVar4 = DAT_00e3da;
              if (cVar4 == '\x1e') {
                cVar6 = DAT_00e3f3;
                cVar4 = DAT_00e3db;
                if (cVar6 == cVar4) {
                  sys_wdm_err_count(0xe3d5,3,0xc,6);
                  cVar4 = DAT_00e3da;
                  DAT_00e3da = cVar4 + -1;
                }
                else {
                  sys_wdm_err_heal(0xe3d5);
                  DAT_00e3da = 0;
                }
              }
              else {
                cVar4 = DAT_00e3da;
                DAT_00e3da = cVar4 + '\x01';
              }
              cVar4 = DAT_00e3da;
              if (cVar4 == '\x1d') {
                cVar4 = DAT_00e3f3;
                if (cVar4 == '\0') {
                  bVar3 = DAT_00e3d8;
                  DAT_00d4d8 = *(undefined2 *)((uint3)bVar3 * 2 + 0x90722);
                }
                uVar7 = DAT_00e3f3;
                DAT_00e3db = uVar7;
              }
              cVar4 = DAT_00e3f3;
              if (cVar4 == '\0') {
                bVar3 = DAT_00e3dc;
                if (bVar1 == bVar3) {
                  sys_wdm_err_heal(0xe3d6);
                }
                else {
                  sys_wdm_err_count(0xe3d6,3,0xc,6);
                }
              }
              if (bVar1 == 0x27) {
                DAT_00e3dc = 0;
              }
              else {
                DAT_00e3dc = bVar1 + 1;
              }
              uVar9 = v_mon_wdm_flags;
              if (((uVar9 & 0x100) != 0) || (uVar9 = DAT_00fd98, (uVar9 & 0x4000) != 0)) {
                bVar1 = DAT_00e3d8;
                DAT_00d4d8 = *(undefined2 *)((uint3)bVar1 * 2 + 0x90722);
              }
              uVar7 = DAT_00d4d8._1_1_;
              DAT_00e3e8 = uVar7;
              uVar7 = DAT_00d4d8._0_1_;
              DAT_00e3e9 = uVar7;
              bVar5 = DAT_00e3f2;
              uVar8 = v_mon_alive_bits;
              DAT_00d4da = uVar8;
              uVar7 = DAT_00d4da._0_1_;
              DAT_00e3ea = uVar7;
              bVar3 = DAT_00d4da._1_1_;
              bVar1 = DAT_00d4da._0_1_;
              DAT_00d4da._0_1_ = bVar1 & ~(bVar3 ^ bVar5);
              bVar1 = DAT_00d4da._0_1_;
              DAT_00d4da._0_1_ = bVar1 | (bVar3 ^ bVar5) & bVar5;
              DAT_00d4da._1_1_ = bVar5;
              uVar8 = DAT_00d4da;
              v_mon_alive_bits = uVar8;
              cVar4 = DAT_00e3de;
              if (cVar4 == '\a') {
                bVar1 = DAT_00e3dd;
                if ((bVar5 & 0x3e ^ bVar1 & 0x3e) == 0x3e) {
                  sys_wdm_err_heal(0xe3d7);
                }
                else {
                  sys_wdm_err_count(0xe3d7,3,0xc,7);
                }
                DAT_00e3dd = bVar5;
                DAT_00e3de = 0;
              }
              else {
                cVar4 = DAT_00e3de;
                DAT_00e3de = cVar4 + '\x01';
              }
              DAT_00e3eb = 0;
              DAT_00e3ec = 0;
              DAT_00e3ed = 0;
              DAT_00e3ee = 0;
              DAT_00e3e7 = 0xad;
            }
            else {
              sys_wdm_fault_reset(3);
            }
          }
          else {
            v_wdm_state = 0x3b;
          }
        }
        else if (cVar4 == ';') {
          uVar9 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar9 & 0xfbff;
          uVar9 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar9 | 2;
          uVar9 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar9 | 8;
          uVar7 = DAT_00e3f1;
          DAT_00e3cc = uVar7;
          uVar7 = DAT_00e3f2;
          DAT_00e3cd = uVar7;
          cVar4 = DAT_00e3e6;
          if (cVar4 != '\0') {
            DAT_00e3e6 = cVar4 + -1;
          }
          bVar1 = DAT_00e3f4;
          DAT_00d500 = (ushort)bVar1 << 2;
          bVar1 = DAT_00e3f5;
          DAT_00d502 = (ushort)bVar1 << 2;
          bVar1 = DAT_00e3f6;
          DAT_00d504 = (ushort)bVar1 << 2;
          bVar1 = DAT_00e3f7;
          DAT_00d506 = (ushort)bVar1 << 2;
          uVar9 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar9 | 0x40;
          bVar1 = DAT_00e3f7;
          DAT_00e3ce = bVar1;
          DAT_00e3cf = ~bVar1;
          uVar7 = DAT_00e3d1;
          DAT_00e3d0 = uVar7;
          v_wdm_state = 0x3b;
        }
        else {
          cVar4 = v_wdm_state;
          if (cVar4 == -0x53) {
            sys_wdm_err_count(0xe3d4,3,0xc,3);
          }
          else {
            cVar4 = v_wdm_state;
            if (cVar4 == ';') {
              uVar9 = v_mon_wdm_flags;
              v_mon_wdm_flags = uVar9 & 0xffbf;
            }
            else {
              sys_wdm_fault_reset(3);
            }
          }
        }
        bVar1 = v_wdm_srst_cnt;
        if ((bVar1 != 0) && (bVar1 < 8)) {
          cVar4 = DAT_00e3e3;
          if (cVar4 == -1) {
            uVar9 = v_crc_flags;
            if ((((uVar9 & 0x20) != 0) && (uVar9 = v_crc_flags, (uVar9 & 1) != 0)) &&
               (uVar9 = v_crc_flags, (uVar9 & 0x400) != 0)) {
              DAT_00e3e3 = 0;
              cVar4 = v_wdm_srst_cnt;
              v_wdm_srst_cnt = cVar4 + -1;
              uVar7 = v_wdm_srst_cnt;
              sys_pair8_write(0xe7d7,0xe7db,uVar7);
            }
          }
          else {
            cVar4 = DAT_00e3e3;
            DAT_00e3e3 = cVar4 + '\x01';
          }
        }
      }
      else {
        cVar4 = v_wdm_state;
        if (cVar4 == -0x53) {
          sys_wdm_err_count(0xe3d4,3,0xc,2);
        }
        else {
          cVar4 = v_wdm_state;
          if (cVar4 == ';') {
            uVar9 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar9 & 0xffbf;
          }
          else {
            sys_wdm_fault_reset(2);
          }
        }
      }
    }
    else {
      uVar9 = v_mon_wdm_flags;
      if ((uVar9 & 0x200) != 0) {
        sys_wdm_spi_recover();
      }
      cVar4 = v_wdm_state;
      if (cVar4 == -0x53) {
        sys_wdm_err_count(0xe3d3,3,0xc,1);
      }
      else {
        cVar4 = v_wdm_state;
        if (cVar4 == ';') {
          uVar9 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar9 & 0xffbf;
        }
        else {
          sys_wdm_fault_reset(1);
        }
      }
    }
  }
  cVar4 = v_wdm_state;
  if (cVar4 == ';') {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 & 0xfffb;
    DAT_00e3e7 = 0x3b;
    uVar7 = v_wdm_last_fault;
    DAT_00e3e8 = uVar7;
    uVar7 = v_wdm_srst_cnt;
    DAT_00e3e9 = uVar7;
    cVar4 = DAT_00e3e6;
    if (cVar4 != -1) {
      DAT_00e3e6 = cVar4 + '\x01';
    }
    DAT_00e3eb = 0;
    DAT_00e3ec = 0;
    DAT_00e3ed = 0;
    DAT_00e3ee = 0;
  }
  uVar9 = DAT_00c0b6;
  if (((uVar9 & 0x1e) != 0) || (uVar9 = DAT_00c0b8, (uVar9 & 0x1e) != 0)) {
    sys_wdm_fault_reset(0xb);
  }
  uVar9 = v_mon_wdm_flags;
  if ((uVar9 & 0x20) != 0) {
    sys_wdm_fault_reset(10);
  }
  uVar9 = v_mon_wdm_flags;
  if (((uVar9 & 0x80) != 0) || (uVar9 = v_mon_cpl_bits_b, (uVar9 & 0x4000) == 0)) {
    sys_wdm_fault_reset(9);
  }
  bVar1 = v_wdm_srst_cnt;
  if (bVar1 < 2) {
    uVar9 = v_mon_wdm_flags;
    if ((uVar9 & 1) == 0) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 & 0xffef;
    }
  }
  else if (bVar1 < 8) {
    bVar1 = DAT_00e3e4;
    if (bVar1 < 0x33) {
      DAT_00e3e4 = bVar1 + 1;
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x10;
    }
    else {
      uVar9 = v_mon_wdm_flags;
      if ((uVar9 & 1) == 0) {
        uVar9 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar9 & 0xffef;
      }
    }
  }
  else {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 8;
  }
  uVar7 = sys_wdm_frame_xor(0xe3e7);
  DAT_00e3ef = uVar7;
  sys_wdm_spi_kick();
  return;
}


/* ---- disassembly ----
0e6ffc  mov [-r0],r7
0e6ffe  mov [-r0],r6
0e7000  movb RL4,0xe3e5
0e7004  cmpb RL4,#0x0
0e7006  jmpa cc_EQ,0x0e7662
0e700a  movb RL5,0xe3d2
0e700e  cmpb RL5,#0x1
0e7010  jmpa cc_UGT,0x0e762a
0e7014  jnb 0xfdbc.0x6,0x0e701c
0e7018  jmpa cc_UC,0x0e762a
0e701c  LAB_0e701c: mov r12,#0xe3d3
0e7020  calls 0x0e7844
0e7024  movb 0xe3d2,0xff1c
0e7028  mov r12,#0xe3f0
0e702c  calls 0x0e77e4
0e7030  cmpb RL4,0xe3f8
0e7034  jmpa cc_NE,0x0e75fa
0e7038  movb RL4,0xe3f0
0e703c  cmpb RL4,#0x12
0e7040  jmpr cc_EQ,0x0e705c
0e7042  cmpb RL4,#0xcf
0e7046  jmpr cc_EQ,0x0e7126
0e7048  cmpb RL4,#0xad
0e704c  jmpa cc_EQ,0x0e7206
0e7050  cmpb RL4,#0x3b
0e7054  jmpa cc_EQ,0x0e74fe
0e7058  jmpa cc_UC,0x0e756c
0e705c  LAB_0e705c: movb RL4,0xe3e5
0e7060  cmpb RL4,#0x12
0e7064  jmpr cc_NE,0x0e70f4
0e7066  movb RL5,0xe3f1
0e706a  movb 0xe3df,RL5
0e706e  movb RL3,0xe3f2
0e7072  movb 0xe3e0,RL3
0e7076  movb RL2,0xe3f3
0e707a  movb 0xe3e1,RL2
0e707e  movb RL1,0xe3f4
0e7082  movb 0xe3e2,RL1
0e7086  cmpb RL3,#0x32
0e708a  jmpr cc_NE,0x0e70ea
0e708c  movb RL4,0xe3f5
0e7090  movb 0xe3cc,RL4
0e7094  movb RL4,0xe3f6
0e7098  movb 0xe3cd,RL4
0e709c  cmpb RL4,#0x1
0e709e  jmpr cc_ULE,0x0e70aa
0e70a0  movb RL4,0xe3cc
0e70a4  cmpb RL4,#0x0
0e70a6  jmpr cc_EQ,0x0e70aa
0e70a8  bset 0xfd9a.0x4
0e70aa  LAB_0e70aa: jnb 0xfdca.0x4,0x0e70b2
0e70ae  jb 0xfd98.0x7,0x0e70b8
0e70b2  LAB_0e70b2: mov r12,#0x4
0e70b4  calls 0x0e7796
0e70b8  LAB_0e70b8: bclr 0xfd9a.0x2
0e70ba  movb RL4,#0xcf
0e70be  movb 0xe3e7,RL4
0e70c2  movb 0xe3e8,0xff1c
0e70c6  movb 0xe3e9,0xff1c
0e70ca  movb 0xe3ea,0xff1c
0e70ce  movb 0xe3eb,0xff1c
0e70d2  movb 0xe3ec,0xff1c
0e70d6  movb 0xe3ed,0xff1c
0e70da  movb 0xe3ee,0xff1c
0e70de  movb RL5,#0xcf
0e70e2  movb 0xe3e5,RL5
0e70e6  jmpa cc_UC,0x0e759a
0e70ea  LAB_0e70ea: mov r12,#0x5
0e70ec  calls 0x0e7796
0e70f0  jmpa cc_UC,0x0e759a
0e70f4  LAB_0e70f4: movb RL4,0xe3e5
0e70f8  cmpb RL4,#0xad
0e70fc  jmpr cc_NE,0x0e7110
0e70fe  mov r12,#0xe3d4
0e7102  mov r13,#0x3
0e7104  mov r14,#0xc
0e7106  mov r15,#0x3
0e7108  calls 0x0e7812
0e710c  jmpa cc_UC,0x0e759a
0e7110  LAB_0e7110: movb RL4,0xe3e5
0e7114  cmpb RL4,#0x3b
0e7118  jmpa cc_EQ,0x0e759a
0e711c  mov r12,#0x3
0e711e  calls 0x0e7796
0e7122  jmpa cc_UC,0x0e759a
0e7126  LAB_0e7126: movb RL4,0xe3e5
0e712a  cmpb RL4,#0xcf
0e712e  jmpr cc_EQ,0x0e7136
0e7130  cmpb RL4,#0x3b
0e7134  jmpr cc_NE,0x0e71e0
0e7136  LAB_0e7136: movbz r4,0xe3f4
0e713a  shl r4,#0x2
0e713c  mov 0xd500,r4
0e7140  movbz r5,0xe3f5
0e7144  shl r5,#0x2
0e7146  mov 0xd502,r5
0e714a  movbz r2,0xe3f6
0e714e  shl r2,#0x2
0e7150  mov 0xd504,r2
0e7154  movbz r3,0xe3f7
0e7158  shl r3,#0x2
0e715a  mov 0xd506,r3
0e715e  bset 0xfd9a.0x6
0e7160  movb RL4,0xe3f7
0e7164  movb 0xe3ce,RL4
0e7168  cplb RL4
0e716a  movb 0xe3cf,RL4
0e716e  movb RL5,0xe3d1
0e7172  movb 0xe3d0,RL5
0e7176  mov r4,0x4722
0e717a  mov 0xd4da,r4
0e717e  mov r12,0x4722
0e7182  calls 0x0e79a0
0e7186  mov 0xd4da,r4
0e718a  movb RL4,0xd4db
0e718e  movb 0xe3e8,RL4
0e7192  movb RL5,0xd4da
0e7196  movb 0xe3e9,RL5
0e719a  movb RL3,#0x1
0e719c  movb 0xe3dc,RL3
0e71a0  movb RL6,0xe3f2
0e71a4  movb 0xd4da,RL6
0e71a8  movb 0xd4db,RL6
0e71ac  mov r4,0xd4da
0e71b0  mov 0xfdbe,r4
0e71b4  movb 0xe3ea,RL6
0e71b8  movb 0xe3dd,RL6
0e71bc  movb 0xe3eb,0xff1c
0e71c0  movb 0xe3ec,0xff1c
0e71c4  movb 0xe3ed,0xff1c
0e71c8  movb 0xe3ee,0xff1c
0e71cc  movb RL4,#0xad
0e71d0  movb 0xe3e5,RL4
0e71d4  movb RL2,#0xad
0e71d8  movb 0xe3e7,RL2
0e71dc  jmpa cc_UC,0x0e759a
0e71e0  LAB_0e71e0: movb RL4,0xe3e5
0e71e4  cmpb RL4,#0xad
0e71e8  jmpr cc_NE,0x0e71fc
0e71ea  mov r12,#0xe3d4
0e71ee  mov r13,#0x3
0e71f0  mov r14,#0xc
0e71f2  mov r15,#0x3
0e71f4  calls 0x0e7812
0e71f8  jmpa cc_UC,0x0e759a
0e71fc  LAB_0e71fc: mov r12,#0x3
0e71fe  calls 0x0e7796
0e7202  jmpa cc_UC,0x0e759a
0e7206  LAB_0e7206: movb RL4,0xe7d7
0e720a  cmpb RL4,#0x7
0e720c  jmpa cc_UGT,0x0e74f4
0e7210  mov r12,#0xe3d4
0e7214  calls 0x0e7844
0e7218  movb RL4,0xe3e5
0e721c  cmpb RL4,#0xad
0e7220  jmpr cc_EQ,0x0e722a
0e7222  cmpb RL4,#0x3b
0e7226  jmpa cc_NE,0x0e74ec
0e722a  LAB_0e722a: movbz r4,0xe3f4
0e722e  shl r4,#0x2
0e7230  mov 0xd500,r4
0e7234  movbz r5,0xe3f5
0e7238  shl r5,#0x2
0e723a  mov 0xd502,r5
0e723e  movbz r2,0xe3f6
0e7242  shl r2,#0x2
0e7244  mov 0xd504,r2
0e7248  movbz r3,0xe3f7
0e724c  shl r3,#0x2
0e724e  mov 0xd506,r3
0e7252  movb RL4,0xe3f7
0e7256  movb 0xe3ce,RL4
0e725a  cplb RL4
0e725c  movb 0xe3cf,RL4
0e7260  movb RL5,0xe3d1
0e7264  movb 0xe3d0,RL5
0e7268  jnb 0xfd9a.0x0,0x0e7282
0e726c  movbz r4,0xe3f1
0e7270  and r4,#0x80
0e7274  cmp r4,#0x0
0e7276  jmpr cc_EQ,0x0e727c
0e7278  bset 0xfd9a.0x4
0e727a  jmpr cc_UC,0x0e7282
0e727c  LAB_0e727c: bclr 0xfd9a.0x0
0e727e  bclr 0xfd98.0x7
0e7280  bclr 0xfd98.0x6
0e7282  LAB_0e7282: movb RL6,0xe3f1
0e7286  andb RL6,#0x3f
0e728a  cmpb RL6,#0x28
0e728e  jmpr cc_NC,0x0e72f8
0e7290  movb RL4,#0x3
0e7292  andb RL4,RL6
0e7294  movb 0xe3d9,RL4
0e7298  movbz r4,RL6
0e729a  shr r4,#0x2
0e729c  movb 0xe3d8,RL4
0e72a0  movbz r4,RL4
0e72a2  shl r4,#0x1
0e72a4  mov r5,[r4+#0x4722]
0e72a8  mov 0xd4da,r5
0e72ac  movb RL4,0xe3d9
0e72b0  cmpb RL4,#0x0
0e72b2  jmpr cc_EQ,0x0e72de
0e72b4  cmpb RL4,#0x1
0e72b6  jmpr cc_EQ,0x0e72ec
0e72b8  cmpb RL4,#0x2
0e72ba  jmpr cc_EQ,0x0e72c2
0e72bc  cmpb RL4,#0x3
0e72be  jmpr cc_EQ,0x0e72d0
0e72c0  jmpr cc_UC,0x0e72f8
0e72c2  LAB_0e72c2: mov r12,0xd4da
0e72c6  calls 0x0e7c18
0e72ca  mov 0xd4d8,r4
0e72ce  jmpr cc_UC,0x0e72f8
0e72d0  LAB_0e72d0: mov r12,0xd4da
0e72d4  calls 0x0e7dcc
0e72d8  mov 0xd4d8,r4
0e72dc  jmpr cc_UC,0x0e72f8
0e72de  LAB_0e72de: mov r12,0xd4da
0e72e2  calls 0x0e79a0
0e72e6  mov 0xd4d8,r4
0e72ea  jmpr cc_UC,0x0e72f8
0e72ec  LAB_0e72ec: mov r12,0xd4da
0e72f0  calls 0x0e7b28
0e72f4  mov 0xd4d8,r4
0e72f8  LAB_0e72f8: movb RL4,0xe3d9
0e72fc  cmpb RL4,#0x2
0e72fe  jmpr cc_NE,0x0e7340
0e7300  movb RL5,0xe3f3
0e7304  cmpb RL5,#0x0
0e7306  jmpr cc_NE,0x0e7340
0e7308  movb RL3,0xe3d8
0e730c  movb 0xe3cb,RL3
0e7310  movb RL2,#0x48
0e7314  movbz r4,0xf431
0e7318  movb [r4+#0xf436],RL2
0e731c  movb RL4,0xf431
0e7320  addb RL4,#0x1
0e7322  andb RL4,#0x1f
0e7326  movb 0xf431,RL4
0e732a  cmpb RL4,0xf430
0e732e  jmpr cc_NE,0x0e7340
0e7330  bset 0xfd96.0x6
0e7332  movb RL1,0xf430
0e7336  addb RL1,#0x1
0e7338  andb RL1,#0x1f
0e733c  movb 0xf430,RL1
0e7340  LAB_0e7340: movb RL4,0xe3d9
0e7344  cmpb RL4,#0x3
0e7346  jmpr cc_NE,0x0e7396
0e7348  movbz r4,0xe3cb
0e734c  sub 0xd4d8,r4
0e7350  mov r12,0xd4d6
0e7354  calls 0x0e7858
0e7358  movbz r4,RL4
0e735a  add 0xd4d8,r4
0e735e  movb RL4,0xe3f3
0e7362  cmpb RL4,#0x0
0e7364  jmpr cc_EQ,0x0e7396
0e7366  movb RL5,#0x48
0e736a  movbz r4,0xf431
0e736e  movb [r4+#0xf436],RL5
0e7372  movb RL4,0xf431
0e7376  addb RL4,#0x1
0e7378  andb RL4,#0x1f
0e737c  movb 0xf431,RL4
0e7380  cmpb RL4,0xf430
0e7384  jmpr cc_NE,0x0e7396
0e7386  bset 0xfd96.0x6
0e7388  movb RL3,0xf430
0e738c  addb RL3,#0x1
0e738e  andb RL3,#0x1f
0e7392  movb 0xf430,RL3
0e7396  LAB_0e7396: movb RL4,0xe3da
0e739a  cmpb RL4,#0x1e
0e739e  jmpr cc_NE,0x0e73cc
0e73a0  movb RL5,0xe3f3
0e73a4  cmpb RL5,0xe3db
0e73a8  jmpr cc_EQ,0x0e73b8
0e73aa  mov r12,#0xe3d5
0e73ae  calls 0x0e7844
0e73b2  movb 0xe3da,0xff1c
0e73b6  jmpr cc_UC,0x0e73d0
0e73b8  LAB_0e73b8: mov r12,#0xe3d5
0e73bc  mov r13,#0x3
0e73be  mov r14,#0xc
0e73c0  mov r15,#0x6
0e73c2  calls 0x0e7812
0e73c6  addb 0xe3da,0xff1e
0e73ca  jmpr cc_UC,0x0e73d0
0e73cc  LAB_0e73cc: subb 0xe3da,0xff1e
0e73d0  LAB_0e73d0: movbz r4,0xe3da
0e73d4  cmp r4,#0x1d
0e73d8  jmpr cc_NE,0x0e73f8
0e73da  movb RL4,0xe3f3
0e73de  cmpb RL4,#0x0
0e73e0  jmpr cc_NE,0x0e73f0
0e73e2  movbz r4,0xe3d8
0e73e6  shl r4,#0x1
0e73e8  mov r5,[r4+#0x4722]
0e73ec  mov 0xd4d8,r5
0e73f0  LAB_0e73f0: movb RL4,0xe3f3
0e73f4  movb 0xe3db,RL4
0e73f8  LAB_0e73f8: movb RL4,0xe3f3
0e73fc  cmpb RL4,#0x0
0e73fe  jmpr cc_NE,0x0e741e
0e7400  cmpb RL6,0xe3dc
0e7404  jmpr cc_NE,0x0e7410
0e7406  mov r12,#0xe3d6
0e740a  calls 0x0e7844
0e740e  jmpr cc_UC,0x0e741e
0e7410  LAB_0e7410: mov r12,#0xe3d6
0e7414  mov r13,#0x3
0e7416  mov r14,#0xc
0e7418  mov r15,#0x6
0e741a  calls 0x0e7812
0e741e  LAB_0e741e: cmpb RL6,#0x27
0e7422  jmpr cc_NE,0x0e742a
0e7424  movb 0xe3dc,0xff1c
0e7428  jmpr cc_UC,0x0e7432
0e742a  LAB_0e742a: movb RL4,#0x1
0e742c  addb RL4,RL6
0e742e  movb 0xe3dc,RL4
0e7432  LAB_0e7432: jb 0xfd9a.0x8,0x0e743a
0e7436  jnb 0xfd98.0xe,0x0e7448
0e743a  LAB_0e743a: movbz r4,0xe3d8
0e743e  shl r4,#0x1
0e7440  mov r5,[r4+#0x4722]
0e7444  mov 0xd4d8,r5
0e7448  LAB_0e7448: movb RL4,0xd4d9
0e744c  movb 0xe3e8,RL4
0e7450  movb RL5,0xd4d8
0e7454  movb 0xe3e9,RL5
0e7458  movb RL6,0xe3f2
0e745c  mov r4,0xfdbe
0e7460  mov 0xd4da,r4
0e7464  movb RL4,0xd4da
0e7468  movb 0xe3ea,RL4
0e746c  movb RL7,0xd4db
0e7470  xorb RL7,RL6
0e7472  movb RL3,RL7
0e7474  cplb RL3
0e7476  andb 0xd4da,RL3
0e747a  movb RL3,RL7
0e747c  andb RL3,RL6
0e747e  orb 0xd4da,RL3
0e7482  movb 0xd4db,RL6
0e7486  mov r4,0xd4da
0e748a  mov 0xfdbe,r4
0e748e  movb RL4,0xe3de
0e7492  cmpb RL4,#0x7
0e7494  jmpr cc_NE,0x0e74ce
0e7496  movbz r4,RL6
0e7498  and r4,#0x3e
0e749c  movbz r5,0xe3dd
0e74a0  and r5,#0x3e
0e74a4  xor r4,r5
0e74a6  cmp r4,#0x3e
0e74aa  jmpr cc_NE,0x0e74b6
0e74ac  mov r12,#0xe3d7
0e74b0  calls 0x0e7844
0e74b4  jmpr cc_UC,0x0e74c4
0e74b6  LAB_0e74b6: mov r12,#0xe3d7
0e74ba  mov r13,#0x3
0e74bc  mov r14,#0xc
0e74be  mov r15,#0x7
0e74c0  calls 0x0e7812
0e74c4  LAB_0e74c4: movb 0xe3dd,RL6
0e74c8  movb 0xe3de,0xff1c
0e74cc  jmpr cc_UC,0x0e74d2
0e74ce  LAB_0e74ce: subb 0xe3de,0xff1e
0e74d2  LAB_0e74d2: movb 0xe3eb,0xff1c
0e74d6  movb 0xe3ec,0xff1c
0e74da  movb 0xe3ed,0xff1c
0e74de  movb 0xe3ee,0xff1c
0e74e2  movb RL4,#0xad
0e74e6  movb 0xe3e7,RL4
0e74ea  jmpr cc_UC,0x0e759a
0e74ec  LAB_0e74ec: mov r12,#0x3
0e74ee  calls 0x0e7796
0e74f2  jmpr cc_UC,0x0e759a
0e74f4  LAB_0e74f4: movb RL4,#0x3b
0e74f8  movb 0xe3e5,RL4
0e74fc  jmpr cc_UC,0x0e759a
0e74fe  LAB_0e74fe: bclr 0xfd9a.0xa
0e7500  bset 0xfd9a.0x1
0e7502  bset 0xfd9a.0x3
0e7504  movb RL4,0xe3f1
0e7508  movb 0xe3cc,RL4
0e750c  movb RL5,0xe3f2
0e7510  movb 0xe3cd,RL5
0e7514  movb RL3,0xe3e6
0e7518  cmpb RL3,#0x0
0e751a  jmpr cc_EQ,0x0e7522
0e751c  subb RL3,#0x1
0e751e  movb 0xe3e6,RL3
0e7522  LAB_0e7522: movbz r4,0xe3f4
0e7526  shl r4,#0x2
0e7528  mov 0xd500,r4
0e752c  movbz r5,0xe3f5
0e7530  shl r5,#0x2
0e7532  mov 0xd502,r5
0e7536  movbz r2,0xe3f6
0e753a  shl r2,#0x2
0e753c  mov 0xd504,r2
0e7540  movbz r3,0xe3f7
0e7544  shl r3,#0x2
0e7546  mov 0xd506,r3
0e754a  bset 0xfd9a.0x6
0e754c  movb RL4,0xe3f7
0e7550  movb 0xe3ce,RL4
0e7554  cplb RL4
0e7556  movb 0xe3cf,RL4
0e755a  movb RL5,0xe3d1
0e755e  movb 0xe3d0,RL5
0e7562  movb RL3,#0x3b
0e7566  movb 0xe3e5,RL3
0e756a  jmpr cc_UC,0x0e759a
0e756c  LAB_0e756c: movb RL4,0xe3e5
0e7570  cmpb RL4,#0xad
0e7574  jmpr cc_NE,0x0e7586
0e7576  mov r12,#0xe3d4
0e757a  mov r13,#0x3
0e757c  mov r14,#0xc
0e757e  mov r15,#0x3
0e7580  calls 0x0e7812
0e7584  jmpr cc_UC,0x0e759a
0e7586  LAB_0e7586: movb RL4,0xe3e5
0e758a  cmpb RL4,#0x3b
0e758e  jmpr cc_EQ,0x0e7598
0e7590  mov r12,#0x3
0e7592  calls 0x0e7796
0e7596  jmpr cc_UC,0x0e759a
0e7598  LAB_0e7598: bclr 0xfd9a.0x6
0e759a  LAB_0e759a: movb RL4,0xe7d7
0e759e  cmpb RL4,#0x0
0e75a0  jmpa cc_EQ,0x0e769a
0e75a4  cmpb RL4,#0x7
0e75a6  jmpa cc_UGT,0x0e769a
0e75aa  movb RL5,0xe3e3
0e75ae  cmpb RL5,#0xff
0e75b2  jmpr cc_NE,0x0e75f4
0e75b4  mov r4,0xc088
0e75b8  and r4,#0x20
0e75bc  cmp r4,#0x0
0e75be  jmpa cc_EQ,0x0e769a
0e75c2  mov r4,0xc088
0e75c6  and r4,#0x1
0e75c8  cmp r4,#0x0
0e75ca  jmpr cc_EQ,0x0e769a
0e75cc  mov r4,0xc088
0e75d0  and r4,#0x400
0e75d4  cmp r4,#0x0
0e75d6  jmpr cc_EQ,0x0e769a
0e75d8  movb 0xe3e3,0xff1c
0e75dc  mov r12,#0xe7d7
0e75e0  mov r13,#0xe7db
0e75e4  addb 0xe7d7,0xff1e
0e75e8  movb RL4,0xe7d7
0e75ec  movbz r14,RL4
0e75ee  calls 0x09aac4
0e75f2  jmpr cc_UC,0x0e769a
0e75f4  LAB_0e75f4: subb 0xe3e3,0xff1e
0e75f8  jmpr cc_UC,0x0e769a
0e75fa  LAB_0e75fa: movb RL4,0xe3e5
0e75fe  cmpb RL4,#0xad
0e7602  jmpr cc_NE,0x0e7614
0e7604  mov r12,#0xe3d4
0e7608  mov r13,#0x3
0e760a  mov r14,#0xc
0e760c  mov r15,#0x2
0e760e  calls 0x0e7812
0e7612  jmpr cc_UC,0x0e769a
0e7614  LAB_0e7614: movb RL4,0xe3e5
0e7618  cmpb RL4,#0x3b
0e761c  jmpr cc_EQ,0x0e7626
0e761e  mov r12,#0x2
0e7620  calls 0x0e7796
0e7624  jmpr cc_UC,0x0e769a
0e7626  LAB_0e7626: bclr 0xfd9a.0x6
0e7628  jmpr cc_UC,0x0e769a
0e762a  LAB_0e762a: jnb 0xfd9a.0x9,0x0e7632
0e762e  calls 0x0e78ea
0e7632  LAB_0e7632: movb RL4,0xe3e5
0e7636  cmpb RL4,#0xad
0e763a  jmpr cc_NE,0x0e764c
0e763c  mov r12,#0xe3d3
0e7640  mov r13,#0x3
0e7642  mov r14,#0xc
0e7644  mov r15,#0x1
0e7646  calls 0x0e7812
0e764a  jmpr cc_UC,0x0e769a
0e764c  LAB_0e764c: movb RL4,0xe3e5
0e7650  cmpb RL4,#0x3b
0e7654  jmpr cc_EQ,0x0e765e
0e7656  mov r12,#0x1
0e7658  calls 0x0e7796
0e765c  jmpr cc_UC,0x0e769a
0e765e  LAB_0e765e: bclr 0xfd9a.0x6
0e7660  jmpr cc_UC,0x0e769a
0e7662  LAB_0e7662: movb RL4,#0x12
0e7666  movb 0xe3e7,RL4
0e766a  movb RL5,#0x32
0e766e  movb 0xe3e8,RL5
0e7672  movb 0xe3e9,0xff1c
0e7676  movb 0xe3ea,0xff1c
0e767a  movb 0xe3eb,0xff1c
0e767e  movb 0xe3ec,0xff1c
0e7682  movb RL3,0xe7d6
0e7686  movb 0xe3ed,RL3
0e768a  movb RL2,0xe7d7
0e768e  movb 0xe3ee,RL2
0e7692  movb RL1,#0x12
0e7696  movb 0xe3e5,RL1
0e769a  LAB_0e769a: movb RL4,0xe3e5
0e769e  cmpb RL4,#0x3b
0e76a2  jmpr cc_NE,0x0e76de
0e76a4  bclr 0xfd9a.0x2
0e76a6  movb RL5,#0x3b
0e76aa  movb 0xe3e7,RL5
0e76ae  movb RL3,0xe7d6
0e76b2  movb 0xe3e8,RL3
0e76b6  movb RL2,0xe7d7
0e76ba  movb 0xe3e9,RL2
0e76be  movb RL1,0xe3e6
0e76c2  cmpb RL1,#0xff
0e76c6  jmpr cc_EQ,0x0e76ce
0e76c8  addb RL1,#0x1
0e76ca  movb 0xe3e6,RL1
0e76ce  LAB_0e76ce: movb 0xe3eb,0xff1c
0e76d2  movb 0xe3ec,0xff1c
0e76d6  movb 0xe3ed,0xff1c
0e76da  movb 0xe3ee,0xff1c
0e76de  LAB_0e76de: mov r4,0xc0b6
0e76e2  and r4,#0x1e
0e76e6  cmp r4,#0x0
0e76e8  jmpr cc_NE,0x0e76f6
0e76ea  mov r4,0xc0b8
0e76ee  and r4,#0x1e
0e76f2  cmp r4,#0x0
0e76f4  jmpr cc_EQ,0x0e76fc
0e76f6  LAB_0e76f6: mov r12,#0xb
0e76f8  calls 0x0e7796
0e76fc  LAB_0e76fc: jnb 0xfd9a.0x5,0x0e7706
0e7700  mov r12,#0xa
0e7702  calls 0x0e7796
0e7706  LAB_0e7706: jb 0xfd9a.0x7,0x0e770e
0e770a  jb 0xfdf0.0xe,0x0e7714
0e770e  LAB_0e770e: mov r12,#0x9
0e7710  calls 0x0e7796
0e7714  LAB_0e7714: movb RL4,0xe7d7
0e7718  cmpb RL4,#0x1
0e771a  jmpr cc_ULE,0x0e7740
0e771c  cmpb RL4,#0x7
0e771e  jmpr cc_UGT,0x0e773c
0e7720  movb RL5,0xe3e4
0e7724  cmpb RL5,#0x33
0e7728  jmpr cc_NC,0x0e7734
0e772a  addb RL5,#0x1
0e772c  movb 0xe3e4,RL5
0e7730  bset 0xfd9a.0x4
0e7732  jmpr cc_UC,0x0e7746
0e7734  LAB_0e7734: jb 0xfd9a.0x0,0x0e7746
0e7738  bclr 0xfd9a.0x4
0e773a  jmpr cc_UC,0x0e7746
0e773c  LAB_0e773c: bset 0xfd9a.0x3
0e773e  jmpr cc_UC,0x0e7746
0e7740  LAB_0e7740: jb 0xfd9a.0x0,0x0e7746
0e7744  bclr 0xfd9a.0x4
0e7746  LAB_0e7746: mov r12,#0xe3e7
0e774a  calls 0x0e77e4
0e774e  movb 0xe3ef,RL4
0e7752  calls 0x0e7802
0e7756  mov r6,[r0+]
0e7758  mov r7,[r0+]
0e775a  rets
*/
