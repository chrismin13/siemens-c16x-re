// lib_muldiv_u16_s16_u16_rnd_sat @ 0a45be  (90 bytes)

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
0a45be  or r14,r14
0a45c0  jmpr cc_EQ,0x0a460e
0a45c2  jnb r13.0xf,0x0a45ec
0a45c6  neg r13
0a45c8  mulu r12,r13
0a45ca  divlu r14
0a45cc  jmpr cc_V,0x0a45e6
0a45ce  mov r4,0xfe0e
0a45d2  sub r14,0xfe0c
0a45d6  cmp r14,0xfe0c
0a45da  jmpr cc_UGT,0x0a45de
0a45dc  add r4,#0x1
0a45de  LAB_0a45de: jb r4.0xf,0x0a45e6
0a45e2  neg r4
0a45e4  rets
0a45e6  LAB_0a45e6: mov r4,#0x8000
0a45ea  rets
0a45ec  LAB_0a45ec: mulu r12,r13
0a45ee  divlu r14
0a45f0  jmpr cc_V,0x0a4608
0a45f2  mov r4,0xfe0e
0a45f6  sub r14,0xfe0c
0a45fa  cmp r14,0xfe0c
0a45fe  jmpr cc_UGT,0x0a4602
0a4600  add r4,#0x1
0a4602  LAB_0a4602: jb r4.0xf,0x0a4608
0a4606  rets
0a4608  LAB_0a4608: mov r4,#0x7fff
0a460c  rets
0a460e  LAB_0a460e: or r12,r12
0a4610  jmpr cc_EQ,0x0a4608
0a4612  jb r13.0xf,0x0a45e6
0a4616  caseD_43: jmpr cc_UC,0x0a4608
*/
