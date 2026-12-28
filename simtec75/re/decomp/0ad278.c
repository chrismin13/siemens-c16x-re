// diag_service_mask_check @ 0ad278  (44 bytes)

/* table mask byte (+5+addressing 0xF434) & state 0xF433: 0 -> NRC 0x11 kept, no match -> 0x33 */

void diag_service_mask_check(short param_1,ushort param_2)

{
  byte bVar1;
  
  bVar1 = *(byte *)((uint3)(param_1 + -1 + (ushort)DAT_00f434) + (uint3)param_2 * 0x4000) & 0xf;
  if (bVar1 != 0) {
    if ((bVar1 & v_diag_sec_state) != 0) {
      v_diag_nrc = 0;
      return;
    }
    v_diag_nrc = 0x33;
  }
  return;
}


/* ---- disassembly ----
0ad278  sub r12,#0x1
0ad27a  movbz r14,0xf434
0ad27e  add r12,r14
0ad280  extp r13, #0x1
0ad282  movb RL1,[r12]
0ad284  andb RL1,#0xf
0ad288  jmpr cc_EQ,0x0ad2a2
0ad28a  movbz r12,RL1
0ad28c  movbz r13,0xf433
0ad290  and r12,r13
0ad292  jmpr cc_EQ,0x0ad29a
0ad294  movb 0xf435,0xff1c
0ad298  rets
0ad29a  LAB_0ad29a: movb RL1,#0x33
0ad29e  movb 0xf435,RL1
0ad2a2  LAB_0ad2a2: rets
*/
