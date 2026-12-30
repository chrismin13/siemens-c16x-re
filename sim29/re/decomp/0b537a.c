// imm_dtc_report @ 0b537a  (138 bytes)

/* Aggregate PATS fault word 0xD7C8 bits and report PATS DTC via 0x0AE4FC */

void imm_dtc_report(void)

{
  ushort uVar1;
  undefined2 uVar2;
  char cVar3;
  ushort uVar4;
  
  uVar1 = DAT_00fdaa;
  if (((uVar1 & 0x1000) == 0) || (cVar3 = v_imm_paired_nvm, cVar3 != '\x01')) {
    v_imm_fault_mask = 0;
  }
  else {
    uVar1 = v_imm_fault_mask;
    v_imm_fault_mask = uVar1 | 0x10;
    uVar1 = v_imm_fault_mask;
    if ((uVar1 & 2) == 2) {
      uVar1 = v_imm_fault_mask;
      v_imm_fault_mask = uVar1 | 0x60;
    }
    else {
      uVar1 = v_imm_fault_mask;
      if ((uVar1 & 4) == 4) {
        uVar1 = v_imm_fault_mask;
        v_imm_fault_mask = uVar1 | 0x60;
      }
      else {
        uVar1 = v_imm_fault_mask;
        if ((uVar1 & 8) == 8) {
          uVar1 = v_imm_fault_mask;
          v_imm_fault_mask = uVar1 | 0x60;
        }
        else {
          uVar1 = v_imm_fault_mask;
          if ((uVar1 & 1) == 1) {
            uVar1 = v_imm_fault_mask;
            v_imm_fault_mask = uVar1 | 0x60;
          }
          else {
            uVar1 = v_imm_fault_mask;
            v_imm_fault_mask = uVar1 | 0xa0;
          }
        }
      }
    }
  }
  uVar2 = v_imm_fault_mask;
  obd_fault_report_imm(0x55,uVar2,1);
  uVar2 = v_imm_ctrl_flags;
  uVar4 = PSW;
  uVar1 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar1 & 0xfffe | (uVar4 & 0x40) >> 6;
  return;
}


/* ---- disassembly ----
0b537a  jnb 0xfdaa.0xc,0x0b53ec
0b537e  movb RL4,0xd7d0
0b5382  cmpb RL4,#0x1
0b5384  jmpr cc_NE,0x0b53ec
0b5386  mov r4,#0x10
0b538a  or 0xd7c8,r4
0b538e  mov r4,0xd7c8
0b5392  and r4,#0x2
0b5394  cmp r4,#0x2
0b5396  jmpr cc_NE,0x0b53a2
0b5398  mov r4,#0x60
0b539c  or 0xd7c8,r4
0b53a0  jmpr cc_UC,0x0b53f0
0b53a2  LAB_0b53a2: mov r4,0xd7c8
0b53a6  and r4,#0x4
0b53a8  cmp r4,#0x4
0b53aa  jmpr cc_NE,0x0b53b6
0b53ac  mov r4,#0x60
0b53b0  or 0xd7c8,r4
0b53b4  jmpr cc_UC,0x0b53f0
0b53b6  LAB_0b53b6: mov r4,0xd7c8
0b53ba  and r4,#0x8
0b53be  cmp r4,#0x8
0b53c2  jmpr cc_NE,0x0b53ce
0b53c4  mov r4,#0x60
0b53c8  or 0xd7c8,r4
0b53cc  jmpr cc_UC,0x0b53f0
0b53ce  LAB_0b53ce: mov r4,0xd7c8
0b53d2  and r4,#0x1
0b53d4  cmp r4,#0x1
0b53d6  jmpr cc_NE,0x0b53e2
0b53d8  mov r4,#0x60
0b53dc  or 0xd7c8,r4
0b53e0  jmpr cc_UC,0x0b53f0
0b53e2  LAB_0b53e2: mov r4,#0xa0
0b53e6  or 0xd7c8,r4
0b53ea  jmpr cc_UC,0x0b53f0
0b53ec  LAB_0b53ec: mov 0xd7c8,0xff1c
0b53f0  LAB_0b53f0: mov r12,#0x55
0b53f4  mov r13,0xd7c8
0b53f8  mov r14,#0x1
0b53fa  calls 0x0ae4fc
0b53fe  bmov 0xfdec.0x0,0xff10.0x6
0b5402  rets
*/
