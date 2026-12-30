// sys_adapt_reset_flag_check @ 09b004  (60 bytes)

/* Validates triplicated warm-RAM flag 0xFDFE.0 against 0xE7A0 (+1) and 0xE7A1 (+2); sets PSW.C=1 on
   mismatch (called by 0cdb20) */

void sys_adapt_reset_flag_check(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = DAT_00e7a0;
  uVar3 = v_imm_sec_flags;
  if (bVar1 - 1 == (uVar3 & 1)) {
    bVar1 = DAT_00e7a0;
    bVar2 = DAT_00e7a1;
    if (bVar1 + 1 == (ushort)bVar2) {
      bVar1 = DAT_00e7a1;
      uVar3 = v_imm_sec_flags;
      if (bVar1 - 2 == (uVar3 & 1)) {
        uVar3 = PSW;
        PSW = uVar3 & 0xffbf;
        return;
      }
    }
  }
  uVar3 = PSW;
  PSW = uVar3 | 0x40;
  return;
}


/* ---- disassembly ----
09b004  movbz r4,0xe7a0
09b008  sub r4,#0x1
09b00a  mov r5,#0x0
09b00c  bmov r5.0x0,0xfdfe.0x0
09b010  cmp r4,r5
09b012  jmpr cc_NE,0x09b038
09b014  jmpr cc_UC,0x09b016
09b016  LAB_09b016: movbz r4,0xe7a0
09b01a  add r4,#0x1
09b01c  movbz r5,0xe7a1
09b020  cmp r4,r5
09b022  jmpr cc_NE,0x09b038
09b024  jmpr cc_UC,0x09b026
09b026  LAB_09b026: movbz r4,0xe7a1
09b02a  sub r4,#0x2
09b02c  mov r5,#0x0
09b02e  bmov r5.0x0,0xfdfe.0x0
09b032  cmp r4,r5
09b034  jmpr cc_NE,0x09b038
09b036  jmpr cc_UC,0x09b03c
09b038  LAB_09b038: bset 0xff10.0x6
09b03a  jmpr cc_UC,0x09b03e
09b03c  LAB_09b03c: bclr 0xff10.0x6
09b03e  LAB_09b03e: rets
*/
