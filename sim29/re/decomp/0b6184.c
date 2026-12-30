// imm_task_10ms_tx @ 0b6184  (196 bytes)

/* 10 ms Q2 task 0x30 (0d2940): periodic PATS CAN TX dispatcher sending state-appropriate frame on
   CAN obj 0x18 */

void imm_task_10ms_tx(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  char cVar3;
  undefined1 uVar4;
  ushort uVar5;
  
  uVar1 = v_imm_ctrl_flags;
  if (((byte)((ushort)uVar1 >> 8) & 4) == 4) {
    cVar3 = DAT_00d7f5;
    DAT_00d7f5 = cVar3 + -1;
    cVar3 = DAT_00d7f5;
    if (cVar3 == '\0') {
      uVar4 = v_imm_state;
      switch(uVar4) {
      case 0:
        cVar3 = v_imm_paired_nvm;
        if (cVar3 == '\x01') {
          imm_can_tx_build_c6();
          can_tx_send_frame(0x18);
        }
        DAT_00d7f5 = 2;
        break;
      case 1:
        imm_can_tx_build_09(1);
        can_tx_send_frame(0x18);
        DAT_00d7f5 = 2;
        return;
      case 2:
        uVar1 = DAT_00d7cc;
        uVar2 = DAT_00d7ce;
        imm_can_tx_build_07(uVar1,uVar2);
        can_tx_send_frame(0x18);
        DAT_00d7f5 = 2;
        return;
      case 3:
        cVar3 = DAT_00d7f3;
        if ((cVar3 != '\0') && (uVar5 = v_mon_flags_fd22, (uVar5 & 0x400) == 0)) {
          DAT_00d7f5 = 2;
          uVar5 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar5 | 0x400;
          v_imm_status_code = 0x7f;
          imm_can_tx_build_81();
          can_tx_send_frame(0x18);
          return;
        }
        break;
      case 4:
        cVar3 = DAT_00d7f3;
        if ((cVar3 != '\0') && (uVar5 = v_mon_flags_fd22, (uVar5 & 0x400) == 0)) {
          DAT_00d7f5 = 2;
          uVar5 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar5 | 0x400;
          imm_can_tx_build_01();
          can_tx_send_frame(0x18);
          return;
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b6184  movb RL4,#0x0
0b6186  bmov r4.0x0,0xfdec.0xa
0b618a  cmpb RL4,#0x1
0b618c  jmpr cc_NE,0x0b6246
0b618e  addb 0xd7f5,0xff1e
0b6192  movb RL4,0xd7f5
0b6196  cmpb RL4,#0x0
0b6198  jmpr cc_UGT,0x0b6246
0b619a  movb RL5,0xd7f4
0b619e  cmpb RL5,#0x4
0b61a0  jmpr cc_UGT,0x0b6246
0b61a2  movbz r5,RL5
0b61a4  shl r5,#0x1
0b61a6  add r5,#0x6da4
0b61aa  mov r5,[r5]
0b61ac  switchD: jmpi cc_UC,[r5]
0b61ae  caseD_1: mov r12,#0x1
0b61b0  calls 0x0b4baa
0b61b4  mov r12,#0x18
0b61b8  calls 0x0a4ecc
0b61bc  movb RL4,#0x2
0b61be  movb 0xd7f5,RL4
0b61c2  rets
0b61c4  caseD_2: mov r12,0xd7cc
0b61c8  mov r13,0xd7ce
0b61cc  calls 0x0b4bfa
0b61d0  mov r12,#0x18
0b61d4  calls 0x0a4ecc
0b61d8  movb RL4,#0x2
0b61da  movb 0xd7f5,RL4
0b61de  rets
0b61e0  caseD_3: movb RL4,0xd7f3
0b61e4  cmpb RL4,#0x0
0b61e6  jmpr cc_ULE,0x0b6246
0b61e8  jb 0xfd22.0xa,0x0b6246
0b61ec  movb RL5,#0x2
0b61ee  movb 0xd7f5,RL5
0b61f2  bset 0xfdec.0xa
0b61f4  movb RL3,#0x7f
0b61f8  movb 0xd7fc,RL3
0b61fc  calls 0x0b4c40
0b6200  mov r12,#0x18
0b6204  calls 0x0a4ecc
0b6208  rets
0b620a  caseD_4: movb RL4,0xd7f3
0b620e  cmpb RL4,#0x0
0b6210  jmpr cc_ULE,0x0b6246
0b6212  jb 0xfd22.0xa,0x0b6246
0b6216  movb RL5,#0x2
0b6218  movb 0xd7f5,RL5
0b621c  bset 0xfdec.0xa
0b621e  calls 0x0b4c6a
0b6222  mov r12,#0x18
0b6226  calls 0x0a4ecc
0b622a  rets
0b622c  caseD_0: movb RL4,0xd7d0
0b6230  cmpb RL4,#0x1
0b6232  jmpr cc_NE,0x0b6240
0b6234  calls 0x0b4b5e
0b6238  mov r12,#0x18
0b623c  calls 0x0a4ecc
0b6240  LAB_0b6240: movb RL4,#0x2
0b6242  movb 0xd7f5,RL4
0b6246  default: rets
*/
