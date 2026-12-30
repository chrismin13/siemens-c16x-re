// lam_o2_dn_ready_deb_1s @ 0c6842  (64 bytes)

/* 1 s (0d2aac): debounces downstream O2 ready + heated (0xCF52==4) for cal[0xF1E47] s -> sets
   0xFD4A.13 */

ushort lam_o2_dn_ready_deb_1s(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar1 = DAT_00cede;
  if ((uVar1 & 1) != 0) {
    sVar2 = v_lam_htr2_state;
    if (sVar2 == 4) {
      bVar3 = DAT_00e24c;
      if (bVar3 < DAT_0f1e47) {
        DAT_00e24c = bVar3 + 1;
      }
      else {
        uVar1 = v_lam_flags_a;
        v_lam_flags_a = uVar1 | 0x2000;
      }
    }
    else {
      DAT_00e24c = 0;
      uVar1 = v_lam_flags_a;
      v_lam_flags_a = uVar1 & 0xdfff;
    }
  }
  uVar1 = DAT_00cede;
  uVar4 = PSW;
  uVar5 = PSW;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
  uVar4 = v_lam_flags_a;
  uVar6 = PSW;
  uVar5 = v_lam_flags_a;
  v_lam_flags_a = uVar5 & 0xbfff | ((uVar6 & 0x40) >> 6) << 0xe;
  return uVar1 & 1;
}


/* ---- disassembly ----
0c6842  mov r4,0xcede
0c6846  and r4,#0x1
0c6848  cmp r4,#0x0
0c684a  jmpr cc_EQ,0x0c6870
0c684c  mov r4,0xcf52
0c6850  cmp r4,#0x4
0c6852  jmpr cc_NE,0x0c686a
0c6854  movb RL4,0xe24c
0c6858  cmpb RL4,0x1e47
0c685c  jmpr cc_NC,0x0c6866
0c685e  addb RL4,#0x1
0c6860  movb 0xe24c,RL4
0c6864  jmpr cc_UC,0x0c6870
0c6866  LAB_0c6866: bset 0xfd4a.0xd
0c6868  jmpr cc_UC,0x0c6870
0c686a  LAB_0c686a: movb 0xe24c,0xff1c
0c686e  bclr 0xfd4a.0xd
0c6870  LAB_0c6870: mov r4,0xcede
0c6874  and r4,#0x1
0c6876  cmp r4,#0x0
0c6878  bmovn 0xff10.0x6,0xff10.0x3
0c687c  bmov 0xfd4a.0xe,0xff10.0x6
0c6880  rets
*/
