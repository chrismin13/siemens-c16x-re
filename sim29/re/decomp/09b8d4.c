// FUN_09b8d4 @ 09b8d4  (32 bytes)

void FUN_09b8d4(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd0e;
  if (((uVar1 & 0x20) == 0) || (uVar1 = DAT_00fd0e, (uVar1 & 0x40) == 0)) {
    uVar1 = DAT_00fd7e;
    if (((uVar1 & 0x20) == 0) && (uVar1 = DAT_00fd78, (uVar1 & 0x8000) == 0)) {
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
    DAT_00fd0e = uVar1 & 0xfbff | ((uVar3 & 0x40) >> 6) << 10;
  }
  return;
}


/* ---- disassembly ----
09b8d4  jnb 0xfd0e.0x5,0x09b8dc
09b8d8  jb 0xfd0e.0x6,0x09b8f2
09b8dc  LAB_09b8dc: jb 0xfd7e.0x5,0x09b8e8
09b8e0  jmpr cc_UC,0x09b8e2
09b8e2  LAB_09b8e2: jb 0xfd78.0xf,0x09b8e8
09b8e6  jmpr cc_UC,0x09b8ec
09b8e8  LAB_09b8e8: bset 0xff10.0x6
09b8ea  jmpr cc_UC,0x09b8ee
09b8ec  LAB_09b8ec: bclr 0xff10.0x6
09b8ee  LAB_09b8ee: bmov 0xfd0e.0xa,0xff10.0x6
09b8f2  LAB_09b8f2: rets
*/
