// lib_div_shl16_rnd_sat @ 0a4504  (36 bytes)

/* round(u16 a * 65536 / u16 b) -> u16, clamp 0xFFFF */

short lib_div_shl16_rnd_sat(ushort param_1,ushort param_2)

{
  uint uVar1;
  ushort uVar2;
  short sVar3;
  
  uVar1 = ((uint)param_1 << 0x10) / (uint)param_2;
  sVar3 = (short)uVar1;
  uVar2 = (ushort)(((uint)param_1 << 0x10) % (uint)param_2);
  if (param_2 != 0 && uVar1 < 0x10000) {
    if (param_2 - uVar2 <= uVar2) {
      sVar3 = sVar3 + 1;
    }
    return sVar3;
  }
  return -1;
}


/* ---- disassembly ----
0a4504  mov 0xfe0c,r12
0a4508  mov 0xfe0e,#0x0
0a450c  divlu r13
0a450e  jmpr cc_V,0x0a4522
0a4510  mov r4,0xfe0e
0a4514  sub r13,0xfe0c
0a4518  cmp r13,0xfe0c
0a451c  jmpr cc_UGT,0x0a4520
0a451e  add r4,#0x1
0a4520  LAB_0a4520: rets
0a4522  LAB_0a4522: mov r4,#0xffff
0a4526  rets
*/
