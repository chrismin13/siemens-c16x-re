// FUN_09c470 @ 09c470  (80 bytes)

/* WARNING: Removing unreachable block (ram,0x09c4a6) */
/* WARNING: Removing unreachable block (ram,0x09c496) */

void FUN_09c470(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fdaa;
  if ((uVar2 & 0x1000) == 0) {
    return;
  }
  uVar2 = DAT_00fdf4;
  if (((((uVar2 & 0x100) == 0) && (uVar2 = DAT_00fdf4, (uVar2 & 0x400) == 0)) &&
      (uVar2 = DAT_00fd2c, (uVar2 & 0x40) == 0)) && (uVar2 = DAT_00fd8c, (uVar2 & 0x10) == 0)) {
    uVar1 = DAT_00fd52;
    uVar2 = DAT_00fd50;
    if ((((uVar2 & 0x100) == 0) && (uVar2 = DAT_00fd5c, (uVar2 & 0x10) == 0)) &&
       (uVar2 = DAT_00fd52, (uVar2 & 4) == 0)) {
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf;
      goto LAB_09c4ba;
    }
  }
  uVar2 = PSW;
  PSW = uVar2 | 0x40;
LAB_09c4ba:
  uVar1 = DAT_00fd14;
  uVar3 = PSW;
  uVar2 = DAT_00fd14;
  DAT_00fd14 = uVar2 & 0xfffb | ((uVar3 & 0x40) >> 6) << 2;
  return;
}


/* ---- disassembly ----
09c470  jnb 0xfdaa.0xc,0x09c4be
09c474  jb 0xfdf4.0x8,0x09c4b4
09c478  jmpr cc_UC,0x09c47a
09c47a  LAB_09c47a: jb 0xfdf4.0xa,0x09c4b4
09c47e  jmpr cc_UC,0x09c480
09c480  LAB_09c480: jb 0xfd2c.0x6,0x09c4b4
09c484  jmpr cc_UC,0x09c486
09c486  LAB_09c486: jb 0xfd8c.0x4,0x09c4b4
09c48a  jmpr cc_UC,0x09c48c
09c48c  LAB_09c48c: jnb 0xfd52.0x4,0x09c49a
09c490  jmpr cc_UC,0x09c492
09c492  LAB_09c492: movb RL4,#0x0
09c494  cmpb RL4,#0x0
09c496  jmpr cc_NE,0x09c4b4
09c498  jmpr cc_UC,0x09c49a
09c49a  LAB_09c49a: jnb 0xfd50.0x8,0x09c4a8
09c49e  jmpr cc_UC,0x09c4a0
09c4a0  LAB_09c4a0: mov r4,#0x1
09c4a2  cmp r4,#0x0
09c4a4  jmpr cc_NE,0x09c4b4
09c4a6  jmpr cc_UC,0x09c4a8
09c4a8  LAB_09c4a8: jb 0xfd5c.0x4,0x09c4b4
09c4ac  jmpr cc_UC,0x09c4ae
09c4ae  LAB_09c4ae: jb 0xfd52.0x2,0x09c4b4
09c4b2  jmpr cc_UC,0x09c4b8
09c4b4  LAB_09c4b4: bset 0xff10.0x6
09c4b6  jmpr cc_UC,0x09c4ba
09c4b8  LAB_09c4b8: bclr 0xff10.0x6
09c4ba  LAB_09c4ba: bmov 0xfd14.0x2,0xff10.0x6
09c4be  LAB_09c4be: rets
*/
