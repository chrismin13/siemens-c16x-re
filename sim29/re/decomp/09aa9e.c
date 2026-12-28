// FUN_09aa9e @ 09aa9e  (20 bytes)

void FUN_09aa9e(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if (*(short *)(uint3)param_1 != *(short *)(uint3)param_2 + 0x6393) {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
09aa9e  mov r4,[r12]
09aaa0  mov r5,[r13]
09aaa2  add r5,#0x6393
09aaa6  cmp r4,r5
09aaa8  jmpr cc_NE,0x09aaae
09aaaa  bclr 0xff10.0x6
09aaac  rets
09aaae  LAB_09aaae: bset 0xff10.0x6
09aab0  rets
*/
