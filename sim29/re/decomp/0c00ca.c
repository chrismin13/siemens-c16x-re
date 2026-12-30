// obd_m06_mask_20_frag @ 0c00ca  (50 bytes)

/* Unused Mode $06 MID $20 mask tail fragment (writes 0xF1C59&0x80 .. 0xF1C5C&0x01) [unused] */

void obd_m06_mask_20_frag(ushort param_1,ushort param_2)

{
  *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
       *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x06';
  *(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) = c_obd_m06_mask_20_hi & 0x80;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0xf0000) = 0;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) = 0;
  *(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) = c_obd_m06_mask_20_lo & 1;
  return;
}


/* ---- disassembly ----
0c00ca  movb RL4,[r13]
0c00cc  addb RL4,#0x6
0c00ce  movb [r13],RL4
0c00d0  jmpr cc_UC,0x0c00d8
0c00d8  LAB_0c00d8: movb RL4,0x1c59
0c00dc  andb RL4,#0x80
0c00e0  mov r5,r12
0c00e2  add r12,#0x1
0c00e4  movb [r5],RL4
0c00e6  movb RL4,#0x0
0c00e8  mov r5,r12
0c00ea  add r12,#0x1
0c00ec  movb [r5],RL4
0c00ee  mov r5,r12
0c00f0  add r12,#0x1
0c00f2  movb [r5],RL4
0c00f4  movb RL4,0x1c5c
0c00f8  andb RL4,#0x1
0c00fa  mov r5,r12
0c00fc  add r12,#0x1
0c00fe  movb [r5],RL4
0c0100  rets
*/
