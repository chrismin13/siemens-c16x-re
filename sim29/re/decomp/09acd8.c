// sys_pair8_check @ 09acd8  (20 bytes)

/* Validates offset-protected 8-bit warm-RAM pair [R12]==[R13]+0x93; sets PSW.C=1 on mismatch */

void sys_pair8_check(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if (*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) !=
      (char)(*(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + -0x6d)) {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
09acd8  movb RL4,[r12]
09acda  movb RL5,[r13]
09acdc  addb RL5,#0x93
09ace0  cmpb RL4,RL5
09ace2  jmpr cc_NE,0x09ace8
09ace4  bclr 0xff10.0x6
09ace6  rets
09ace8  LAB_09ace8: bset 0xff10.0x6
09acea  rets
*/
