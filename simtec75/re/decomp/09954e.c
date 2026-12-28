// can_msgobj_int_ack @ 09954e  (54 bytes)

/* Takes the next finished CAN1 message object: highest bit set in the software list R12 points to
   (0xF7F0 sent or 0xF7F2 received), returns its index (0 = object 1) and clears the bit with mask
   table 0x93410 while the CAN1 interrupt is held off. For the shared send object 13 it first counts
   0xCD53 down and clears the bit only at 0, so no finished frame is lost when several ended before
   the task ran (09954e; count raised in can_isr 09df24 and at 099168). It does not touch the
   interrupt bits of the chip */

undefined1 can_msgobj_int_ack(ushort param_1)

{
  short sVar1;
  short sVar2;
  
  sVar1 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000);
  sVar2 = 0;
  if (sVar1 != 0) {
    sVar2 = LZCOUNT(sVar1);
  }
  CC7IC = CC7IC & 0xffbf;
  if ((sVar2 != 0xc) || (DAT_00cd53 = DAT_00cd53 + -1, DAT_00cd53 == '\0')) {
    *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) =
         *(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) &
         *(ushort *)((uint3)(ushort)(sVar2 << 1) + 0x93410);
  }
  CC7IC = CC7IC | 0x40;
  return (char)sVar2;
}


/* ---- disassembly ----
09954e  mov [-r0],r6
099550  mov r14,[r12]
099552  prior r13,r14
099554  mov r6,r13
099556  extr #0x1
099558  bclr 0xff86.0x6
09955a  movbz r13,RL6
09955c  cmp r13,#0xc
099560  jmpr cc_NE,0x09956c
099562  addb 0xcd53,0xff1e
099566  movb RL1,0xcd53
09956a  jmpr cc_NE,0x09957a
09956c  LAB_09956c: movbz r13,RL6
09956e  shl r13,#0x1
099570  mov r14,[r13+#0xb410]
099574  mov r13,[r12]
099576  and r13,r14
099578  mov [r12],r13
09957a  LAB_09957a: extr #0x1
09957c  bset 0xff86.0x6
09957e  movb RL4,RL6
099580  mov r6,[r0+]
099582  rets
*/
