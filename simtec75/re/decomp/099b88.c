// sys_wdm_exchange @ 099b88  (1846 bytes)

/* Talks to the monitoring chip every 10 ms (task 0x32, pointer 0x92FC0). The chip is the SPI
   master; the ECU only lays its 9 bytes ready. Hello, start frame, then question and answer: 40
   questions in fixed order, answered by four tests. Every 30th answer is wrong on purpose and the
   chip must count it. Also swaps the life bits. Restarts the ECU (09a2fa) with a reason code: 1 no
   frame, 2 bad checksum, 3 unknown header, 4 throttle or driver chip did not switch off in the
   start test, 5 wrong hello, 6 wrong order or chip did not count, 7 life bits stand still, 8 ROM
   test, 9 monitor value damaged, 10 checksum, 11 boot self-test */

void sys_wdm_exchange(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  if (v_wdm_state == '\0') {
    v_wdm_tx_frame = 0x12;
    DAT_00cd87 = 0x32;
    DAT_00cd88 = 0;
    DAT_00cd89 = 0;
    DAT_00cd8a = 0;
    DAT_00cd8b = 0;
    DAT_00cd8c = v_rstcnt_a;
    DAT_00cd8d = v_rstcnt_mon;
    v_wdm_state = '\x12';
  }
  else if ((DAT_00cf15 < 2) && ((v_spi_req & 0x40) == 0)) {
    sys_wdm_errcnt_dec(0xcf16);
    DAT_00cf15 = 0;
    cVar3 = sys_xor8(0xcd7d);
    if (cVar3 == DAT_00cd85) {
      if (v_wdm_rx_frame == '\x12') {
        if (v_wdm_state == '\x12') {
          DAT_00cf22 = DAT_00cd7e;
          DAT_00cf23 = DAT_00cd7f;
          DAT_00cf24 = DAT_00cd80;
          DAT_00cf25 = DAT_00cd81;
          if (DAT_00cd7f == 0x32) {
            DAT_00cf0f = DAT_00cd82;
            DAT_00cf10 = DAT_00cd83;
            if ((1 < DAT_00cd83) && (DAT_00cd82 != 0)) {
              v_mon_status = v_mon_status | 0x10;
            }
            if (((DAT_00fde2 & 0x400) != 0) || ((DAT_00cdcb & 2) == 0)) {
              sys_wdm_error_reset(4);
            }
            v_mon_status = v_mon_status & 0xfffb;
            v_wdm_tx_frame = 0xcf;
            DAT_00cd87 = 0;
            DAT_00cd88 = 0;
            DAT_00cd89 = 0;
            DAT_00cd8a = (undefined1)DAT_00fdd8;
            DAT_00cd8b = (undefined1)((ushort)DAT_00fdd8 >> 8);
            DAT_00cd8c = 0;
            DAT_00cd8d = 0;
            if (v_wdm_state != ';') {
              v_wdm_state = -0x31;
            }
          }
          else {
            sys_wdm_error_reset(5);
          }
        }
        else if (v_wdm_state == -0x53) {
LAB_09a0d0:
          sys_wdm_errcnt_inc(0xcf17,3,0xc,3);
        }
        else if (v_wdm_state != ';') goto LAB_09a0ea;
      }
      else if (v_wdm_rx_frame == -0x31) {
        if ((v_wdm_state != -0x31) && (v_wdm_state != ';')) {
          if (v_wdm_state == -0x53) goto LAB_09a0d0;
          goto LAB_09a0ea;
        }
        DAT_00ced7 = DAT_00cd81;
        DAT_00ced8 = DAT_00cd82;
        DAT_00ced9 = DAT_00cd83;
        DAT_00ceda = DAT_00cd84;
        v_mon_status = v_mon_status | 0x40;
        v_wdm_rx_byte = DAT_00cd81;
        DAT_00cf12 = ~DAT_00cd81;
        DAT_00cf13 = DAT_00cf14;
        v_wdm_seed = uRam09343a;
        uVar4 = sys_wdm_answer_0();
        v_wdm_seed._1_1_ = (byte)((ushort)uVar4 >> 8);
        DAT_00cd87 = v_wdm_seed._1_1_;
        v_wdm_seed._0_1_ = (byte)uVar4;
        DAT_00cd88 = (byte)v_wdm_seed;
        DAT_00cf1f = 1;
        v_wdm_seed = CONCAT11(DAT_00cd7f,DAT_00cd7f);
        v_mon_alive_bits = v_wdm_seed;
        DAT_00cd89 = DAT_00cd7f;
        DAT_00cf20 = DAT_00cd7f;
        DAT_00cd8a = (undefined1)DAT_00fdd8;
        DAT_00cd8b = (undefined1)((ushort)DAT_00fdd8 >> 8);
        DAT_00cd8c = DAT_00cf0c;
        v_wdm_state = -0x53;
LAB_09a058:
        DAT_00cf0c = 0;
        v_wdm_tx_frame = 0xad;
        DAT_00cd8d = DAT_00cf0d;
      }
      else {
        if (v_wdm_rx_frame == -0x53) {
          if (7 < v_rstcnt_mon) {
LAB_09a0bc:
            v_wdm_state = ';';
            goto LAB_09a0f4;
          }
          sys_wdm_errcnt_dec(0xcf17);
          bVar2 = DAT_00cd7e;
          if ((v_wdm_state == -0x53) || (v_wdm_state == ';')) {
            DAT_00ced7 = DAT_00cd81;
            DAT_00ced8 = DAT_00cd82;
            DAT_00ced9 = DAT_00cd83;
            DAT_00ceda = DAT_00cd84;
            v_wdm_rx_byte = DAT_00cd81;
            DAT_00cf12 = ~DAT_00cd81;
            DAT_00cf13 = DAT_00cf14;
            uVar5 = v_mon_status | 0x40;
            if ((v_mon_status & 1) != 0) {
              if ((DAT_00cd7e & 0x80) == 0) {
                uVar5 = v_mon_status & 0xfffe | 0x40;
              }
              else {
                uVar5 = v_mon_status | 0x50;
              }
            }
            v_mon_status = uVar5;
            bVar1 = DAT_00cd7e & 0x3f;
            if (bVar1 < 0x28) {
              DAT_00cf1c = DAT_00cd7e & 3;
              v_wdm_question = bVar1 >> 2;
              v_wdm_seed = *(undefined2 *)((uint3)v_wdm_question * 2 + 0x9343a);
              if (DAT_00cf1c == 0) {
                v_wdm_answer = sys_wdm_answer_0(v_wdm_seed);
              }
              else if (DAT_00cf1c == 1) {
                v_wdm_answer = sys_wdm_answer_1(v_wdm_seed);
              }
              else if (DAT_00cf1c == 2) {
                v_wdm_answer = sys_wdm_answer_2(v_wdm_seed);
              }
              else if (DAT_00cf1c == 3) {
                v_wdm_answer = sys_wdm_answer_3(v_wdm_seed);
              }
            }
            if (((bVar2 & 3) == 2) && (DAT_00cd80 == '\0')) {
              v_wdm_qa_group = v_wdm_question;
              (&v_sched_q1)[v_sched_q1_wr] = 0x59;
              v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
              if (v_sched_q1_wr == v_sched_q1_rd) {
                v_sys_flags = v_sys_flags | 0x400;
                v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
              }
            }
            if ((bVar2 & 3) == 3) {
              v_wdm_answer = v_wdm_answer - (ushort)v_wdm_qa_group;
              uVar5 = sys_wdm_answer_idx(v_wdm_qa_answer);
              v_wdm_answer = v_wdm_answer + (uVar5 & 0xff);
              if (DAT_00cd80 != '\0') {
                (&v_sched_q1)[v_sched_q1_wr] = 0x59;
                v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
                if (v_sched_q1_wr == v_sched_q1_rd) {
                  v_sys_flags = v_sys_flags | 0x400;
                  v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
                }
              }
            }
            if (DAT_00cf1d < 0x1e) {
              DAT_00cf1d = DAT_00cf1d + 1;
            }
            else if (DAT_00cd80 == DAT_00cf1e) {
              sys_wdm_errcnt_inc(0xcf18,3,0xc,6);
              DAT_00cf1d = DAT_00cf1d - 1;
            }
            else {
              sys_wdm_errcnt_dec(0xcf18);
              DAT_00cf1d = 0;
            }
            if (DAT_00cf1d == 0x1d) {
              if (DAT_00cd80 == '\0') {
                v_wdm_answer = *(short *)((uint3)v_wdm_question * 2 + 0x9343a);
              }
              DAT_00cf1e = DAT_00cd80;
            }
            if (DAT_00cd80 == '\0') {
              if (bVar1 == DAT_00cf1f) {
                sys_wdm_errcnt_dec(0xcf19);
              }
              else {
                sys_wdm_errcnt_inc(0xcf19,3,0xc,6);
              }
            }
            bVar2 = DAT_00cd7f;
            if (bVar1 == 0x27) {
              DAT_00cf1f = 0;
            }
            else {
              DAT_00cf1f = bVar1 + 1;
            }
            if (((v_mon_status & 0x100) != 0) || ((DAT_00fd92 & 0x4000) != 0)) {
              v_wdm_answer = *(short *)((uint3)v_wdm_question * 2 + 0x9343a);
            }
            DAT_00cd87 = v_wdm_answer._1_1_;
            DAT_00cd88 = (byte)v_wdm_answer;
            v_wdm_seed._0_1_ = (byte)v_mon_alive_bits;
            DAT_00cd89 = (byte)v_wdm_seed;
            v_wdm_seed._1_1_ = (byte)((ushort)v_mon_alive_bits >> 8);
            v_wdm_seed = CONCAT11(DAT_00cd7f,
                                  (byte)v_wdm_seed & ~(DAT_00cd7f ^ v_wdm_seed._1_1_) |
                                  (DAT_00cd7f ^ v_wdm_seed._1_1_) & DAT_00cd7f);
            v_mon_alive_bits = v_wdm_seed;
            if (DAT_00cf21 == '\a') {
              if ((DAT_00cd7f & 0x3e ^ DAT_00cf20 & 0x3e) == 0x3e) {
                sys_wdm_errcnt_dec(0xcf1a);
              }
              else {
                sys_wdm_errcnt_inc(0xcf1a,3,0xc,7);
              }
              DAT_00cf20 = bVar2;
              DAT_00cf21 = '\0';
            }
            else {
              DAT_00cf21 = DAT_00cf21 + '\x01';
            }
            DAT_00cd8a = (undefined1)DAT_00fdd8;
            DAT_00cd8b = (undefined1)((ushort)DAT_00fdd8 >> 8);
            DAT_00cd8c = DAT_00cf0c;
            goto LAB_09a058;
          }
        }
        else {
          if (v_wdm_rx_frame == ';') {
            DAT_00cf0f = DAT_00cd7e;
            DAT_00cf10 = DAT_00cd7f;
            if (DAT_00cf28 != '\0') {
              DAT_00cf28 = DAT_00cf28 + -1;
            }
            DAT_00ced7 = DAT_00cd81;
            DAT_00ced8 = DAT_00cd82;
            DAT_00ced9 = DAT_00cd83;
            DAT_00ceda = DAT_00cd84;
            v_mon_status = v_mon_status & 0xfbff | 0x4a;
            v_wdm_rx_byte = DAT_00cd81;
            DAT_00cf12 = ~DAT_00cd81;
            DAT_00cf13 = DAT_00cf14;
            goto LAB_09a0bc;
          }
          if (v_wdm_state == -0x53) goto LAB_09a0d0;
          if (v_wdm_state == ';') {
            v_mon_status = v_mon_status & 0xffbf;
            goto LAB_09a0f4;
          }
        }
LAB_09a0ea:
        sys_wdm_error_reset(3);
      }
LAB_09a0f4:
      if ((v_rstcnt_mon != 0) && (v_rstcnt_mon < 8)) {
        if (DAT_00e7ce == 0xff) {
          if ((((v_crc_status & 0x20) != 0) && ((v_crc_status & 1) != 0)) &&
             ((v_crc_status & 0x400) != 0)) {
            DAT_00e7ce = 0;
            v_rstcnt_mon = v_rstcnt_mon - 1;
            sys_pair8_write(0xe7e2,0xe7e6,v_rstcnt_mon);
          }
        }
        else {
          DAT_00e7ce = DAT_00e7ce + 1;
        }
      }
    }
    else if (v_wdm_state == -0x53) {
      sys_wdm_errcnt_inc(0xcf17,3,0xc,2);
    }
    else {
      if (v_wdm_state == ';') goto LAB_09a1a4;
      sys_wdm_error_reset(2);
    }
  }
  else {
    if ((v_mon_status & 0x200) != 0) {
      sys_wdm_ssc_recover();
    }
    if (v_wdm_state == -0x53) {
      sys_wdm_errcnt_inc(0xcf16,3,0xc,1);
    }
    else if (v_wdm_state == ';') {
LAB_09a1a4:
      v_mon_status = v_mon_status & 0xffbf;
    }
    else {
      sys_wdm_error_reset(1);
    }
  }
  if (v_wdm_state == ';') {
    v_wdm_tx_frame = 0x3b;
    DAT_00cd87 = v_rstcnt_a;
    DAT_00cd88 = v_rstcnt_mon;
    if (DAT_00cf28 != -1) {
      DAT_00cf28 = DAT_00cf28 + '\x01';
    }
    if ((v_mon_status & 0x1000) == 0) {
      DAT_00cd8a = (undefined1)DAT_00fdd8;
      DAT_00cd8b = (undefined1)((ushort)DAT_00fdd8 >> 8);
      DAT_00cd8c = DAT_00cf0c;
      DAT_00cf0c = 0;
      DAT_00cd8d = DAT_00cf0d;
      v_mon_status = v_mon_status & 0xfffb;
    }
    else {
      DAT_00cd8a = 0;
      DAT_00cd8b = 0;
      DAT_00cd8c = 0;
      DAT_00cd8d = 0;
      v_mon_status = v_mon_status & 0xfffb;
    }
  }
  if (((DAT_00f3a0 & 0x3e) != 0) || (sys_pair16_check(0xf3a0,0xf3b4), (PSW & 0x40) != 0)) {
    sys_wdm_error_reset(0xb);
  }
  if ((v_mon_status & 0x20) != 0) {
    sys_wdm_error_reset(10);
  }
  if (((v_mon_status & 0x80) != 0) || ((DAT_00fdfe & 0x800) == 0)) {
    sys_wdm_error_reset(9);
  }
  if (1 < v_rstcnt_mon) {
    if (7 < v_rstcnt_mon) {
      v_mon_status = v_mon_status | 8;
      goto LAB_09a2aa;
    }
    if (DAT_00cf26 < 0x33) {
      DAT_00cf26 = DAT_00cf26 + 1;
      v_mon_status = v_mon_status | 0x10;
      goto LAB_09a2aa;
    }
  }
  if ((v_mon_status & 1) == 0) {
    v_mon_status = v_mon_status & 0xffef;
  }
LAB_09a2aa:
  DAT_00cd8e = sys_xor8(0xcd86);
  sys_wdm_ssc_start();
  return;
}


/* ---- disassembly ----
099b88  mov [-r0],r6
099b8a  movb RL1,0xcf27
099b8e  jmpa cc_EQ,0x09a1a8
099b92  movb RL2,0xcf15
099b96  cmpb RL2,#0x1
099b98  jmpa cc_UGT,0x09a170
099b9c  jnb 0xfdea.0x6,0x099ba4
099ba0  jmpa cc_UC,0x09a170
099ba4  LAB_099ba4: mov r12,#0xcf16
099ba8  calls 0x09a3c6
099bac  movb 0xcf15,0xff1c
099bb0  mov r12,#0xcd7d
099bb4  calls 0x09a35c
099bb8  cmpb RL4,0xcd85
099bbc  jmpa cc_NE,0x09a142
099bc0  movb RL6,0xcd7d
099bc4  cmpb RL6,#0x12
099bc8  jmpr cc_EQ,0x099be6
099bca  cmpb RL6,#0xcf
099bce  jmpa cc_EQ,0x099cae
099bd2  cmpb RL6,#0xad
099bd6  jmpa cc_EQ,0x099d7e
099bda  cmpb RL6,#0x3b
099bde  jmpa cc_EQ,0x09a064
099be2  jmpa cc_UC,0x09a0c6
099be6  LAB_099be6: movb RL6,0xcf27
099bea  cmpb RL6,#0x12
099bee  jmpa cc_NE,0x099c96
099bf2  movb RL1,0xcd7e
099bf6  movb 0xcf22,RL1
099bfa  movb RL2,0xcd7f
099bfe  movb 0xcf23,RL2
099c02  movb RL3,0xcd80
099c06  movb 0xcf24,RL3
099c0a  movb RL4,0xcd81
099c0e  movb 0xcf25,RL4
099c12  cmpb RL2,#0x32
099c16  jmpa cc_NE,0x099c8c
099c1a  movb RL5,0xcd82
099c1e  movb 0xcf0f,RL5
099c22  movb RL6,0xcd83
099c26  movb 0xcf10,RL6
099c2a  cmpb RL6,#0x1
099c2c  jmpr cc_ULE,0x099c34
099c2e  cmpb RL5,#0x0
099c30  jmpr cc_EQ,0x099c34
099c32  bset 0xfd94.0x4
099c34  LAB_099c34: jb 0xfde2.0xa,0x099c40
099c38  movb RL6,0xcdcb
099c3c  jb r6.0x1,0x099c46
099c40  LAB_099c40: mov r12,#0x4
099c42  calls 0x09a2fa
099c46  LAB_099c46: bclr 0xfd94.0x2
099c48  movb RL6,#0xcf
099c4c  movb 0xcd86,RL6
099c50  movb 0xcd87,0xff1c
099c54  movb 0xcd88,0xff1c
099c58  movb 0xcd89,0xff1c
099c5c  movb RL1,0xfdd8
099c60  movb 0xcd8a,RL1
099c64  mov r12,0xfdd8
099c68  shr r12,#0x8
099c6a  mov r1,r12
099c6c  movb 0xcd8b,RL1
099c70  movb 0xcd8c,0xff1c
099c74  movb 0xcd8d,0xff1c
099c78  movb RL1,0xcf27
099c7c  cmpb RL1,#0x3b
099c80  jmpa cc_EQ,0x09a0f4
099c84  movb 0xcf27,RL6
099c88  jmpa cc_UC,0x09a0f4
099c8c  LAB_099c8c: mov r12,#0x5
099c8e  calls 0x09a2fa
099c92  jmpa cc_UC,0x09a0f4
099c96  LAB_099c96: movb RL6,0xcf27
099c9a  cmpb RL6,#0xad
099c9e  jmpa cc_EQ,0x09a0d0
099ca2  cmpb RL6,#0x3b
099ca6  jmpa cc_EQ,0x09a0f4
099caa  jmpa cc_UC,0x09a0ea
099cae  LAB_099cae: movb RL6,0xcf27
099cb2  cmpb RL6,#0xcf
099cb6  jmpr cc_EQ,0x099cc0
099cb8  cmpb RL6,#0x3b
099cbc  jmpa cc_NE,0x099d6e
099cc0  LAB_099cc0: movb RL6,0xcd81
099cc4  movb 0xced7,RL6
099cc8  movb RL6,0xcd82
099ccc  movb 0xced8,RL6
099cd0  movb RL6,0xcd83
099cd4  movb 0xced9,RL6
099cd8  movb RL6,0xcd84
099cdc  movb 0xceda,RL6
099ce0  bset 0xfd94.0x6
099ce2  movb RL6,0xcd81
099ce6  movb 0xcf11,RL6
099cea  cplb RL6
099cec  movb 0xcf12,RL6
099cf0  movb RL1,0xcf14
099cf4  movb 0xcf13,RL1
099cf8  caseD_1: mov r12,0xb43a
099cfc  mov 0xe7c8,r12
099d00  calls 0x09a3fe
099d04  mov 0xe7c8,r4
099d08  movb RL6,0xe7c9
099d0c  movb 0xcd87,RL6
099d10  movb RL1,0xe7c8
099d14  movb 0xcd88,RL1
099d18  movb RL2,#0x1
099d1a  movb 0xcf1f,RL2
099d1e  movb RL6,0xcd7f
099d22  movb 0xe7c8,RL6
099d26  movb 0xe7c9,RL6
099d2a  mov r12,0xe7c8
099d2e  mov 0xfdee,r12
099d32  movb 0xcd89,RL6
099d36  movb 0xcf20,RL6
099d3a  movb RL1,0xfdd8
099d3e  movb 0xcd8a,RL1
099d42  mov r13,0xfdd8
099d46  shr r13,#0x8
099d48  mov r1,r13
099d4a  movb 0xcd8b,RL1
099d4e  movb RL1,0xcf0c
099d52  movb 0xcd8c,RL1
099d56  movb 0xcf0c,0xff1c
099d5a  movb RL1,0xcf0d
099d5e  movb 0xcd8d,RL1
099d62  movb RL3,#0xad
099d66  movb 0xcf27,RL3
099d6a  jmpa cc_UC,0x09a058
099d6e  LAB_099d6e: movb RL6,0xcf27
099d72  cmpb RL6,#0xad
099d76  jmpa cc_NE,0x09a0ea
099d7a  jmpa cc_UC,0x09a0d0
099d7e  LAB_099d7e: movb RL6,0xe7e2
099d82  cmpb RL6,#0x7
099d84  jmpa cc_UGT,0x09a0bc
099d88  mov r12,#0xcf17
099d8c  calls 0x09a3c6
099d90  movb RL6,0xcf27
099d94  cmpb RL6,#0xad
099d98  jmpr cc_EQ,0x099da2
099d9a  cmpb RL6,#0x3b
099d9e  jmpa cc_NE,0x09a0ea
099da2  LAB_099da2: movb RL6,0xcd81
099da6  movb 0xced7,RL6
099daa  movb RL6,0xcd82
099dae  movb 0xced8,RL6
099db2  movb RL6,0xcd83
099db6  movb 0xced9,RL6
099dba  movb RL6,0xcd84
099dbe  movb 0xceda,RL6
099dc2  bset 0xfd94.0x6
099dc4  movb RL6,0xcd81
099dc8  movb 0xcf11,RL6
099dcc  cplb RL6
099dce  movb 0xcf12,RL6
099dd2  movb RL1,0xcf14
099dd6  movb 0xcf13,RL1
099dda  jnb 0xfd94.0x0,0x099dec
099dde  movb RL2,0xcd7e
099de2  jnb r2.0x7,0x099dea
099de6  bset 0xfd94.0x4
099de8  jmpr cc_UC,0x099dec
099dea  LAB_099dea: bclr 0xfd94.0x0
099dec  LAB_099dec: movb RL6,0xcd7e
099df0  andb RL6,#0x3f
099df4  cmpb RL6,#0x28
099df8  jmpr cc_NC,0x099e5e
099dfa  movb RL1,RL6
099dfc  andb RL1,#0x3
099dfe  movb 0xcf1c,RL1
099e02  movbz r2,RL6
099e04  shr r2,#0x2
099e06  movb 0xcf1b,RL2
099e0a  movbz r12,RL2
099e0c  shl r12,#0x1
099e0e  mov r13,[r12+#0xb43a]
099e12  mov 0xe7c8,r13
099e16  cmpb RL1,#0x0
099e18  jmpr cc_EQ,0x099e44
099e1a  cmpb RL1,#0x1
099e1c  jmpr cc_EQ,0x099e52
099e1e  cmpb RL1,#0x2
099e20  jmpr cc_EQ,0x099e28
099e22  cmpb RL1,#0x3
099e24  jmpr cc_EQ,0x099e36
099e26  jmpr cc_UC,0x099e5e
099e28  LAB_099e28: mov r12,0xe7c8
099e2c  calls 0x09a676
099e30  mov 0xe7c6,r4
099e34  jmpr cc_UC,0x099e5e
099e36  LAB_099e36: mov r12,0xe7c8
099e3a  calls 0x09a82a
099e3e  mov 0xe7c6,r4
099e42  jmpr cc_UC,0x099e5e
099e44  LAB_099e44: mov r12,0xe7c8
099e48  calls 0x09a3fe
099e4c  mov 0xe7c6,r4
099e50  jmpr cc_UC,0x099e5e
099e52  LAB_099e52: mov r12,0xe7c8
099e56  calls 0x09a586
099e5a  mov 0xe7c6,r4
099e5e  LAB_099e5e: movbz r12,RL6
099e60  and r12,#0x3
099e62  cmp r12,#0x2
099e64  jmpr cc_NE,0x099ea6
099e66  movb RL1,0xcd80
099e6a  cmpb RL1,#0x0
099e6c  jmpr cc_NE,0x099ea6
099e6e  movb RL1,0xcf1b
099e72  movb 0xcf0e,RL1
099e76  movb RL2,#0x59
099e7a  movbz r13,0xce0e
099e7e  movb [r13+#0xce13],RL2
099e82  movb RL1,0xce0e
099e86  addb RL1,#0x1
099e88  andb RL1,#0x3f
099e8c  movb 0xce0e,RL1
099e90  cmpb RL1,0xce0d
099e94  jmpr cc_NE,0x099ea6
099e96  bset 0xfd96.0xa
099e98  movb RL3,0xce0d
099e9c  addb RL3,#0x1
099e9e  andb RL3,#0x3f
099ea2  movb 0xce0d,RL3
099ea6  LAB_099ea6: cmp r12,#0x3
099ea8  jmpr cc_NE,0x099ef8
099eaa  movbz r12,0xcf0e
099eae  sub 0xe7c6,r12
099eb2  mov r12,0xe7c4
099eb6  calls 0x09a3da
099eba  movbz r12,RL4
099ebc  add 0xe7c6,r12
099ec0  movb RL1,0xcd80
099ec4  cmpb RL1,#0x0
099ec6  jmpr cc_EQ,0x099ef8
099ec8  movb RL1,#0x59
099ecc  movbz r12,0xce0e
099ed0  movb [r12+#0xce13],RL1
099ed4  movb RL2,0xce0e
099ed8  addb RL2,#0x1
099eda  andb RL2,#0x3f
099ede  movb 0xce0e,RL2
099ee2  cmpb RL2,0xce0d
099ee6  jmpr cc_NE,0x099ef8
099ee8  bset 0xfd96.0xa
099eea  movb RL3,0xce0d
099eee  addb RL3,#0x1
099ef0  andb RL3,#0x3f
099ef4  movb 0xce0d,RL3
099ef8  LAB_099ef8: movb RL1,0xcf1d
099efc  cmpb RL1,#0x1e
099f00  jmpr cc_C,0x099f2e
099f02  movb RL2,0xcd80
099f06  cmpb RL2,0xcf1e
099f0a  jmpr cc_EQ,0x099f1a
099f0c  mov r12,#0xcf18
099f10  calls 0x09a3c6
099f14  movb 0xcf1d,0xff1c
099f18  jmpr cc_UC,0x099f32
099f1a  LAB_099f1a: mov r12,#0xcf18
099f1e  mov r13,#0x3
099f20  mov r14,#0xc
099f22  mov r15,#0x6
099f24  calls 0x09a3a6
099f28  addb 0xcf1d,0xff1e
099f2c  jmpr cc_UC,0x099f32
099f2e  LAB_099f2e: subb 0xcf1d,0xff1e
099f32  LAB_099f32: movbz r12,0xcf1d
099f36  cmp r12,#0x1d
099f3a  jmpr cc_NE,0x099f5a
099f3c  movb RL1,0xcd80
099f40  cmpb RL1,#0x0
099f42  jmpr cc_NE,0x099f52
099f44  movbz r12,0xcf1b
099f48  shl r12,#0x1
099f4a  mov r13,[r12+#0xb43a]
099f4e  mov 0xe7c6,r13
099f52  LAB_099f52: movb RL1,0xcd80
099f56  movb 0xcf1e,RL1
099f5a  LAB_099f5a: movb RL1,0xcd80
099f5e  cmpb RL1,#0x0
099f60  jmpr cc_NE,0x099f80
099f62  cmpb RL6,0xcf1f
099f66  jmpr cc_NE,0x099f72
099f68  mov r12,#0xcf19
099f6c  calls 0x09a3c6
099f70  jmpr cc_UC,0x099f80
099f72  LAB_099f72: mov r12,#0xcf19
099f76  mov r13,#0x3
099f78  mov r14,#0xc
099f7a  mov r15,#0x6
099f7c  calls 0x09a3a6
099f80  LAB_099f80: movbz r12,RL6
099f82  cmp r12,#0x27
099f86  jmpr cc_NE,0x099f8e
099f88  movb 0xcf1f,0xff1c
099f8c  jmpr cc_UC,0x099f94
099f8e  LAB_099f8e: addb RL6,#0x1
099f90  movb 0xcf1f,RL6
099f94  LAB_099f94: jb 0xfd94.0x8,0x099f9c
099f98  jnb 0xfd92.0xe,0x099faa
099f9c  LAB_099f9c: movbz r6,0xcf1b
099fa0  shl r6,#0x1
099fa2  mov r12,[r6+#0xb43a]
099fa6  mov 0xe7c6,r12
099faa  LAB_099faa: movb RL6,0xe7c7
099fae  movb 0xcd87,RL6
099fb2  movb RL1,0xe7c6
099fb6  movb 0xcd88,RL1
099fba  movb RL6,0xcd7f
099fbe  mov r12,0xfdee
099fc2  mov 0xe7c8,r12
099fc6  movb RL2,0xe7c8
099fca  movb 0xcd89,RL2
099fce  movb RL1,RL6
099fd0  xorb RL1,0xe7c9
099fd4  movb RL3,RL1
099fd6  cplb RL3
099fd8  andb 0xe7c8,RL3
099fdc  andb RL1,RL6
099fde  orb 0xe7c8,RL1
099fe2  movb 0xe7c9,RL6
099fe6  mov r12,0xe7c8
099fea  mov 0xfdee,r12
099fee  movb RL1,0xcf21
099ff2  cmpb RL1,#0x7
099ff4  jmpr cc_NE,0x09a02e
099ff6  movb RL2,RL6
099ff8  and r2,#0x3e
099ffc  movb RL3,0xcf20
09a000  and r3,#0x3e
09a004  xor r2,r3
09a006  cmp r2,#0x3e
09a00a  jmpr cc_NE,0x09a016
09a00c  mov r12,#0xcf1a
09a010  calls 0x09a3c6
09a014  jmpr cc_UC,0x09a024
09a016  LAB_09a016: mov r12,#0xcf1a
09a01a  mov r13,#0x3
09a01c  caseD_89: mov r14,#0xc
09a01e  mov r15,#0x7
09a020  calls 0x09a3a6
09a024  LAB_09a024: movb 0xcf20,RL6
09a028  movb 0xcf21,0xff1c
09a02c  jmpr cc_UC,0x09a032
09a02e  LAB_09a02e: subb 0xcf21,0xff1e
09a032  LAB_09a032: movb RL6,0xfdd8
09a036  movb 0xcd8a,RL6
09a03a  mov r6,0xfdd8
09a03e  shr r6,#0x8
09a040  movb 0xcd8b,RL6
09a044  movb RL6,0xcf0c
09a048  movb 0xcd8c,RL6
09a04c  movb 0xcf0c,0xff1c
09a050  movb RL6,0xcf0d
09a054  movb 0xcd8d,RL6
09a058  LAB_09a058: movb RL6,#0xad
09a05c  movb 0xcd86,RL6
09a060  jmpa cc_UC,0x09a0f4
09a064  LAB_09a064: bclr 0xfd94.0xa
09a066  bset 0xfd94.0x1
09a068  bset 0xfd94.0x3
09a06a  movb RL6,0xcd7e
09a06e  movb 0xcf0f,RL6
09a072  movb RL1,0xcd7f
09a076  movb 0xcf10,RL1
09a07a  movb RL2,0xcf28
09a07e  jmpr cc_EQ,0x09a084
09a080  addb 0xcf28,0xff1e
09a084  LAB_09a084: movb RL6,0xcd81
09a088  movb 0xced7,RL6
09a08c  movb RL6,0xcd82
09a090  movb 0xced8,RL6
09a094  movb RL6,0xcd83
09a098  movb 0xced9,RL6
09a09c  movb RL6,0xcd84
09a0a0  movb 0xceda,RL6
09a0a4  bset 0xfd94.0x6
09a0a6  movb RL6,0xcd81
09a0aa  movb 0xcf11,RL6
09a0ae  cplb RL6
09a0b0  movb 0xcf12,RL6
09a0b4  movb RL1,0xcf14
09a0b8  movb 0xcf13,RL1
09a0bc  LAB_09a0bc: movb RL6,#0x3b
09a0c0  movb 0xcf27,RL6
09a0c4  jmpr cc_UC,0x09a0f4
09a0c6  LAB_09a0c6: movb RL6,0xcf27
09a0ca  cmpb RL6,#0xad
09a0ce  jmpr cc_NE,0x09a0e0
09a0d0  LAB_09a0d0: mov r12,#0xcf17
09a0d4  mov r13,#0x3
09a0d6  mov r14,#0xc
09a0d8  mov r15,#0x3
09a0da  calls 0x09a3a6
09a0de  jmpr cc_UC,0x09a0f4
09a0e0  LAB_09a0e0: movb RL6,0xcf27
09a0e4  cmpb RL6,#0x3b
09a0e8  jmpr cc_EQ,0x09a0f2
09a0ea  LAB_09a0ea: mov r12,#0x3
09a0ec  calls 0x09a2fa
09a0f0  jmpr cc_UC,0x09a0f4
09a0f2  LAB_09a0f2: bclr 0xfd94.0x6
09a0f4  LAB_09a0f4: movb RL6,0xe7e2
09a0f8  jmpa cc_EQ,0x09a1dc
09a0fc  cmpb RL6,#0x7
09a0fe  jmpa cc_UGT,0x09a1dc
09a102  mov r12,0xe7ce
09a106  cmp r12,#0xff
09a10a  jmpr cc_NE,0x09a13a
09a10c  mov r13,0xf3b0
09a110  jnb r13.0x5,0x09a1dc
09a114  jnb r13.0x0,0x09a1dc
09a118  jnb r13.0xa,0x09a1dc
09a11c  mov 0xe7ce,0xff1c
09a120  mov r12,#0xe7e2
09a124  mov r13,#0xe7e6
09a128  addb 0xe7e2,0xff1e
09a12c  movb RL6,0xe7e2
09a130  movbz r14,RL6
09a132  calls 0x099a6a
09a136  jmpa cc_UC,0x09a1dc
09a13a  LAB_09a13a: sub 0xe7ce,0xff1e
09a13e  jmpa cc_UC,0x09a1dc
09a142  LAB_09a142: movb RL6,0xcf27
09a146  cmpb RL6,#0xad
09a14a  jmpr cc_NE,0x09a15e
09a14c  mov r12,#0xcf17
09a150  mov r13,#0x3
09a152  mov r14,#0xc
09a154  mov r15,#0x2
09a156  calls 0x09a3a6
09a15a  jmpa cc_UC,0x09a1dc
09a15e  LAB_09a15e: movb RL6,0xcf27
09a162  cmpb RL6,#0x3b
09a166  jmpr cc_EQ,0x09a1a4
09a168  mov r12,#0x2
09a16a  calls 0x09a2fa
09a16e  jmpr cc_UC,0x09a1dc
09a170  LAB_09a170: jnb 0xfd94.0x9,0x09a178
09a174  calls 0x099ae6
09a178  LAB_09a178: movb RL6,0xcf27
09a17c  cmpb RL6,#0xad
09a180  jmpr cc_NE,0x09a192
09a182  mov r12,#0xcf16
09a186  mov r13,#0x3
09a188  mov r14,#0xc
09a18a  mov r15,#0x1
09a18c  calls 0x09a3a6
09a190  jmpr cc_UC,0x09a1dc
09a192  LAB_09a192: movb RL6,0xcf27
09a196  cmpb RL6,#0x3b
09a19a  jmpr cc_EQ,0x09a1a4
09a19c  mov r12,#0x1
09a19e  calls 0x09a2fa
09a1a2  jmpr cc_UC,0x09a1dc
09a1a4  LAB_09a1a4: bclr 0xfd94.0x6
09a1a6  jmpr cc_UC,0x09a1dc
09a1a8  LAB_09a1a8: movb RL6,#0x12
09a1ac  movb 0xcd86,RL6
09a1b0  movb RL1,#0x32
09a1b4  movb 0xcd87,RL1
09a1b8  movb 0xcd88,0xff1c
09a1bc  movb 0xcd89,0xff1c
09a1c0  movb 0xcd8a,0xff1c
09a1c4  movb 0xcd8b,0xff1c
09a1c8  movb RL2,0xe7e1
09a1cc  movb 0xcd8c,RL2
09a1d0  movb RL3,0xe7e2
09a1d4  movb 0xcd8d,RL3
09a1d8  movb 0xcf27,RL6
09a1dc  LAB_09a1dc: movb RL6,0xcf27
09a1e0  cmpb RL6,#0x3b
09a1e4  jmpr cc_NE,0x09a24a
09a1e6  bclr 0xfd94.0x2
09a1e8  movb RL1,#0x3b
09a1ec  movb 0xcd86,RL1
09a1f0  movb RL2,0xe7e1
09a1f4  movb 0xcd87,RL2
09a1f8  movb RL3,0xe7e2
09a1fc  movb 0xcd88,RL3
09a200  movb RL4,0xcf28
09a204  cmpb RL4,#0xff
09a208  jmpr cc_EQ,0x09a20e
09a20a  subb 0xcf28,0xff1e
09a20e  LAB_09a20e: jnb 0xfd94.0xc,0x09a224
09a212  movb 0xcd8a,0xff1c
09a216  movb 0xcd8b,0xff1c
09a21a  movb 0xcd8c,0xff1c
09a21e  movb 0xcd8d,0xff1c
09a222  jmpr cc_UC,0x09a24a
09a224  LAB_09a224: movb RL6,0xfdd8
09a228  movb 0xcd8a,RL6
09a22c  mov r6,0xfdd8
09a230  shr r6,#0x8
09a232  movb 0xcd8b,RL6
09a236  movb RL6,0xcf0c
09a23a  movb 0xcd8c,RL6
09a23e  movb 0xcf0c,0xff1c
09a242  movb RL6,0xcf0d
09a246  movb 0xcd8d,RL6
09a24a  LAB_09a24a: mov r6,0xf3a0
09a24e  and r6,#0x3e
09a252  jmpr cc_NE,0x09a264
09a254  mov r12,#0xf3a0
09a258  mov r13,#0xf3b4
09a25c  calls 0x099a56
09a260  jnb 0xff10.0x6,0x09a26a
09a264  LAB_09a264: mov r12,#0xb
09a266  calls 0x09a2fa
09a26a  LAB_09a26a: jnb 0xfd94.0x5,0x09a274
09a26e  mov r12,#0xa
09a270  calls 0x09a2fa
09a274  LAB_09a274: jb 0xfd94.0x7,0x09a27c
09a278  jb 0xfdfe.0xb,0x09a282
09a27c  LAB_09a27c: mov r12,#0x9
09a27e  calls 0x09a2fa
09a282  LAB_09a282: movb RL6,0xe7e2
09a286  cmpb RL6,#0x1
09a288  jmpr cc_ULE,0x09a2a4
09a28a  cmpb RL6,#0x7
09a28c  jmpr cc_UGT,0x09a2a0
09a28e  movb RL1,0xcf26
09a292  cmpb RL1,#0x33
09a296  jmpr cc_NC,0x09a2a4
09a298  subb 0xcf26,0xff1e
09a29c  bset 0xfd94.0x4
09a29e  jmpr cc_UC,0x09a2aa
09a2a0  LAB_09a2a0: bset 0xfd94.0x3
09a2a2  jmpr cc_UC,0x09a2aa
09a2a4  LAB_09a2a4: jb 0xfd94.0x0,0x09a2aa
09a2a8  bclr 0xfd94.0x4
09a2aa  LAB_09a2aa: mov r12,#0xcd86
09a2ae  calls 0x09a35c
09a2b2  movb 0xcd8e,RL4
09a2b6  calls 0x09a388
09a2ba  mov r6,[r0+]
09a2bc  rets
*/
