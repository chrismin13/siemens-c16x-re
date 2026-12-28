// FUN_09d6a8 @ 09d6a8  (156 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09d6a8(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xffbf;
  uVar1 = DAT_00f91e;
  uVar3 = DAT_00fd9e;
  FUN_0e697e(uVar1 & 0x3ff,700,500,(byte)uVar3 & 1);
  uVar2 = PSW;
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 & 0xfffe | (uVar2 & 0x40) >> 6;
  uVar2 = DAT_00fd9e;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xff7f | (uVar2 & 1) << 7;
  uVar2 = DAT_00fd18;
  uVar1 = DAT_00c946;
  if (((uVar1 & 0x4000) == 0) || (uVar1 = DAT_00fd18, (uVar1 & 0x80) != 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar4 = PSW;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xffdf | ((uVar4 & 0x40) >> 6) << 5;
  uVar1 = DAT_00fd18;
  if ((uVar1 & 0x20) == 0) {
    if ((uVar2 & 0x20) != 0) {
      DAT_00f80e = _DAT_001dec;
    }
  }
  else {
    uVar1 = DAT_00fd18;
    DAT_00fd18 = uVar1 | 0x10;
  }
  uVar1 = DAT_00fdf2;
  if ((uVar1 & 1) == 0) {
    uVar1 = DAT_00fd18;
    if (((((uVar1 & 0x1000) == 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x4000) != 0)) &&
        (uVar1 = DAT_00fd18, (uVar1 & 2) != 0)) && (uVar1 = DAT_00fd22, (uVar1 & 0x20) != 0)) {
      uVar1 = DAT_00fd18;
      if (((uVar1 & 4) != 0) && (uVar1 = DAT_00fd22, (uVar1 & 0x10) != 0)) {
        uVar1 = DAT_00fd18;
        DAT_00fd18 = uVar1 | 0x800;
      }
      uVar1 = DAT_00fd18;
      DAT_00fd18 = uVar1 | 0x1000;
    }
    uVar1 = DAT_00fd30;
    if (((uVar1 & 0x100) == 0) && (uVar1 = DAT_00c946, (uVar1 & 0x4000) != 0)) {
      uVar1 = DAT_00fd18;
      DAT_00fd18 = uVar1 | 0x800;
    }
    if ((DAT_002226 != '\0') || (uVar1 = DAT_00fd18, (uVar1 & 0x800) != 0)) {
      uVar1 = DAT_00fdf2;
      DAT_00fdf2 = uVar1 | 1;
    }
  }
  return;
}


/* ---- disassembly ----
09d6a8  mov [-r0],r9
09d6aa  bclr 0xfd18.0x8
09d6ac  bclr 0xfd18.0x6
09d6ae  mov r12,0xf91e
09d6b2  and r12,#0x3ff
09d6b6  mov r13,#0x2bc
09d6ba  mov r14,#0x1f4
09d6be  movb RL4,#0x0
09d6c0  bmov r4.0x0,0xfd9e.0x0
09d6c4  movbs r15,RL4
09d6c6  calls 0x0e697e
09d6ca  bmov 0xfd9e.0x0,0xff10.0x6
09d6ce  bmov 0xfd18.0x7,0xfd9e.0x0
09d6d2  bmov r9.0x0,0xfd18.0x5
09d6d6  mov r4,0xc946
09d6da  jnb r4.0xe,0x09d6ea
09d6de  jmpr cc_UC,0x09d6e0
09d6e0  LAB_09d6e0: jnb 0xfd18.0x7,0x09d6e6
09d6e4  jmpr cc_UC,0x09d6ea
09d6e6  LAB_09d6e6: bset 0xff10.0x6
09d6e8  jmpr cc_UC,0x09d6ec
09d6ea  LAB_09d6ea: bclr 0xff10.0x6
09d6ec  LAB_09d6ec: bmov 0xfd18.0x5,0xff10.0x6
09d6f0  jnb 0xfd18.0x5,0x09d6f8
09d6f4  bset 0xfd18.0x4
09d6f6  jmpr cc_UC,0x09d704
09d6f8  LAB_09d6f8: jnb r9.0x0,0x09d704
09d6fc  mov r4,0x1dec
09d700  mov 0xf80e,r4
09d704  LAB_09d704: jb 0xfdf2.0x0,0x09d740
09d708  jb 0xfd18.0xc,0x09d724
09d70c  jnb 0xfdaa.0xe,0x09d724
09d710  jnb 0xfd18.0x1,0x09d724
09d714  jnb 0xfd22.0x5,0x09d724
09d718  jnb 0xfd18.0x2,0x09d722
09d71c  jnb 0xfd22.0x4,0x09d722
09d720  bset 0xfd18.0xb
09d722  LAB_09d722: bset 0xfd18.0xc
09d724  LAB_09d724: jb 0xfd30.0x8,0x09d732
09d728  mov r4,0xc946
09d72c  jnb r4.0xe,0x09d732
09d730  bset 0xfd18.0xb
09d732  LAB_09d732: movb RL4,0x2226
09d736  cmpb RL4,#0x0
09d738  jmpr cc_NE,0x09d73e
09d73a  jnb 0xfd18.0xb,0x09d740
09d73e  LAB_09d73e: bset 0xfdf2.0x0
09d740  LAB_09d740: mov r9,[r0+]
09d742  rets
*/
