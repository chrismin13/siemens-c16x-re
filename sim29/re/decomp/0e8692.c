// crk_boot_running_detect @ 0e8692  (210 bytes)

/* Boot warm-reset check on CC15 (crank tooth): waits for 4 falling edges within 4.0/2.0 ms windows
   (0x5DC/0x2EE T1 ticks); sets 0xFD0A.7 if engine already spinning at boot */

void crk_boot_running_detect(void)

{
  bool bVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  
  __atomic(1);
  uVar2 = CCM3;
  CCM3 = uVar2 & 0xfff | 0xa000;
  sVar3 = T1;
  do {
    sVar4 = T1;
    if (0x5dc < (ushort)(sVar4 - sVar3)) break;
    uVar2 = CC15IC;
  } while ((uVar2 & 0x80) == 0);
  uVar2 = CC15IC;
  if ((uVar2 & 0x80) != 0) {
    sVar4 = CC15;
    uVar2 = CC15IC;
    CC15IC = uVar2 & 0xff7f;
    sVar3 = T1;
    do {
      sVar5 = T1;
      if (0x5dc < (ushort)(sVar5 - sVar3)) break;
      uVar2 = CC15IC;
    } while ((uVar2 & 0x80) == 0);
    uVar2 = CC15IC;
    if ((uVar2 & 0x80) != 0) {
      sVar3 = CC15;
      bVar1 = 0x2ed < (ushort)(sVar3 - sVar4);
      sVar3 = CC15;
      uVar2 = CC15IC;
      CC15IC = uVar2 & 0xff7f;
      if (bVar1) {
        sVar4 = T1;
        do {
          sVar5 = T1;
          if (0x2ee < (ushort)(sVar5 - sVar4)) break;
          uVar2 = CC15IC;
        } while ((uVar2 & 0x80) == 0);
      }
      else {
        sVar4 = T1;
        do {
          sVar5 = T1;
          if (0x5dc < (ushort)(sVar5 - sVar4)) break;
          uVar2 = CC15IC;
        } while ((uVar2 & 0x80) == 0);
      }
      uVar2 = CC15IC;
      if ((uVar2 & 0x80) != 0) {
        sVar4 = CC15;
        uVar2 = CC15IC;
        CC15IC = uVar2 & 0xff7f;
        if (0x2ed < (ushort)(sVar4 - sVar3) || bVar1) {
          sVar3 = T1;
          do {
            sVar4 = T1;
            if (0x2ee < (ushort)(sVar4 - sVar3)) break;
            uVar2 = CC15IC;
          } while ((uVar2 & 0x80) == 0);
        }
        else {
          sVar3 = T1;
          do {
            sVar4 = T1;
            if (0x5dc < (ushort)(sVar4 - sVar3)) break;
            uVar2 = CC15IC;
          } while ((uVar2 & 0x80) == 0);
        }
        uVar2 = CC15IC;
        if ((uVar2 & 0x80) != 0) {
          uVar2 = DAT_00fd0a;
          DAT_00fd0a = uVar2 | 0x80;
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
0e8692  mov [-r0],r6
0e8694  movb RL6,#0x0
0e8696  atomic #0x1
0e8698  bfldh 0xff58,#0xf0,#0xa0
0e869c  mov r12,0xfe52
0e86a0  LAB_0e86a0: mov r4,0xfe52
0e86a4  sub r4,r12
0e86a6  cmp r4,#0x5dc
0e86aa  jmpr cc_UGT,0x0e86b0
0e86ac  jnb 0xff96.0x7,0x0e86a0
0e86b0  LAB_0e86b0: jnb 0xff96.0x7,0x0e8760
0e86b4  mov r13,0xfe9e
0e86b8  bclr 0xff96.0x7
0e86ba  mov r12,0xfe52
0e86be  LAB_0e86be: mov r4,0xfe52
0e86c2  sub r4,r12
0e86c4  cmp r4,#0x5dc
0e86c8  jmpr cc_UGT,0x0e86ce
0e86ca  jnb 0xff96.0x7,0x0e86be
0e86ce  LAB_0e86ce: jnb 0xff96.0x7,0x0e8760
0e86d2  mov r4,0xfe9e
0e86d6  sub r4,r13
0e86d8  cmp r4,#0x2ee
0e86dc  jmpr cc_C,0x0e86e0
0e86de  movb RL6,#0x1
0e86e0  LAB_0e86e0: mov r13,0xfe9e
0e86e4  bclr 0xff96.0x7
0e86e6  cmpb RL6,#0x1
0e86e8  jmpr cc_NE,0x0e8700
0e86ea  mov r12,0xfe52
0e86ee  LAB_0e86ee: mov r4,0xfe52
0e86f2  sub r4,r12
0e86f4  cmp r4,#0x2ee
0e86f8  jmpr cc_UGT,0x0e8714
0e86fa  jnb 0xff96.0x7,0x0e86ee
0e86fe  jmpr cc_UC,0x0e8714
0e8700  LAB_0e8700: mov r12,0xfe52
0e8704  LAB_0e8704: mov r4,0xfe52
0e8708  sub r4,r12
0e870a  cmp r4,#0x5dc
0e870e  jmpr cc_UGT,0x0e8714
0e8710  jnb 0xff96.0x7,0x0e8704
0e8714  LAB_0e8714: jnb 0xff96.0x7,0x0e8760
0e8718  mov r4,0xfe9e
0e871c  sub r4,r13
0e871e  cmp r4,#0x2ee
0e8722  jmpr cc_C,0x0e8726
0e8724  movb RL6,#0x1
0e8726  LAB_0e8726: mov r4,0xfe9e
0e872a  bclr 0xff96.0x7
0e872c  cmpb RL6,#0x1
0e872e  jmpr cc_NE,0x0e8746
0e8730  mov r12,0xfe52
0e8734  LAB_0e8734: mov r4,0xfe52
0e8738  sub r4,r12
0e873a  cmp r4,#0x2ee
0e873e  jmpr cc_UGT,0x0e875a
0e8740  jnb 0xff96.0x7,0x0e8734
0e8744  jmpr cc_UC,0x0e875a
0e8746  LAB_0e8746: mov r12,0xfe52
0e874a  LAB_0e874a: mov r4,0xfe52
0e874e  sub r4,r12
0e8750  cmp r4,#0x5dc
0e8754  jmpr cc_UGT,0x0e875a
0e8756  jnb 0xff96.0x7,0x0e874a
0e875a  LAB_0e875a: jnb 0xff96.0x7,0x0e8760
0e875e  bset 0xfd0a.0x7
0e8760  LAB_0e8760: mov r6,[r0+]
0e8762  rets
*/
