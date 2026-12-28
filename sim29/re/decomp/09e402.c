// FUN_09e402 @ 09e402  (60 bytes)

void FUN_09e402(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = DAT_00e7a4;
  uVar3 = DAT_00fdfe;
  if (bVar1 - 1 == (uVar3 & 4) >> 2) {
    bVar1 = DAT_00e7a4;
    bVar2 = DAT_00e7a5;
    if (bVar1 + 1 == (ushort)bVar2) {
      bVar1 = DAT_00e7a5;
      uVar3 = DAT_00fdfe;
      if (bVar1 - 2 == (uVar3 & 4) >> 2) {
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
09e402  movbz r4,0xe7a4
09e406  sub r4,#0x1
09e408  mov r5,#0x0
09e40a  bmov r5.0x0,0xfdfe.0x2
09e40e  cmp r4,r5
09e410  jmpr cc_NE,0x09e436
09e412  jmpr cc_UC,0x09e414
09e414  LAB_09e414: movbz r4,0xe7a4
09e418  add r4,#0x1
09e41a  movbz r5,0xe7a5
09e41e  cmp r4,r5
09e420  jmpr cc_NE,0x09e436
09e422  jmpr cc_UC,0x09e424
09e424  LAB_09e424: movbz r4,0xe7a5
09e428  sub r4,#0x2
09e42a  mov r5,#0x0
09e42c  bmov r5.0x0,0xfdfe.0x2
09e430  cmp r4,r5
09e432  jmpr cc_NE,0x09e436
09e434  jmpr cc_UC,0x09e43a
09e436  LAB_09e436: bset 0xff10.0x6
09e438  jmpr cc_UC,0x09e43c
09e43a  LAB_09e43a: bclr 0xff10.0x6
09e43c  LAB_09e43c: rets
*/
