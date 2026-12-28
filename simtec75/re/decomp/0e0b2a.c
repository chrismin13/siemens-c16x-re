// imm_cipher_rounds_b @ 0e0b2a  (248 bytes)

/* immobiliser answer cipher, as imm_cipher_rounds_a (same S-box 0x904F2 and key stream 0xCCC9) but
   running two inner sub-steps per round, toggled through PSW.USR0 / 0xFF10.6 (0x0e0b42/0x0e0bf6).
   Writes 0xCCE6..0xCCEA back. Called from imm_crypto_task (09b190) */

void imm_cipher_rounds_b(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  short sVar5;
  
  uVar3 = CONCAT11(DAT_00cce9,DAT_00cce8);
  sVar5 = 0x11;
  do {
    PSW = PSW | 0x40;
    do {
      DAT_00cce8 = DAT_00cce7;
      DAT_00cce7 = v_imm_cipher_state;
      DAT_00cce9 = (byte)uVar3;
      bVar1 = *(byte *)((uint3)((ushort)(byte)(DAT_00cce7 & 0x44 | DAT_00cce8 & 2 |
                                              DAT_00cce9 & 0x19) |
                               (ushort)((DAT_00cce8 & 0x40) >> 6) << 7) + 0x904f2);
      bVar1 = bVar1 & 0xa0 |
              *(byte *)((uint3)(byte)(DAT_00cce7 & 0x90 | DAT_00cce8 & 0xc | DAT_00cce9 & 0x62 |
                                     bVar1 >> 7) + 0x904f2) & 9;
      bVar4 = (byte)(uVar3 >> 8);
      bVar1 = bVar1 | *(byte *)((uint3)((ushort)(byte)(DAT_00cce7 & 0x22 | DAT_00cce8 & 0x81 |
                                                      bVar4 & 0x50) | (bVar1 & 1) << 2 |
                                       ((uVar3 & 0x80) >> 7) << 3) + 0x904f2) & 0x12;
      v_imm_cipher_state =
           *(byte *)((uint3)DAT_00ccea + 0xccc9) ^ (byte)(CONCAT11(bVar4,bVar4) >> 1) ^
           (bVar1 | *(byte *)((uint3)((ushort)(byte)(DAT_00cce7 & 9 | DAT_00cce8 & 0x30 | bVar4 & 6)
                                      | ((uVar3 & 4) >> 2) << 7 | ((bVar1 & 2) >> 1) << 6) + 0x904f2
                             ) & 0x44);
      uVar3 = CONCAT11(DAT_00cce9,DAT_00cce8);
      uVar2 = (PSW & 0x40) >> 6 ^ 1;
      PSW = PSW & 0xffbf | uVar2 << 6;
    } while (uVar2 == 0);
    DAT_00ccea = DAT_00ccea + 1;
    if (DAT_00ccea == 0x1d) {
      DAT_00ccea = 0;
    }
    sVar5 = sVar5 + -1;
  } while (sVar5 != 0);
  return;
}


/* ---- disassembly ----
0e0b2a  movb RL4,0xcce6
0e0b2e  movb RH4,0xcce7
0e0b32  movb RL5,0xcce8
0e0b36  movb RH5,0xcce9
0e0b3a  movb RH2,0xccea
0e0b3e  mov r13,#0x11
0e0b42  LAB_0e0b42: bset 0xff10.0x6
0e0b44  LAB_0e0b44: movb RL2,RL4
0e0b46  andb RL2,#0x44
0e0b4a  movb RH3,RH4
0e0b4c  andb RH3,#0x2
0e0b4e  orb RL2,RH3
0e0b50  movb RH3,RL5
0e0b52  andb RH3,#0x19
0e0b56  orb RL2,RH3
0e0b58  bor r2.0x7,r4.0xe
0e0b5c  movbz r12,RL2
0e0b5e  movb RL3,[r12+#0x84f2]
0e0b62  andb RL3,#0xa0
0e0b66  movb RL2,RL4
0e0b68  andb RL2,#0x90
0e0b6c  movb RH3,RH4
0e0b6e  andb RH3,#0xc
0e0b72  orb RL2,RH3
0e0b74  movb RH3,RL5
0e0b76  andb RH3,#0x62
0e0b7a  orb RL2,RH3
0e0b7c  bor r2.0x0,r3.0x7
0e0b80  movbz r12,RL2
0e0b82  movb RH3,[r12+#0x84f2]
0e0b86  andb RH3,#0x9
0e0b8a  orb RL3,RH3
0e0b8c  movb RL2,RL4
0e0b8e  andb RL2,#0x22
0e0b92  movb RH3,RH4
0e0b94  andb RH3,#0x81
0e0b98  orb RL2,RH3
0e0b9a  movb RH3,RH5
0e0b9c  andb RH3,#0x50
0e0ba0  orb RL2,RH3
0e0ba2  bor r2.0x2,r3.0x0
0e0ba6  bor r2.0x3,r5.0x7
0e0baa  movbz r12,RL2
0e0bac  movb RH3,[r12+#0x84f2]
0e0bb0  andb RH3,#0x12
0e0bb4  orb RL3,RH3
0e0bb6  movb RL2,RL4
0e0bb8  andb RL2,#0x9
0e0bbc  movb RH3,RH4
0e0bbe  andb RH3,#0x30
0e0bc2  orb RL2,RH3
0e0bc4  movb RH3,RH5
0e0bc6  andb RH3,#0x6
0e0bc8  orb RL2,RH3
0e0bca  bor r2.0x7,r5.0x2
0e0bce  bor r2.0x6,r3.0x1
0e0bd2  movbz r12,RL2
0e0bd4  movb RH3,[r12+#0x84f2]
0e0bd8  andb RH3,#0x44
0e0bdc  orb RL3,RH3
0e0bde  movb RL1,RH5
0e0be0  movb RH1,RH5
0e0be2  ror r1,#0x1
0e0be4  movbz r12,RH2
0e0be6  movb RH3,[r12+#0xccc9]
0e0bea  xorb RH3,RL1
0e0bec  xorb RH3,RL3
0e0bee  movb RH5,RL5
0e0bf0  movb RL5,RH4
0e0bf2  movb RH4,RL4
0e0bf4  movb RL4,RH3
0e0bf6  bmovn 0xff10.0x6,0xff10.0x6
0e0bfa  jnb 0xff10.0x6,0x0e0b44
0e0bfe  addb RH2,#0x1
0e0c00  cmpb RH2,#0x1d
0e0c04  jmpr cc_NE,0x0e0c08
0e0c06  movb RH2,#0x0
0e0c08  LAB_0e0c08: sub r13,#0x1
0e0c0a  jmpr cc_NE,0x0e0b42
0e0c0c  movb 0xcce6,RL4
0e0c10  movb 0xcce7,RH4
0e0c14  movb 0xcce8,RL5
0e0c18  movb 0xcce9,RH5
0e0c1c  movb 0xccea,RH2
0e0c20  rets
*/
