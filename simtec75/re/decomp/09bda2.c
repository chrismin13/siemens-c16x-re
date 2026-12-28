// can2_pend_pop @ 09bda2  (36 bytes)

/* Returns the number of the highest bit set in the list R12 points to and clears it, with mask
   table 0x9345C (09bda2). Used for the finished CAN2 objects 0xF7D8 (sent) and 0xF7DA (received) */

undefined1 can2_pend_pop(ushort param_1)

{
  short sVar1;
  short sVar2;
  
  sVar1 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000);
  sVar2 = 0;
  if (sVar1 != 0) {
    sVar2 = LZCOUNT(sVar1);
  }
  CC11IC = CC11IC & 0xffbf;
  *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) =
       *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) &
       *(ushort *)((uint3)(ushort)(sVar2 << 1) + 0x9345c);
  CC11IC = CC11IC | 0x40;
  return (char)sVar2;
}


/* ---- disassembly ----
09bda2  mov [-r0],r6
09bda4  mov r14,[r12]
09bda6  prior r13,r14
09bda8  mov r6,r13
09bdaa  extr #0x1
09bdac  bclr 0xff8e.0x6
09bdae  movbz r13,RL6
09bdb0  shl r13,#0x1
09bdb2  mov r14,[r13+#0xb45c]
09bdb6  mov r13,[r12]
09bdb8  and r13,r14
09bdba  mov [r12],r13
09bdbc  extr #0x1
09bdbe  bset 0xff8e.0x6
09bdc0  movb RL4,RL6
09bdc2  mov r6,[r0+]
09bdc4  rets
*/
