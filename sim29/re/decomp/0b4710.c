// imm_can_rx_dispatch @ 0b4710  (1102 bytes)

/* Main PATS CAN RX frame handler (called by 0a696c): decode 0xF3D9..0xF3DD and drive PATS auth
   state machine 0xD7F4 (states 0..5) */

void imm_can_rx_dispatch(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  undefined2 uVar4;
  undefined1 auStack_2 [2];
  
  cVar2 = v_imm_state;
  if (cVar2 != '\x05') {
    if ((cVar2 == '\0') && (cVar2 = v_imm_paired_nvm, cVar2 == '\0')) {
      nvm_eeprom_write_field(0xd7d0,auStack_2,1);
      uVar1 = v_imm_sec_flags;
      if (((uVar1 & 0x40) == 0) && (uVar1 = v_imm_sec_flags, (uVar1 & 0x20) == 0)) {
        sys_kl15_off_run_flags();
        uVar1 = v_imm_sec_flags;
        v_imm_sec_flags = uVar1 | 0x10;
        DAT_00e7ae = 2;
        DAT_00e7af = 3;
        uVar1 = v_imm_ctrl_flags;
        v_imm_ctrl_flags = uVar1 & 0xffef;
        uVar1 = v_imm_sec_flags;
        v_imm_sec_flags = uVar1 | 8;
        DAT_00e7ac = 2;
        DAT_00e7ad = 3;
      }
      sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,1);
    }
    if (DAT_00f3d9 == '\0') {
      cVar2 = v_imm_state;
      if (cVar2 == '\x03') {
        DAT_00d7f3 = 0;
        bVar3 = DAT_00d7f6;
        DAT_00d7f6 = bVar3 & 0xbf;
        nvm_eeprom_write_field(0xd7d9,auStack_2,1);
      }
      else if ((cVar2 == '\x04') && (bVar3 = DAT_00d7f7, (bVar3 & 1) == 0)) {
        DAT_00d7f3 = 0;
        bVar3 = DAT_00d7f6;
        DAT_00d7f6 = bVar3 & 0xbf;
        uVar4 = v_imm_ctrl_flags;
        if (((byte)((ushort)uVar4 >> 8) & 2) == 2) {
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 & 0xfbff;
          imm_reverify_send();
        }
      }
    }
    else if (DAT_00f3d9 == '\x06') {
      cVar2 = v_imm_state;
      if (cVar2 == '\0') {
        uVar1 = v_imm_sec_flags;
        if ((uVar1 & 0x20) == 0) {
          bVar3 = DAT_00d7f6;
          DAT_00d7f6 = bVar3 & 0xfb;
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 & 0xfbff;
          imm_rx_status_handle();
        }
        else if (DAT_00f3da == '\x7f') {
          bVar3 = DAT_00d7f6;
          DAT_00d7f6 = bVar3 & 0xfb;
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 & 0xfbff;
          bVar3 = DAT_00d7f8;
          DAT_00d7f8 = bVar3 & 0xf7;
          v_imm_state = 2;
          imm_state_challenge_send();
        }
        else if (DAT_00f3da == '\0') {
          bVar3 = DAT_00d7f6;
          DAT_00d7f6 = bVar3 & 0xfb;
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 & 0xfbff;
          bVar3 = DAT_00d7f8;
          DAT_00d7f8 = bVar3 & 0xf7;
          sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,0);
          uVar1 = v_imm_fault_mask;
          v_imm_fault_mask = uVar1 | 1;
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 | 0x800;
          imm_auth_pass_unlock();
          imm_state_pass_enter();
        }
      }
      else if (cVar2 == '\x02') {
        uVar1 = v_imm_sec_flags;
        if (((uVar1 & 0x20) == 0) && (DAT_00f3da == '\0')) {
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 & 0xfbff;
          bVar3 = DAT_00d7f6;
          DAT_00d7f6 = bVar3 & 0xf7;
          bVar3 = DAT_00d7f6;
          DAT_00d7f6 = bVar3 & 0xef;
          v_imm_state = 4;
          bVar3 = DAT_00d7f6;
          DAT_00d7f6 = bVar3 & 0xfd;
          imm_auth_fail_zero();
        }
      }
      else if (cVar2 == '\x03') {
        uVar1 = v_imm_sec_flags;
        if ((uVar1 & 0x20) == 0) {
          bVar3 = v_rpm_u8;
          if (bVar3 < DAT_0f1c7a) {
            DAT_00d7f3 = DAT_0f1954;
            bVar3 = DAT_00d7f6;
            DAT_00d7f6 = bVar3 | 0x40;
          }
          v_imm_status_code = 0x7f;
          imm_can_tx_build_81();
          can_tx_send_frame(0x18);
        }
      }
      else if (cVar2 == '\x04') {
        uVar1 = v_imm_ctrl_flags;
        if ((uVar1 & 0x200) == 0) {
          bVar3 = DAT_00d7f7;
          DAT_00d7f7 = bVar3 & 0xfe;
        }
        bVar3 = DAT_00d7f8;
        DAT_00d7f8 = bVar3 & 0xfb;
        imm_rx_status_handle();
      }
    }
    else if (DAT_00f3d9 == '\b') {
      cVar2 = v_imm_state;
      if (cVar2 == '\x02') {
        uVar1 = v_imm_ctrl_flags;
        v_imm_ctrl_flags = uVar1 & 0xfbff;
        bVar3 = DAT_00d7f6;
        DAT_00d7f6 = bVar3 & 0xf7;
        bVar3 = DAT_00d7f6;
        DAT_00d7f6 = bVar3 & 0xef;
        imm_response_verify();
      }
    }
    else if (DAT_00f3d9 == -0x70) {
      uVar1 = v_imm_sec_flags;
      if (((uVar1 & 0x20) == 0) && (cVar2 = v_imm_state, cVar2 == '\x01')) {
        uVar1 = v_imm_ctrl_flags;
        v_imm_ctrl_flags = uVar1 & 0xfbff;
        cVar2 = DAT_00d7e4;
        if ((DAT_00f3da == cVar2) &&
           (((cVar2 = DAT_00d7fb, DAT_00f3db == cVar2 && (cVar2 = DAT_00d7fa, DAT_00f3dc == cVar2))
            && (cVar2 = DAT_00d7f9, DAT_00f3dd == cVar2)))) {
          bVar3 = DAT_00d7e4;
          if (bVar3 < 4) {
            cVar2 = DAT_00d7e4;
            DAT_00d7e4 = cVar2 + '\x01';
            imm_challenge_build();
            imm_can_tx_build_09(1);
            can_tx_send_frame(0x18);
          }
          else {
            bVar3 = DAT_00d7f6;
            DAT_00d7f6 = bVar3 & 0xdf;
            v_imm_state = 0;
            cVar2 = v_imm_paired_nvm;
            if (cVar2 == '\x01') {
              imm_can_tx_build_c6();
              can_tx_send_frame(0x18);
            }
          }
          DAT_00d7f5 = 2;
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 | 0x400;
        }
        else {
          imm_can_tx_build_09(1);
          can_tx_send_frame(0x18);
          DAT_00d7f5 = 2;
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 | 0x400;
        }
      }
    }
    else if (DAT_00f3d9 == -0x5f) {
      cVar2 = v_imm_state;
      if (cVar2 == '\0') {
        if (DAT_00f3da == '\0') {
          uVar1 = v_imm_sec_flags;
          if ((uVar1 & 0x40) == 0) {
            uVar1 = v_imm_ctrl_flags;
            v_imm_ctrl_flags = uVar1 & 0xffef;
          }
          DAT_00d7ef = DAT_0f1955;
          imm_tx_timer_arm();
        }
      }
      else if (cVar2 == '\x02') {
        if (DAT_00f3da == '\0') {
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 & 0xfbff;
          bVar3 = DAT_00d7f6;
          DAT_00d7f6 = bVar3 & 0xf7;
          bVar3 = DAT_00d7f6;
          DAT_00d7f6 = bVar3 & 0xef;
          uVar1 = v_imm_sec_flags;
          if ((uVar1 & 0x40) == 0) {
            uVar1 = v_imm_ctrl_flags;
            v_imm_ctrl_flags = uVar1 & 0xffef;
          }
          sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,0);
          uVar1 = v_imm_fault_mask;
          v_imm_fault_mask = uVar1 | 1;
          bVar3 = DAT_00d7f6;
          DAT_00d7f6 = bVar3 & 0xfd;
          v_imm_status_code = 0;
          imm_state_fail_enter();
        }
      }
      else if (cVar2 == '\x03') {
        bVar3 = v_rpm_u8;
        if ((bVar3 <= DAT_0f1c7a) && (DAT_00f3da == '\0')) {
          uVar1 = v_imm_sec_flags;
          if ((uVar1 & 0x40) == 0) {
            uVar1 = v_imm_ctrl_flags;
            v_imm_ctrl_flags = uVar1 & 0xffef;
          }
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 & 0xfbff;
          sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,0);
          bVar3 = DAT_00d7f6;
          DAT_00d7f6 = bVar3 & 0xfe;
          v_imm_status_code = 0;
          imm_state_fail_enter();
        }
      }
      else if ((cVar2 == '\x04') && (DAT_00f3da == '\0')) {
        uVar1 = v_imm_sec_flags;
        if ((uVar1 & 0x40) == 0) {
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 & 0xffef;
        }
        uVar1 = v_imm_ctrl_flags;
        if ((uVar1 & 0x200) == 0) {
          bVar3 = DAT_00d7f7;
          DAT_00d7f7 = bVar3 & 0xfe;
        }
        bVar3 = DAT_00d7f8;
        DAT_00d7f8 = bVar3 & 0xfb;
        DAT_00d7f3 = DAT_0f1954;
        bVar3 = DAT_00d7f6;
        DAT_00d7f6 = bVar3 | 0x40;
        v_imm_status_code = 0;
        imm_can_tx_build_01();
        can_tx_send_frame(0x18);
      }
    }
    else if (((DAT_00f3d9 == -0x37) && (cVar2 = v_imm_state, cVar2 == '\0')) &&
            (uVar1 = v_imm_sec_flags, (uVar1 & 0x20) == 0)) {
      cVar2 = DAT_00d7d9;
      if (cVar2 == '\x01') {
        imm_can_tx_build_09(0);
        can_tx_send_frame(0x18);
      }
      else {
        v_imm_state = 1;
        DAT_00d7e4 = 1;
        DAT_00d7f2 = DAT_0f1953;
        bVar3 = DAT_00d7f6;
        DAT_00d7f6 = bVar3 | 0x20;
        imm_challenge_build();
        imm_can_tx_build_09(1);
        can_tx_send_frame(0x18);
        DAT_00d7f5 = 2;
        uVar1 = v_imm_ctrl_flags;
        v_imm_ctrl_flags = uVar1 | 0x400;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b4710  sub r0,#0x2
0b4712  movb RL4,0xd7f4
0b4716  cmpb RL4,#0x5
0b4718  jmpa cc_EQ,0x0b4b5a
0b471c  cmpb RL4,#0x0
0b471e  jmpr cc_NE,0x0b4774
0b4720  movb RL5,0xd7d0
0b4724  cmpb RL5,#0x0
0b4726  jmpr cc_NE,0x0b4774
0b4728  movb RL3,#0x1
0b472a  movb [r0],RL3
0b472c  mov r12,#0xd7d0
0b4730  mov r13,r0
0b4732  mov r14,#0x1
0b4734  calls 0x09aad2
0b4738  jb 0xfdfe.0x6,0x0b4762
0b473c  jb 0xfdfe.0x5,0x0b4762
0b4740  calls 0x09a690
0b4744  bset 0xfdfe.0x4
0b4746  movb RL4,#0x2
0b4748  movb 0xe7ae,RL4
0b474c  movb RL5,#0x3
0b474e  movb 0xe7af,RL5
0b4752  bclr 0xfdec.0x4
0b4754  bset 0xfdfe.0x3
0b4756  movb RL3,#0x2
0b4758  movb 0xe7ac,RL3
0b475c  movb RL2,#0x3
0b475e  movb 0xe7ad,RL2
0b4762  LAB_0b4762: mov r12,#0xe7a9
0b4766  mov r13,#0xe7aa
0b476a  mov r14,#0xe7ab
0b476e  mov r15,#0x1
0b4770  calls 0x09aab2
0b4774  LAB_0b4774: movb RL4,0xf3d9
0b4778  cmpb RL4,#0x0
0b477a  jmpr cc_EQ,0x0b47a4
0b477c  cmpb RL4,#0x6
0b477e  jmpr cc_EQ,0x0b47de
0b4780  cmpb RL4,#0x8
0b4784  jmpa cc_EQ,0x0b4908
0b4788  cmpb RL4,#0x90
0b478c  jmpa cc_EQ,0x0b492c
0b4790  cmpb RL4,#0xa1
0b4794  jmpa cc_EQ,0x0b49ce
0b4798  cmpb RL4,#0xc9
0b479c  jmpa cc_EQ,0x0b4ada
0b47a0  jmpa cc_UC,0x0b4b5a
0b47a4  LAB_0b47a4: movb RL4,0xd7f4
0b47a8  cmpb RL4,#0x3
0b47aa  jmpa cc_EQ,0x0b4b3e
0b47ae  cmpb RL4,#0x4
0b47b0  jmpr cc_EQ,0x0b47b6
0b47b2  jmpa cc_UC,0x0b4b5a
0b47b6  LAB_0b47b6: movbz r4,0xd7f7
0b47ba  and r4,#0x1
0b47bc  cmp r4,#0x0
0b47be  jmpa cc_NE,0x0b4b5a
0b47c2  movb 0xd7f3,0xff1c
0b47c6  movb RL4,#0xbf
0b47ca  andb 0xd7f6,RL4
0b47ce  movb RL4,#0x0
0b47d0  bmov r4.0x0,0xfdec.0x9
0b47d4  cmpb RL4,#0x1
0b47d6  jmpa cc_NE,0x0b4b5a
0b47da  jmpa cc_UC,0x0b4b36
0b47de  LAB_0b47de: movb RL4,0xd7f4
0b47e2  cmpb RL4,#0x0
0b47e4  jmpr cc_EQ,0x0b47f8
0b47e6  cmpb RL4,#0x2
0b47e8  jmpr cc_EQ,0x0b4878
0b47ea  cmpb RL4,#0x3
0b47ec  jmpr cc_EQ,0x0b48b2
0b47ee  cmpb RL4,#0x4
0b47f0  jmpa cc_EQ,0x0b48ec
0b47f4  jmpa cc_UC,0x0b4b5a
0b47f8  LAB_0b47f8: jb 0xfdfe.0x5,0x0b480e
0b47fc  movb RL4,#0xfb
0b4800  andb 0xd7f6,RL4
0b4804  bclr 0xfdec.0xa
0b4806  calls 0x0b46a4
0b480a  jmpa cc_UC,0x0b4b5a
0b480e  LAB_0b480e: movb RL4,0xf3da
0b4812  cmpb RL4,#0x7f
0b4816  jmpr cc_EQ,0x0b4858
0b4818  cmpb RL4,#0x0
0b481a  jmpr cc_EQ,0x0b4820
0b481c  jmpa cc_UC,0x0b4b5a
0b4820  LAB_0b4820: movb RL4,#0xfb
0b4824  andb 0xd7f6,RL4
0b4828  bclr 0xfdec.0xa
0b482a  movb RL4,#0xf7
0b482e  andb 0xd7f8,RL4
0b4832  mov r12,#0xe7a9
0b4836  mov r13,#0xe7aa
0b483a  mov r14,#0xe7ab
0b483e  mov r15,#0x0
0b4840  calls 0x09aab2
0b4844  mov r4,#0x1
0b4846  or 0xd7c8,r4
0b484a  bset 0xfdec.0xb
0b484c  calls 0x0b5d9c
0b4850  calls 0x0b5c0e
0b4854  jmpa cc_UC,0x0b4b5a
0b4858  LAB_0b4858: movb RL4,#0xfb
0b485c  andb 0xd7f6,RL4
0b4860  bclr 0xfdec.0xa
0b4862  movb RL4,#0xf7
0b4866  andb 0xd7f8,RL4
0b486a  movb RL4,#0x2
0b486c  movb 0xd7f4,RL4
0b4870  calls 0x0b5c48
0b4874  jmpa cc_UC,0x0b4b5a
0b4878  LAB_0b4878: jnb 0xfdfe.0x5,0x0b4880
0b487c  jmpa cc_UC,0x0b4b5a
0b4880  LAB_0b4880: movb RL4,0xf3da
0b4884  cmpb RL4,#0x0
0b4886  jmpa cc_NE,0x0b4b5a
0b488a  bclr 0xfdec.0xa
0b488c  movb RL5,#0xf7
0b4890  andb 0xd7f6,RL5
0b4894  movb RL3,#0xef
0b4898  andb 0xd7f6,RL3
0b489c  movb RL2,#0x4
0b489e  movb 0xd7f4,RL2
0b48a2  movb RL1,#0xfd
0b48a6  andb 0xd7f6,RL1
0b48aa  calls 0x0b4680
0b48ae  jmpa cc_UC,0x0b4b5a
0b48b2  LAB_0b48b2: jnb 0xfdfe.0x5,0x0b48ba
0b48b6  jmpa cc_UC,0x0b4b5a
0b48ba  LAB_0b48ba: movb RL4,0xe2c0
0b48be  cmpb RL4,0x1c7a
0b48c2  jmpr cc_NC,0x0b48d4
0b48c4  movb RL5,0x1954
0b48c8  movb 0xd7f3,RL5
0b48cc  movb RL3,#0x40
0b48d0  orb 0xd7f6,RL3
0b48d4  LAB_0b48d4: movb RL4,#0x7f
0b48d8  movb 0xd7fc,RL4
0b48dc  calls 0x0b4c40
0b48e0  mov r12,#0x18
0b48e4  calls 0x0a4ecc
0b48e8  jmpa cc_UC,0x0b4b5a
0b48ec  LAB_0b48ec: jb 0xfdec.0x9,0x0b48f8
0b48f0  movb RL4,#0xfe
0b48f4  andb 0xd7f7,RL4
0b48f8  LAB_0b48f8: movb RL4,#0xfb
0b48fc  andb 0xd7f8,RL4
0b4900  calls 0x0b46a4
0b4904  jmpa cc_UC,0x0b4b5a
0b4908  LAB_0b4908: movb RL4,0xd7f4
0b490c  cmpb RL4,#0x2
0b490e  jmpa cc_NE,0x0b4b5a
0b4912  bclr 0xfdec.0xa
0b4914  movb RL5,#0xf7
0b4918  andb 0xd7f6,RL5
0b491c  movb RL3,#0xef
0b4920  andb 0xd7f6,RL3
0b4924  calls 0x0b5d20
0b4928  jmpa cc_UC,0x0b4b5a
0b492c  LAB_0b492c: jnb 0xfdfe.0x5,0x0b4934
0b4930  jmpa cc_UC,0x0b4b5a
0b4934  LAB_0b4934: movb RL4,0xd7f4
0b4938  cmpb RL4,#0x1
0b493a  jmpa cc_NE,0x0b4b5a
0b493e  bclr 0xfdec.0xa
0b4940  movb RL5,0xf3da
0b4944  cmpb RL5,0xd7e4
0b4948  jmpr cc_NE,0x0b49b4
0b494a  movb RL3,0xf3db
0b494e  cmpb RL3,0xd7fb
0b4952  jmpr cc_NE,0x0b49b4
0b4954  movb RL2,0xf3dc
0b4958  cmpb RL2,0xd7fa
0b495c  jmpr cc_NE,0x0b49b4
0b495e  movb RL1,0xf3dd
0b4962  cmpb RL1,0xd7f9
0b4966  jmpr cc_NE,0x0b49b4
0b4968  movb RL4,0xd7e4
0b496c  cmpb RL4,#0x4
0b496e  jmpr cc_C,0x0b4992
0b4970  movb RL4,#0xdf
0b4974  andb 0xd7f6,RL4
0b4978  movb 0xd7f4,0xff1c
0b497c  movb RL4,0xd7d0
0b4980  cmpb RL4,#0x1
0b4982  jmpr cc_NE,0x0b49a8
0b4984  calls 0x0b4b5e
0b4988  mov r12,#0x18
0b498c  calls 0x0a4ecc
0b4990  jmpr cc_UC,0x0b49a8
0b4992  LAB_0b4992: subb 0xd7e4,0xff1e
0b4996  calls 0x0b5b3c
0b499a  mov r12,#0x1
0b499c  calls 0x0b4baa
0b49a0  mov r12,#0x18
0b49a4  calls 0x0a4ecc
0b49a8  LAB_0b49a8: movb RL4,#0x2
0b49aa  movb 0xd7f5,RL4
0b49ae  bset 0xfdec.0xa
0b49b0  jmpa cc_UC,0x0b4b5a
0b49b4  LAB_0b49b4: mov r12,#0x1
0b49b6  calls 0x0b4baa
0b49ba  mov r12,#0x18
0b49be  calls 0x0a4ecc
0b49c2  movb RL4,#0x2
0b49c4  movb 0xd7f5,RL4
0b49c8  bset 0xfdec.0xa
0b49ca  jmpa cc_UC,0x0b4b5a
0b49ce  LAB_0b49ce: movb RL4,0xd7f4
0b49d2  cmpb RL4,#0x0
0b49d4  jmpr cc_EQ,0x0b49e6
0b49d6  cmpb RL4,#0x2
0b49d8  jmpr cc_EQ,0x0b4a06
0b49da  cmpb RL4,#0x3
0b49dc  jmpr cc_EQ,0x0b4a54
0b49de  cmpb RL4,#0x4
0b49e0  jmpr cc_EQ,0x0b4a96
0b49e2  jmpa cc_UC,0x0b4b5a
0b49e6  LAB_0b49e6: movb RL4,0xf3da
0b49ea  cmpb RL4,#0x0
0b49ec  jmpa cc_NE,0x0b4b5a
0b49f0  jb 0xfdfe.0x6,0x0b49f6
0b49f4  bclr 0xfdec.0x4
0b49f6  LAB_0b49f6: movb RL4,0x1955
0b49fa  movb 0xd7ef,RL4
0b49fe  calls 0x0b5b2c
0b4a02  jmpa cc_UC,0x0b4b5a
0b4a06  LAB_0b4a06: movb RL4,0xf3da
0b4a0a  cmpb RL4,#0x0
0b4a0c  jmpa cc_NE,0x0b4b5a
0b4a10  bclr 0xfdec.0xa
0b4a12  movb RL5,#0xf7
0b4a16  andb 0xd7f6,RL5
0b4a1a  movb RL3,#0xef
0b4a1e  andb 0xd7f6,RL3
0b4a22  jb 0xfdfe.0x6,0x0b4a28
0b4a26  bclr 0xfdec.0x4
0b4a28  LAB_0b4a28: mov r12,#0xe7a9
0b4a2c  mov r13,#0xe7aa
0b4a30  mov r14,#0xe7ab
0b4a34  mov r15,#0x0
0b4a36  calls 0x09aab2
0b4a3a  mov r4,#0x1
0b4a3c  or 0xd7c8,r4
0b4a40  movb RL4,#0xfd
0b4a44  andb 0xd7f6,RL4
0b4a48  movb 0xd7fc,0xff1c
0b4a4c  calls 0x0b5b86
0b4a50  jmpa cc_UC,0x0b4b5a
0b4a54  LAB_0b4a54: movb RL4,0xe2c0
0b4a58  cmpb RL4,0x1c7a
0b4a5c  jmpa cc_UGT,0x0b4b5a
0b4a60  movb RL5,0xf3da
0b4a64  cmpb RL5,#0x0
0b4a66  jmpa cc_NE,0x0b4b5a
0b4a6a  jb 0xfdfe.0x6,0x0b4a70
0b4a6e  bclr 0xfdec.0x4
0b4a70  LAB_0b4a70: bclr 0xfdec.0xa
0b4a72  mov r12,#0xe7a9
0b4a76  mov r13,#0xe7aa
0b4a7a  mov r14,#0xe7ab
0b4a7e  mov r15,#0x0
0b4a80  calls 0x09aab2
0b4a84  movb RL4,#0xfe
0b4a88  andb 0xd7f6,RL4
0b4a8c  movb 0xd7fc,0xff1c
0b4a90  calls 0x0b5b86
0b4a94  jmpr cc_UC,0x0b4b5a
0b4a96  LAB_0b4a96: movb RL4,0xf3da
0b4a9a  cmpb RL4,#0x0
0b4a9c  jmpr cc_NE,0x0b4b5a
0b4a9e  jb 0xfdfe.0x6,0x0b4aa4
0b4aa2  bclr 0xfdec.0x4
0b4aa4  LAB_0b4aa4: jb 0xfdec.0x9,0x0b4ab0
0b4aa8  movb RL4,#0xfe
0b4aac  andb 0xd7f7,RL4
0b4ab0  LAB_0b4ab0: movb RL4,#0xfb
0b4ab4  andb 0xd7f8,RL4
0b4ab8  movb RL4,0x1954
0b4abc  movb 0xd7f3,RL4
0b4ac0  movb RL5,#0x40
0b4ac4  orb 0xd7f6,RL5
0b4ac8  movb 0xd7fc,0xff1c
0b4acc  calls 0x0b4c6a
0b4ad0  mov r12,#0x18
0b4ad4  calls 0x0a4ecc
0b4ad8  jmpr cc_UC,0x0b4b5a
0b4ada  LAB_0b4ada: movb RL4,0xd7f4
0b4ade  cmpb RL4,#0x0
0b4ae0  jmpr cc_NE,0x0b4b5a
0b4ae2  jb 0xfdfe.0x5,0x0b4b5a
0b4ae6  movb RL5,0xd7d9
0b4aea  cmpb RL5,#0x1
0b4aec  jmpr cc_NE,0x0b4afe
0b4aee  mov r12,#0x0
0b4af0  calls 0x0b4baa
0b4af4  mov r12,#0x18
0b4af8  calls 0x0a4ecc
0b4afc  jmpr cc_UC,0x0b4b5a
0b4afe  LAB_0b4afe: movb RL4,#0x1
0b4b00  movb 0xd7f4,RL4
0b4b04  movb RL5,#0x1
0b4b06  movb 0xd7e4,RL5
0b4b0a  movb RL3,0x1953
0b4b0e  movb 0xd7f2,RL3
0b4b12  movb RL2,#0x20
0b4b16  orb 0xd7f6,RL2
0b4b1a  calls 0x0b5b3c
0b4b1e  mov r12,#0x1
0b4b20  calls 0x0b4baa
0b4b24  mov r12,#0x18
0b4b28  calls 0x0a4ecc
0b4b2c  movb RL4,#0x2
0b4b2e  movb 0xd7f5,RL4
0b4b32  bset 0xfdec.0xa
0b4b34  jmpr cc_UC,0x0b4b5a
0b4b36  LAB_0b4b36: bclr 0xfdec.0xa
0b4b38  calls 0x0b5be2
0b4b3c  jmpr cc_UC,0x0b4b5a
0b4b3e  LAB_0b4b3e: movb 0xd7f3,0xff1c
0b4b42  movb RL4,#0xbf
0b4b46  andb 0xd7f6,RL4
0b4b4a  movb RL4,#0x1
0b4b4c  movb [r0],RL4
0b4b4e  mov r12,#0xd7d9
0b4b52  mov r13,r0
0b4b54  mov r14,#0x1
0b4b56  calls 0x09aad2
0b4b5a  LAB_0b4b5a: add r0,#0x2
0b4b5c  rets
*/
