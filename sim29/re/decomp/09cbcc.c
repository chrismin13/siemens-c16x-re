// ac_pulse_flag_check @ 09cbcc  (60 bytes)

/* Validates triplicated warm-RAM flag 0xFDFE.1 against 0xE7A2 (+1) and 0xE7A3 (+2); sets PSW.C=1 on
   mismatch (called by 0cdb20) */

void ac_pulse_flag_check(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = DAT_00e7a2;
  uVar3 = v_imm_sec_flags;
  if (bVar1 - 1 == (uVar3 & 2) >> 1) {
    bVar1 = DAT_00e7a2;
    bVar2 = DAT_00e7a3;
    if (bVar1 + 1 == (ushort)bVar2) {
      bVar1 = DAT_00e7a3;
      uVar3 = v_imm_sec_flags;
      if (bVar1 - 2 == (uVar3 & 2) >> 1) {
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
09cbcc  movbz r4,0xe7a2
09cbd0  sub r4,#0x1
09cbd2  mov r5,#0x0
09cbd4  bmov r5.0x0,0xfdfe.0x1
09cbd8  cmp r4,r5
09cbda  jmpr cc_NE,0x09cc00
09cbdc  jmpr cc_UC,0x09cbde
09cbde  LAB_09cbde: movbz r4,0xe7a2
09cbe2  add r4,#0x1
09cbe4  movbz r5,0xe7a3
09cbe8  cmp r4,r5
09cbea  jmpr cc_NE,0x09cc00
09cbec  jmpr cc_UC,0x09cbee
09cbee  LAB_09cbee: movbz r4,0xe7a3
09cbf2  sub r4,#0x2
09cbf4  mov r5,#0x0
09cbf6  bmov r5.0x0,0xfdfe.0x1
09cbfa  cmp r4,r5
09cbfc  jmpr cc_NE,0x09cc00
09cbfe  jmpr cc_UC,0x09cc04
09cc00  LAB_09cc00: bset 0xff10.0x6
09cc02  jmpr cc_UC,0x09cc06
09cc04  LAB_09cc04: bclr 0xff10.0x6
09cc06  LAB_09cc06: rets
*/
