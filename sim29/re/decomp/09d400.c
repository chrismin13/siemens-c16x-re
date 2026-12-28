// FUN_09d400 @ 09d400  (24 bytes)

void FUN_09d400(void)

{
  ushort uVar1;
  
  if ((DAT_002225 != '\0') &&
     ((uVar1 = DAT_00fd16, (uVar1 & 2) != 0 || (uVar1 = DAT_00fd16, (uVar1 & 4) != 0)))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
09d400  movb RL4,0x2225
09d404  cmpb RL4,#0x0
09d406  jmpr cc_EQ,0x09d414
09d408  jb 0xfd16.0x1,0x09d410
09d40c  jnb 0xfd16.0x2,0x09d414
09d410  LAB_09d410: bclr 0xff10.0x6
09d412  rets
09d414  LAB_09d414: bset 0xff10.0x6
09d416  rets
*/
