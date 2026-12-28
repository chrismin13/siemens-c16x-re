// imm_cipher_rounds_a @ 0e0a30  (250 bytes)

/* immobiliser answer cipher, one pass: 17 (0x11) rounds of a byte-wide nonlinear shift register
   0xCCE6..0xCCE9 driven by S-box lookups into program 0x904F2 (indexed as [r12+#0x84f2] through
   DPP2, 0x0e0a66) and the key stream 0xCCC9[index 0xCCEA]; this variant folds in feedback bit
   0xFD96.5 (0x0e0a5c). Writes 0xCCE6..0xCCEA back. Called from imm_crypto_task (09b190) */

void imm_cipher_rounds_a(void)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  short sVar4;
  
  uVar2 = CONCAT11(DAT_00cce9,DAT_00cce8);
  sVar4 = 0x11;
  do {
    DAT_00cce8 = DAT_00cce7;
    DAT_00cce7 = v_imm_cipher_state;
    DAT_00cce9 = (byte)uVar2;
    bVar1 = *(byte *)((uint3)((ushort)(DAT_00cce7 & 0x44 | DAT_00cce9 & 0x19) |
                              ((v_sys_flags & 0x20) >> 5) << 1 |
                             (ushort)((DAT_00cce8 & 0x40) >> 6) << 7) + 0x904f2);
    bVar3 = DAT_00cce7 & 0x90 | DAT_00cce8 & 0xc | DAT_00cce9 & 0x62;
    bVar1 = bVar1 & 0xa0 |
            *(byte *)((uint3)(bVar3 & 0xde | ((bVar3 & 0x20 ^ v_sys_flags & 0x20) >> 5 ^ 1) << 5 |
                             (ushort)(bVar1 >> 7)) + 0x904f2) & 9;
    bVar3 = (byte)(uVar2 >> 8);
    bVar1 = bVar1 | *(byte *)((uint3)((ushort)(byte)(DAT_00cce7 & 0x22 | DAT_00cce8 & 0x81 |
                                                    bVar3 & 0x50) | (bVar1 & 1) << 2 |
                                     ((uVar2 & 0x80) >> 7) << 3) + 0x904f2) & 0x12;
    v_imm_cipher_state =
         *(byte *)((uint3)DAT_00ccea + 0xccc9) ^ (byte)(CONCAT11(bVar3,bVar3) >> 1) ^
         (bVar1 | *(byte *)((uint3)((ushort)(byte)(DAT_00cce7 & 9 | DAT_00cce8 & 0x30 | bVar3 & 6) |
                                    ((uVar2 & 4) >> 2) << 7 | ((bVar1 & 2) >> 1) << 6) + 0x904f2) &
                  0x44);
    uVar2 = CONCAT11(DAT_00cce9,DAT_00cce8);
    DAT_00ccea = DAT_00ccea + 1;
    if (DAT_00ccea == 0x1d) {
      DAT_00ccea = 0;
    }
    sVar4 = sVar4 + -1;
  } while (sVar4 != 0);
  return;
}


/* ---- disassembly ----
0e0a30  movb RL4,0xcce6
0e0a34  movb RH4,0xcce7
0e0a38  movb RL5,0xcce8
0e0a3c  movb RH5,0xcce9
0e0a40  movb RH2,0xccea
0e0a44  mov r13,#0x11
0e0a48  LAB_0e0a48: movb RL2,RL4
0e0a4a  andb RL2,#0x44
0e0a4e  movb RH3,RH4
0e0a50  andb RH3,#0x2
0e0a52  orb RL2,RH3
0e0a54  movb RH3,RL5
0e0a56  andb RH3,#0x19
0e0a5a  orb RL2,RH3
0e0a5c  bmov r2.0x1,0xfd96.0x5
0e0a60  bor r2.0x7,r4.0xe
0e0a64  movbz r12,RL2
0e0a66  movb RL3,[r12+#0x84f2]
0e0a6a  andb RL3,#0xa0
0e0a6e  movb RL2,RL4
0e0a70  andb RL2,#0x90
0e0a74  movb RH3,RH4
0e0a76  andb RH3,#0xc
0e0a7a  orb RL2,RH3
0e0a7c  movb RH3,RL5
0e0a7e  andb RH3,#0x62
0e0a82  orb RL2,RH3
0e0a84  bxor r2.0x5,0xfd96.0x5
0e0a88  bmovn r2.0x5,r2.0x5
0e0a8c  bor r2.0x0,r3.0x7
0e0a90  movbz r12,RL2
0e0a92  movb RH3,[r12+#0x84f2]
0e0a96  andb RH3,#0x9
0e0a9a  orb RL3,RH3
0e0a9c  movb RL2,RL4
0e0a9e  andb RL2,#0x22
0e0aa2  movb RH3,RH4
0e0aa4  andb RH3,#0x81
0e0aa8  orb RL2,RH3
0e0aaa  movb RH3,RH5
0e0aac  andb RH3,#0x50
0e0ab0  orb RL2,RH3
0e0ab2  bor r2.0x2,r3.0x0
0e0ab6  bor r2.0x3,r5.0x7
0e0aba  movbz r12,RL2
0e0abc  movb RH3,[r12+#0x84f2]
0e0ac0  andb RH3,#0x12
0e0ac4  orb RL3,RH3
0e0ac6  movb RL2,RL4
0e0ac8  andb RL2,#0x9
0e0acc  movb RH3,RH4
0e0ace  andb RH3,#0x30
0e0ad2  orb RL2,RH3
0e0ad4  movb RH3,RH5
0e0ad6  andb RH3,#0x6
0e0ad8  orb RL2,RH3
0e0ada  bor r2.0x7,r5.0x2
0e0ade  bor r2.0x6,r3.0x1
0e0ae2  movbz r12,RL2
0e0ae4  movb RH3,[r12+#0x84f2]
0e0ae8  andb RH3,#0x44
0e0aec  orb RL3,RH3
0e0aee  movb RL1,RH5
0e0af0  movb RH1,RH5
0e0af2  ror r1,#0x1
0e0af4  movbz r12,RH2
0e0af6  movb RH3,[r12+#0xccc9]
0e0afa  xorb RH3,RL1
0e0afc  xorb RH3,RL3
0e0afe  movb RH5,RL5
0e0b00  movb RL5,RH4
0e0b02  movb RH4,RL4
0e0b04  movb RL4,RH3
0e0b06  addb RH2,#0x1
0e0b08  cmpb RH2,#0x1d
0e0b0c  jmpr cc_NE,0x0e0b10
0e0b0e  movb RH2,#0x0
0e0b10  LAB_0e0b10: sub r13,#0x1
0e0b12  jmpr cc_NE,0x0e0a48
0e0b14  movb 0xcce6,RL4
0e0b18  movb 0xcce7,RH4
0e0b1c  movb 0xcce8,RL5
0e0b20  movb 0xcce9,RH5
0e0b24  movb 0xccea,RH2
0e0b28  rets
*/
