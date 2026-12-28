// lib_inc_sat_u8 @ 09c326  (18 bytes)

/* byte [R12] += 1 while < 0xFF */

void lib_inc_sat_u8(ushort param_1)

{
  if (*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) != -1) {
    *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) =
         *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) + '\x01';
  }
  return;
}


/* ---- disassembly ----
09c326  movb RL1,[r12]
09c328  movbz r13,RL1
09c32a  cmp r13,#0xfe
09c32e  jmpr cc_SGT,0x09c336
09c330  movb RL1,[r12]
09c332  addb RL1,#0x1
09c334  movb [r12],RL1
09c336  LAB_09c336: rets
*/
