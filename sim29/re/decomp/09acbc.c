// sys_triple8_check @ 09acbc  (28 bytes)

/* Validates triplicated 8-bit warm-RAM value [R13]==[R12]+1 && [R14]==[R12]+2; sets PSW.C=1 on
   mismatch */

void sys_triple8_check(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  
  if ((*(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) ==
       (char)(*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) + '\x01')) &&
     (*(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) ==
      (char)(*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) + '\x02'))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
09acbc  movb RL4,[r13]
09acbe  movb RL5,[r12]
09acc0  addb RL5,#0x1
09acc2  cmpb RL4,RL5
09acc4  jmpr cc_NE,0x09acd4
09acc6  movb RL4,[r14]
09acc8  movb RL5,[r12]
09acca  addb RL5,#0x2
09accc  cmpb RL4,RL5
09acce  jmpr cc_NE,0x09acd4
09acd0  bclr 0xff10.0x6
09acd2  rets
09acd4  LAB_09acd4: bset 0xff10.0x6
09acd6  rets
*/
