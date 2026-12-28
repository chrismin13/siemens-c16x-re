// sys_xor6_ofs9 @ 09a370  (24 bytes)

/* XOR of the six bytes at address R12 + 9 to + 14. [dead code] nothing calls it */

byte sys_xor6_ofs9(short param_1)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = 0;
  uVar3 = param_1 + 9;
  bVar2 = *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000);
  do {
    uVar3 = uVar3 + 1;
    bVar2 = bVar2 ^ *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 5);
  return bVar2;
}


/* ---- disassembly ----
09a370  movb RL1,#0x0
09a372  add r12,#0x9
09a376  movb RL2,[r12]
09a378  LAB_09a378: add r12,#0x1
09a37a  movb RL3,[r12]
09a37c  xorb RL2,RL3
09a37e  addb RL1,#0x1
09a380  cmpb RL1,#0x5
09a382  jmpr cc_C,0x09a378
09a384  movb RL4,RL2
09a386  rets
*/
