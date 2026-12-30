// lib_div_shl16_rnd_sat @ 098770  (36 bytes)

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
098770  mov 0xfe0c,r12
098774  mov 0xfe0e,#0x0
098778  divlu r13
09877a  jmpr cc_V,0x09878e
09877c  mov r4,0xfe0e
098780  sub r13,0xfe0c
098784  cmp r13,0xfe0c
098788  jmpr cc_UGT,0x09878c
09878a  add r4,#0x1
09878c  LAB_09878c: rets
09878e  LAB_09878e: mov r4,#0xffff
098792  rets
*/
