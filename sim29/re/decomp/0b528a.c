// imm_sec_integrity_chk @ 0b528a  (240 bytes)

/* Periodic PATS integrity check (called by 0cdb20): verify shadow pairs 0xE7AC..E7B3 match
   0xFDFE.3..6 and 0x09ACBC(0xE7A9..AB) */

void imm_sec_integrity_chk(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = DAT_00e7ac;
  uVar3 = v_imm_sec_flags;
  if (bVar1 - 1 == (uVar3 & 8) >> 3) {
    bVar1 = DAT_00e7ac;
    bVar2 = DAT_00e7ad;
    if (bVar1 + 1 == (ushort)bVar2) {
      bVar1 = DAT_00e7ad;
      uVar3 = v_imm_sec_flags;
      if (bVar1 - 2 == (uVar3 & 8) >> 3) {
        sys_triple8_check(0xe7a9,0xe7aa,0xe7ab);
        uVar3 = PSW;
        if ((uVar3 & 0x40) == 0) {
          bVar1 = DAT_00e7b0;
          uVar3 = v_imm_sec_flags;
          if (bVar1 - 1 == (uVar3 & 0x20) >> 5) {
            bVar1 = DAT_00e7b0;
            bVar2 = DAT_00e7b1;
            if (bVar1 + 1 == (ushort)bVar2) {
              bVar1 = DAT_00e7b1;
              uVar3 = v_imm_sec_flags;
              if (bVar1 - 2 == (uVar3 & 0x20) >> 5) {
                bVar1 = DAT_00e7b2;
                uVar3 = v_imm_sec_flags;
                if (bVar1 - 1 == (uVar3 & 0x40) >> 6) {
                  bVar1 = DAT_00e7b2;
                  bVar2 = DAT_00e7b3;
                  if (bVar1 + 1 == (ushort)bVar2) {
                    bVar1 = DAT_00e7b3;
                    uVar3 = v_imm_sec_flags;
                    if (bVar1 - 2 == (uVar3 & 0x40) >> 6) {
                      bVar1 = DAT_00e7ae;
                      uVar3 = v_imm_sec_flags;
                      if (bVar1 - 1 == (uVar3 & 0x10) >> 4) {
                        bVar1 = DAT_00e7ae;
                        bVar2 = DAT_00e7af;
                        if (bVar1 + 1 == (ushort)bVar2) {
                          bVar1 = DAT_00e7af;
                          uVar3 = v_imm_sec_flags;
                          if (bVar1 - 2 == (uVar3 & 0x10) >> 4) {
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
  uVar3 = PSW;
  PSW = uVar3 | 0x40;
  return;
}


/* ---- disassembly ----
0b528a  movbz r4,0xe7ac
0b528e  sub r4,#0x1
0b5290  mov r5,#0x0
0b5292  bmov r5.0x0,0xfdfe.0x3
0b5296  cmp r4,r5
0b5298  jmpa cc_NE,0x0b5372
0b529c  jmpr cc_UC,0x0b529e
0b529e  LAB_0b529e: movbz r4,0xe7ac
0b52a2  add r4,#0x1
0b52a4  movbz r5,0xe7ad
0b52a8  cmp r4,r5
0b52aa  jmpr cc_NE,0x0b5372
0b52ac  jmpr cc_UC,0x0b52ae
0b52ae  LAB_0b52ae: movbz r4,0xe7ad
0b52b2  sub r4,#0x2
0b52b4  mov r5,#0x0
0b52b6  bmov r5.0x0,0xfdfe.0x3
0b52ba  cmp r4,r5
0b52bc  jmpr cc_NE,0x0b5372
0b52be  jmpr cc_UC,0x0b52c0
0b52c0  LAB_0b52c0: mov r12,#0xe7a9
0b52c4  mov r13,#0xe7aa
0b52c8  mov r14,#0xe7ab
0b52cc  calls 0x09acbc
0b52d0  jb 0xff10.0x6,0x0b5372
0b52d4  jmpr cc_UC,0x0b52d6
0b52d6  LAB_0b52d6: movbz r4,0xe7b0
0b52da  sub r4,#0x1
0b52dc  mov r5,#0x0
0b52de  bmov r5.0x0,0xfdfe.0x5
0b52e2  cmp r4,r5
0b52e4  jmpr cc_NE,0x0b5372
0b52e6  jmpr cc_UC,0x0b52e8
0b52e8  LAB_0b52e8: movbz r4,0xe7b0
0b52ec  add r4,#0x1
0b52ee  movbz r5,0xe7b1
0b52f2  cmp r4,r5
0b52f4  jmpr cc_NE,0x0b5372
0b52f6  jmpr cc_UC,0x0b52f8
0b52f8  LAB_0b52f8: movbz r4,0xe7b1
0b52fc  sub r4,#0x2
0b52fe  mov r5,#0x0
0b5300  bmov r5.0x0,0xfdfe.0x5
0b5304  cmp r4,r5
0b5306  jmpr cc_NE,0x0b5372
0b5308  jmpr cc_UC,0x0b530a
0b530a  LAB_0b530a: movbz r4,0xe7b2
0b530e  sub r4,#0x1
0b5310  mov r5,#0x0
0b5312  bmov r5.0x0,0xfdfe.0x6
0b5316  cmp r4,r5
0b5318  jmpr cc_NE,0x0b5372
0b531a  jmpr cc_UC,0x0b531c
0b531c  LAB_0b531c: movbz r4,0xe7b2
0b5320  add r4,#0x1
0b5322  movbz r5,0xe7b3
0b5326  cmp r4,r5
0b5328  jmpr cc_NE,0x0b5372
0b532a  jmpr cc_UC,0x0b532c
0b532c  LAB_0b532c: movbz r4,0xe7b3
0b5330  sub r4,#0x2
0b5332  mov r5,#0x0
0b5334  bmov r5.0x0,0xfdfe.0x6
0b5338  cmp r4,r5
0b533a  jmpr cc_NE,0x0b5372
0b533c  jmpr cc_UC,0x0b533e
0b533e  LAB_0b533e: movbz r4,0xe7ae
0b5342  sub r4,#0x1
0b5344  mov r5,#0x0
0b5346  bmov r5.0x0,0xfdfe.0x4
0b534a  cmp r4,r5
0b534c  jmpr cc_NE,0x0b5372
0b534e  jmpr cc_UC,0x0b5350
0b5350  LAB_0b5350: movbz r4,0xe7ae
0b5354  add r4,#0x1
0b5356  movbz r5,0xe7af
0b535a  cmp r4,r5
0b535c  jmpr cc_NE,0x0b5372
0b535e  jmpr cc_UC,0x0b5360
0b5360  LAB_0b5360: movbz r4,0xe7af
0b5364  sub r4,#0x2
0b5366  mov r5,#0x0
0b5368  bmov r5.0x0,0xfdfe.0x4
0b536c  cmp r4,r5
0b536e  jmpr cc_NE,0x0b5372
0b5370  jmpr cc_UC,0x0b5376
0b5372  LAB_0b5372: bset 0xff10.0x6
0b5374  jmpr cc_UC,0x0b5378
0b5376  LAB_0b5376: bclr 0xff10.0x6
0b5378  LAB_0b5378: rets
*/
