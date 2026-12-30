// sens_vref_nvram_check @ 0db130  (274 bytes)

/* boot warm-RAM check (0cdb20): verifies 5 pairs 0xE7C9..0xE7D2 against 0xFDFE.10..14 (b0-1==bit,
   b1==b0+1); PSW.USR0=1 on corruption */

void sens_vref_nvram_check(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = DAT_00e7c9;
  uVar3 = v_imm_sec_flags;
  if (bVar1 - 1 == (uVar3 & 0x400) >> 10) {
    bVar1 = DAT_00e7c9;
    bVar2 = DAT_00e7ca;
    if (bVar1 + 1 == (ushort)bVar2) {
      bVar1 = DAT_00e7ca;
      uVar3 = v_imm_sec_flags;
      if (bVar1 - 2 == (uVar3 & 0x400) >> 10) {
        bVar1 = DAT_00e7cb;
        uVar3 = v_imm_sec_flags;
        if (bVar1 - 1 == (uVar3 & 0x800) >> 0xb) {
          bVar1 = DAT_00e7cb;
          bVar2 = DAT_00e7cc;
          if (bVar1 + 1 == (ushort)bVar2) {
            bVar1 = DAT_00e7cc;
            uVar3 = v_imm_sec_flags;
            if (bVar1 - 2 == (uVar3 & 0x800) >> 0xb) {
              bVar1 = DAT_00e7cd;
              uVar3 = v_imm_sec_flags;
              if (bVar1 - 1 == (uVar3 & 0x1000) >> 0xc) {
                bVar1 = DAT_00e7cd;
                bVar2 = DAT_00e7ce;
                if (bVar1 + 1 == (ushort)bVar2) {
                  bVar1 = DAT_00e7ce;
                  uVar3 = v_imm_sec_flags;
                  if (bVar1 - 2 == (uVar3 & 0x1000) >> 0xc) {
                    bVar1 = DAT_00e7cf;
                    uVar3 = v_imm_sec_flags;
                    if (bVar1 - 1 == (uVar3 & 0x2000) >> 0xd) {
                      bVar1 = DAT_00e7cf;
                      bVar2 = DAT_00e7d0;
                      if (bVar1 + 1 == (ushort)bVar2) {
                        bVar1 = DAT_00e7d0;
                        uVar3 = v_imm_sec_flags;
                        if (bVar1 - 2 == (uVar3 & 0x2000) >> 0xd) {
                          bVar1 = DAT_00e7d1;
                          uVar3 = v_imm_sec_flags;
                          if (bVar1 - 1 == (uVar3 & 0x4000) >> 0xe) {
                            bVar1 = DAT_00e7d1;
                            bVar2 = DAT_00e7d2;
                            if (bVar1 + 1 == (ushort)bVar2) {
                              bVar1 = DAT_00e7d2;
                              uVar3 = v_imm_sec_flags;
                              if (bVar1 - 2 == (uVar3 & 0x4000) >> 0xe) {
                                uVar3 = PSW;
                                PSW = uVar3 & 0xffbf;
                                return;
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  uVar3 = PSW;
  PSW = uVar3 | 0x40;
  return;
}


/* ---- disassembly ----
0db130  movbz r4,0xe7c9
0db134  sub r4,#0x1
0db136  mov r5,#0x0
0db138  bmov r5.0x0,0xfdfe.0xa
0db13c  cmp r4,r5
0db13e  jmpa cc_NE,0x0db23a
0db142  jmpr cc_UC,0x0db144
0db144  LAB_0db144: movbz r4,0xe7c9
0db148  add r4,#0x1
0db14a  movbz r5,0xe7ca
0db14e  cmp r4,r5
0db150  jmpa cc_NE,0x0db23a
0db154  jmpr cc_UC,0x0db156
0db156  LAB_0db156: movbz r4,0xe7ca
0db15a  sub r4,#0x2
0db15c  mov r5,#0x0
0db15e  bmov r5.0x0,0xfdfe.0xa
0db162  cmp r4,r5
0db164  jmpa cc_NE,0x0db23a
0db168  jmpr cc_UC,0x0db16a
0db16a  LAB_0db16a: movbz r4,0xe7cb
0db16e  sub r4,#0x1
0db170  mov r5,#0x0
0db172  bmov r5.0x0,0xfdfe.0xb
0db176  cmp r4,r5
0db178  jmpr cc_NE,0x0db23a
0db17a  jmpr cc_UC,0x0db17c
0db17c  LAB_0db17c: movbz r4,0xe7cb
0db180  add r4,#0x1
0db182  movbz r5,0xe7cc
0db186  cmp r4,r5
0db188  jmpr cc_NE,0x0db23a
0db18a  jmpr cc_UC,0x0db18c
0db18c  LAB_0db18c: movbz r4,0xe7cc
0db190  sub r4,#0x2
0db192  mov r5,#0x0
0db194  bmov r5.0x0,0xfdfe.0xb
0db198  cmp r4,r5
0db19a  jmpr cc_NE,0x0db23a
0db19c  jmpr cc_UC,0x0db19e
0db19e  LAB_0db19e: movbz r4,0xe7cd
0db1a2  sub r4,#0x1
0db1a4  mov r5,#0x0
0db1a6  bmov r5.0x0,0xfdfe.0xc
0db1aa  cmp r4,r5
0db1ac  jmpr cc_NE,0x0db23a
0db1ae  jmpr cc_UC,0x0db1b0
0db1b0  LAB_0db1b0: movbz r4,0xe7cd
0db1b4  add r4,#0x1
0db1b6  movbz r5,0xe7ce
0db1ba  cmp r4,r5
0db1bc  jmpr cc_NE,0x0db23a
0db1be  jmpr cc_UC,0x0db1c0
0db1c0  LAB_0db1c0: movbz r4,0xe7ce
0db1c4  sub r4,#0x2
0db1c6  mov r5,#0x0
0db1c8  bmov r5.0x0,0xfdfe.0xc
0db1cc  cmp r4,r5
0db1ce  jmpr cc_NE,0x0db23a
0db1d0  jmpr cc_UC,0x0db1d2
0db1d2  LAB_0db1d2: movbz r4,0xe7cf
0db1d6  sub r4,#0x1
0db1d8  mov r5,#0x0
0db1da  bmov r5.0x0,0xfdfe.0xd
0db1de  cmp r4,r5
0db1e0  jmpr cc_NE,0x0db23a
0db1e2  jmpr cc_UC,0x0db1e4
0db1e4  LAB_0db1e4: movbz r4,0xe7cf
0db1e8  add r4,#0x1
0db1ea  movbz r5,0xe7d0
0db1ee  cmp r4,r5
0db1f0  jmpr cc_NE,0x0db23a
0db1f2  jmpr cc_UC,0x0db1f4
0db1f4  LAB_0db1f4: movbz r4,0xe7d0
0db1f8  sub r4,#0x2
0db1fa  mov r5,#0x0
0db1fc  bmov r5.0x0,0xfdfe.0xd
0db200  cmp r4,r5
0db202  jmpr cc_NE,0x0db23a
0db204  jmpr cc_UC,0x0db206
0db206  LAB_0db206: movbz r4,0xe7d1
0db20a  sub r4,#0x1
0db20c  mov r5,#0x0
0db20e  bmov r5.0x0,0xfdfe.0xe
0db212  cmp r4,r5
0db214  jmpr cc_NE,0x0db23a
0db216  jmpr cc_UC,0x0db218
0db218  LAB_0db218: movbz r4,0xe7d1
0db21c  add r4,#0x1
0db21e  movbz r5,0xe7d2
0db222  cmp r4,r5
0db224  jmpr cc_NE,0x0db23a
0db226  jmpr cc_UC,0x0db228
0db228  LAB_0db228: movbz r4,0xe7d2
0db22c  sub r4,#0x2
0db22e  mov r5,#0x0
0db230  bmov r5.0x0,0xfdfe.0xe
0db234  cmp r4,r5
0db236  jmpr cc_NE,0x0db23a
0db238  jmpr cc_UC,0x0db23e
0db23a  LAB_0db23a: bset 0xff10.0x6
0db23c  jmpr cc_UC,0x0db240
0db23e  LAB_0db23e: bclr 0xff10.0x6
0db240  LAB_0db240: rets
*/
