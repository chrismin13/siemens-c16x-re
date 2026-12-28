// FUN_09fc34 @ 09fc34  (76 bytes)

undefined4 FUN_09fc34(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  byte bVar5;
  
  DAT_00c2ae = 0;
  uVar3 = DAT_00fdf2;
  DAT_00fdf2 = uVar3 & 0x7fff;
  uVar3 = DAT_00fdf4;
  DAT_00fdf4 = uVar3 & 0xfffe;
  uVar3 = DAT_00fdf4;
  DAT_00fdf4 = uVar3 & 0xfffd;
  uVar3 = DAT_00fdf4;
  DAT_00fdf4 = uVar3 & 0xfffb;
  bVar5 = 0;
  do {
    *(undefined1 *)(uint3)((short)&DAT_00c207 + (ushort)bVar5) = 0;
    *(undefined1 *)(uint3)((short)&DAT_00c224 + (ushort)bVar5) = 0;
    *(undefined1 *)(uint3)((short)&DAT_00c241 + (ushort)bVar5) = 0;
    *(undefined1 *)(uint3)((short)&DAT_00c25e + (ushort)bVar5) = 0;
    bVar5 = bVar5 + 1;
  } while (bVar5 < 0x1d);
  uVar3 = DAT_00c2b8;
  sVar4 = DAT_00c2ba;
  sVar1 = (short)&CC24 + uVar3;
  sVar2 = sVar4 - (ushort)(uVar3 < 400);
  if (sVar2 == 0 && sVar1 == 0 || sVar4 == 0 && uVar3 < 400) {
    uVar3 = DAT_00fdf2;
    DAT_00fdf2 = uVar3 & 0xfffb;
  }
  else {
    uVar3 = DAT_00fdf2;
    DAT_00fdf2 = uVar3 | 4;
  }
  return CONCAT22(sVar2,sVar1);
}


/* ---- disassembly ----
09fc34  mov [-r0],r6
09fc36  mov 0xc2ae,0xff1c
09fc3a  bclr 0xfdf2.0xf
09fc3c  bclr 0xfdf4.0x0
09fc3e  bclr 0xfdf4.0x1
09fc40  bclr 0xfdf4.0x2
09fc42  movb RL6,#0x0
09fc44  LAB_09fc44: movb RL4,#0x0
09fc46  movbz r5,RL6
09fc48  movb [r5+#0xc207],RL4
09fc4c  movbz r5,RL6
09fc4e  movb [r5+#0xc224],RL4
09fc52  movbz r5,RL6
09fc54  movb [r5+#0xc241],RL4
09fc58  movbz r5,RL6
09fc5a  movb [r5+#0xc25e],RL4
09fc5e  addb RL6,#0x1
09fc60  cmpb RL6,#0x1d
09fc64  jmpr cc_C,0x09fc44
09fc66  mov r4,0xc2b8
09fc6a  mov r5,0xc2ba
09fc6e  sub r4,#0x190
09fc72  subc r5,#0x0
09fc74  jmpr cc_ULE,0x09fc7a
09fc76  bset 0xfdf2.0x2
09fc78  jmpr cc_UC,0x09fc7c
09fc7a  LAB_09fc7a: bclr 0xfdf2.0x2
09fc7c  LAB_09fc7c: mov r6,[r0+]
09fc7e  rets
*/
