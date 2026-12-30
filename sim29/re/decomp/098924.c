// lib_muldiv_u16_s16_u16_rnd_sat @ 098924  (90 bytes)

/* round(u16 a * s16 b / u16 c) -> s16 saturated */

ushort lib_muldiv_u16_s16_u16_rnd_sat(ushort param_1,ushort param_2,ushort param_3)

{
  uint uVar1;
  ushort uVar2;
  ushort uVar3;
  
  if (param_3 == 0) {
    if ((param_1 != 0) && ((param_2 & 0x8000) != 0)) {
      return 0x8000;
    }
  }
  else {
    if ((param_2 & 0x8000) != 0) {
      uVar1 = ((uint)param_1 * (uint)-param_2) / (uint)param_3;
      uVar3 = (ushort)uVar1;
      uVar2 = (ushort)(((uint)param_1 * (uint)-param_2) % (uint)param_3);
      if (param_3 == 0 || 0xffff < uVar1) {
        return 0x8000;
      }
      if (param_3 - uVar2 <= uVar2) {
        uVar3 = uVar3 + 1;
      }
      if ((uVar3 & 0x8000) != 0) {
        return 0x8000;
      }
      return -uVar3;
    }
    uVar1 = ((uint)param_1 * (uint)param_2) / (uint)param_3;
    uVar3 = (ushort)uVar1;
    uVar2 = (ushort)(((uint)param_1 * (uint)param_2) % (uint)param_3);
    if (param_3 != 0 && uVar1 < 0x10000) {
      if (param_3 - uVar2 <= uVar2) {
        uVar3 = uVar3 + 1;
      }
      if ((uVar3 & 0x8000) == 0) {
        return uVar3;
      }
    }
  }
  return 0x7fff;
}


/* ---- disassembly ----
098924  or r14,r14
098926  jmpr cc_EQ,0x098974
098928  jnb r13.0xf,0x098952
09892c  neg r13
09892e  mulu r12,r13
098930  divlu r14
098932  jmpr cc_V,0x09894c
098934  mov r4,0xfe0e
098938  sub r14,0xfe0c
09893c  cmp r14,0xfe0c
098940  jmpr cc_UGT,0x098944
098942  add r4,#0x1
098944  LAB_098944: jb r4.0xf,0x09894c
098948  neg r4
09894a  rets
09894c  LAB_09894c: mov r4,#0x8000
098950  rets
098952  LAB_098952: mulu r12,r13
098954  divlu r14
098956  jmpr cc_V,0x09896e
098958  mov r4,0xfe0e
09895c  sub r14,0xfe0c
098960  cmp r14,0xfe0c
098964  jmpr cc_UGT,0x098968
098966  add r4,#0x1
098968  LAB_098968: jb r4.0xf,0x09896e
09896c  rets
09896e  LAB_09896e: mov r4,#0x7fff
098972  rets
098974  LAB_098974: or r12,r12
098976  jmpr cc_EQ,0x09896e
098978  jb r13.0xf,0x09894c
09897c  jmpr cc_UC,0x09896e
*/
