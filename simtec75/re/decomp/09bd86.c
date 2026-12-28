// can2_busoff_status @ 09bd86  (28 bytes)

/* Bus status of CAN2 into the request: 3 = bus-off (bit 15 of register 0xEE00), 0 = fine (09bd86)
    */

undefined1 can2_busoff_status(short param_1)

{
  if ((C2CSR & 0x8000) == 0) {
    *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) = 0;
  }
  else {
    *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) = 3;
  }
  return 0;
}


/* ---- disassembly ----
09bd86  mov r13,#0xee00
09bd8a  mov r13,[r13]
09bd8c  jnb r13.0xf,0x09bd98
09bd90  movb RL1,#0x3
09bd92  movb [r12+#0x2],RL1
09bd96  jmpr cc_UC,0x09bd9e
09bd98  LAB_09bd98: movb RL1,#0x0
09bd9a  movb [r12+#0x2],RL1
09bd9e  LAB_09bd9e: movb RL4,#0x0
09bda0  rets
*/
