// FUN_09b902 @ 09b902  (136 bytes)

/* WARNING: Removing unreachable block (ram,0x09b93e) */

void FUN_09b902(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd2c;
  if (((uVar1 & 0x40) == 0) && (uVar1 = DAT_00fdf4, (uVar1 & 0x80) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar3 = PSW;
  uVar1 = DAT_00fd0e;
  DAT_00fd0e = uVar1 & 0xf7ff | ((uVar3 & 0x40) >> 6) << 0xb;
  uVar1 = DAT_00fdf4;
  if ((((uVar1 & 0x80) == 0) && (uVar1 = DAT_00fd2c, (uVar1 & 0x40) == 0)) &&
     (uVar1 = DAT_00fd46, (uVar1 & 1) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar3 = PSW;
  uVar1 = DAT_00fd0e;
  DAT_00fd0e = uVar1 & 0xefff | ((uVar3 & 0x40) >> 6) << 0xc;
  uVar1 = DAT_00fd72;
  if ((((((uVar1 & 0x100) == 0) && (uVar1 = DAT_00fd3e, (uVar1 & 0x1000) == 0)) &&
       ((uVar1 = DAT_00fdf4, (uVar1 & 0x80) == 0 &&
        ((uVar1 = DAT_00fd2c, (uVar1 & 0x40) == 0 && (uVar1 = DAT_00fd40, (uVar1 & 0x4000) == 0)))))
       ) && (uVar1 = DAT_00fd3a, (uVar1 & 0x100) == 0)) &&
     ((((uVar1 = DAT_00fd46, (uVar1 & 1) == 0 && (uVar1 = DAT_00fd44, (uVar1 & 0x8000) == 0)) &&
       (uVar1 = DAT_00fd5a, (uVar1 & 0x100) == 0)) &&
      ((uVar1 = DAT_00fd86, (uVar1 & 0x1000) == 0 && (uVar1 = DAT_00fd86, (uVar1 & 0x2000) == 0)))))
     ) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar2 = DAT_00fd0e;
  uVar3 = PSW;
  uVar1 = DAT_00fd0e;
  DAT_00fd0e = uVar1 & 0xdfff | ((uVar3 & 0x40) >> 6) << 0xd;
  return;
}


/* ---- disassembly ----
09b902  jb 0xfd2c.0x6,0x09b90e
09b906  jmpr cc_UC,0x09b908
09b908  LAB_09b908: jb 0xfdf4.0x7,0x09b90e
09b90c  jmpr cc_UC,0x09b912
09b90e  LAB_09b90e: bset 0xff10.0x6
09b910  jmpr cc_UC,0x09b914
09b912  LAB_09b912: bclr 0xff10.0x6
09b914  LAB_09b914: bmov 0xfd0e.0xb,0xff10.0x6
09b918  jb 0xfdf4.0x7,0x09b92a
09b91c  jmpr cc_UC,0x09b91e
09b91e  LAB_09b91e: jb 0xfd2c.0x6,0x09b92a
09b922  jmpr cc_UC,0x09b924
09b924  LAB_09b924: jb 0xfd46.0x0,0x09b92a
09b928  jmpr cc_UC,0x09b92e
09b92a  LAB_09b92a: bset 0xff10.0x6
09b92c  jmpr cc_UC,0x09b930
09b92e  LAB_09b92e: bclr 0xff10.0x6
09b930  LAB_09b930: bmov 0xfd0e.0xc,0xff10.0x6
09b934  jb 0xfd72.0x8,0x09b97e
09b938  jmpr cc_UC,0x09b93a
09b93a  LAB_09b93a: movb RL4,#0x0
09b93c  cmpb RL4,#0x0
09b93e  jmpr cc_NE,0x09b97e
09b940  jmpr cc_UC,0x09b942
09b942  LAB_09b942: jb 0xfd3e.0xc,0x09b97e
09b946  jmpr cc_UC,0x09b948
09b948  LAB_09b948: jb 0xfdf4.0x7,0x09b97e
09b94c  jmpr cc_UC,0x09b94e
09b94e  LAB_09b94e: jb 0xfd2c.0x6,0x09b97e
09b952  jmpr cc_UC,0x09b954
09b954  LAB_09b954: jb 0xfd40.0xe,0x09b97e
09b958  jmpr cc_UC,0x09b95a
09b95a  LAB_09b95a: jb 0xfd3a.0x8,0x09b97e
09b95e  jmpr cc_UC,0x09b960
09b960  LAB_09b960: jb 0xfd46.0x0,0x09b97e
09b964  jmpr cc_UC,0x09b966
09b966  LAB_09b966: jb 0xfd44.0xf,0x09b97e
09b96a  jmpr cc_UC,0x09b96c
09b96c  LAB_09b96c: jb 0xfd5a.0x8,0x09b97e
09b970  jmpr cc_UC,0x09b972
09b972  LAB_09b972: jb 0xfd86.0xc,0x09b97e
09b976  jmpr cc_UC,0x09b978
09b978  LAB_09b978: jb 0xfd86.0xd,0x09b97e
09b97c  jmpr cc_UC,0x09b982
09b97e  LAB_09b97e: bset 0xff10.0x6
09b980  jmpr cc_UC,0x09b984
09b982  LAB_09b982: bclr 0xff10.0x6
09b984  LAB_09b984: bmov 0xfd0e.0xd,0xff10.0x6
09b988  rets
*/
