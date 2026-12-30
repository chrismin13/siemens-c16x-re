// sys_pair16_check @ 09aa9e  (20 bytes)

/* Validates offset-protected 16-bit warm-RAM pair [R12]==[R13]+0x6393; sets PSW.C=1 on mismatch */

void sys_pair16_check(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if (*(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) !=
      *(short *)((uint3)(param_2 & 0x3fff) + 0xf0000) + 0x6393) {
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
