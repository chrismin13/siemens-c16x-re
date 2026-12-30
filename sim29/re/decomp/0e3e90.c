// can2_sat_inc_u8 @ 0e3e90  (28 bytes)

/* Saturating increment of byte [R12] by step 0x90361 (1) up to max 0x90362 (0xFF) */

void can2_sat_inc_u8(ushort param_1)

{
  if ((short)(ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) <=
      (short)((ushort)DAT_090362 - (ushort)DAT_090361)) {
    *(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) + DAT_090361;
  }
  return;
}


/* ---- disassembly ----
0e3e90  movbz r4,0x4362
0e3e94  movbz r5,0x4361
0e3e98  sub r4,r5
0e3e9a  movb RL5,[r12]
0e3e9c  movbz r5,RL5
0e3e9e  cmp r5,r4
0e3ea0  jmpr cc_SGT,0x0e3eaa
0e3ea2  movb RL4,[r12]
0e3ea4  addb RL4,0x4361
0e3ea8  movb [r12],RL4
0e3eaa  LAB_0e3eaa: rets
*/
