// sys_xor8 @ 09a35c  (20 bytes)

/* XOR of 8 bytes at R12 (frame check byte of the watchdog-module frame) */

byte sys_xor8(ushort param_1)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = '\0';
  bVar2 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000);
  do {
    param_1 = param_1 + 1;
    bVar2 = bVar2 ^ *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000);
    cVar1 = cVar1 + '\x01';
  } while (cVar1 != '\a');
  return bVar2;
}


/* ---- disassembly ----
09a35c  movb RL1,#0x0
09a35e  movb RL2,[r12]
09a360  LAB_09a360: add r12,#0x1
09a362  movb RL3,[r12]
09a364  xorb RL2,RL3
09a366  addb RL1,#0x1
09a368  cmpb RL1,#0x7
09a36a  jmpr cc_NE,0x09a360
09a36c  movb RL4,RL2
09a36e  rets
*/
