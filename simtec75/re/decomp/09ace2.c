// sys_sum32_words @ 09ace2  (44 bytes)

/* adds R14 words from far R13:R12 into the 32-bit sum at [R15] */

void sys_sum32_words(ushort param_1,ushort param_2,short param_3,ushort param_4)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  
  uVar2 = *(ushort *)((uint3)(param_4 & 0x3fff) + 0x70000);
  sVar4 = *(short *)((uint3)(param_4 + 2 & 0x3fff) + 0x70000);
  for (; param_3 != 0; param_3 = param_3 + -1) {
    uVar3 = *(ushort *)((uint3)param_1 + (uint3)param_2 * 0x10000);
    bVar1 = CARRY2(uVar2,uVar3);
    uVar2 = uVar2 + uVar3;
    sVar4 = sVar4 + (ushort)bVar1;
    bVar1 = 0xfffd < param_1;
    param_1 = param_1 + 2;
    param_2 = param_2 + bVar1;
  }
  *(short *)((uint3)(param_4 + 2 & 0x3fff) + 0x70000) = sVar4;
  *(ushort *)((uint3)(param_4 & 0x3fff) + 0x70000) = uVar2;
  return;
}


/* ---- disassembly ----
09ace2  mov [-r0],r9
09ace4  mov [-r0],r8
09ace6  mov r8,[r15]
09ace8  mov r9,[r15+#0x2]
09acec  cmp r14,#0x0
09acee  jmpr cc_EQ,0x09ad02
09acf0  LAB_09acf0: exts r13, #0x1
09acf2  mov r1,[r12]
09acf4  mov r2,#0x0
09acf6  add r8,r1
09acf8  addc r9,r2
09acfa  add r12,#0x2
09acfc  addc r13,#0x0
09acfe  sub r14,#0x1
09ad00  jmpr cc_NE,0x09acf0
09ad02  LAB_09ad02: mov [r15+#0x2],r9
09ad06  mov [r15],r8
09ad08  mov r8,[r0+]
09ad0a  mov r9,[r0+]
09ad0c  rets
*/
