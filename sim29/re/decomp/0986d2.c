// lib_div_s16_u16_rnd_l @ 0986d2  (84 bytes)

/* s16 a / u16 b (DIVLU), rounded half away from zero, clamp s16 */

short lib_div_s16_u16_rnd_l(ushort param_1,ushort param_2)

{
  uint uVar1;
  ushort uVar2;
  short sVar3;
  
  if ((param_1 & 0x8000) == 0) {
    uVar1 = ((uint)param_1 << 0x10) / (uint)param_2;
    sVar3 = (short)uVar1;
    uVar2 = (ushort)(((uint)param_1 << 0x10) % (uint)param_2);
    if ((param_2 != 0 && uVar1 < 0x10000) && ((uVar1 & 0x8000) == 0)) {
      if (param_2 - uVar2 <= uVar2) {
        sVar3 = sVar3 + 1;
      }
      return sVar3;
    }
    return 0x7fff;
  }
  uVar1 = ((uint)-param_1 << 0x10) / (uint)param_2;
  sVar3 = (short)uVar1;
  uVar2 = (ushort)(((uint)-param_1 << 0x10) % (uint)param_2);
  if ((param_2 != 0 && uVar1 < 0x10000) && ((uVar1 & 0x8000) == 0)) {
    if (param_2 - uVar2 <= uVar2) {
      sVar3 = sVar3 + 1;
    }
    return -sVar3;
  }
  return -0x8000;
}


/* ---- disassembly ----
0986d2  mov 0xfe0e,#0x0
0986d6  jb r12.0xf,0x0986fe
0986da  mov 0xfe0c,r12
0986de  divlu r13
0986e0  jmpr cc_V,0x0986f8
0986e2  mov r4,0xfe0e
0986e6  jb r4.0xf,0x0986f8
0986ea  sub r13,0xfe0c
0986ee  cmp r13,0xfe0c
0986f2  jmpr cc_UGT,0x0986f6
0986f4  add r4,#0x1
0986f6  LAB_0986f6: rets
0986f8  LAB_0986f8: mov r4,#0x7fff
0986fc  rets
0986fe  LAB_0986fe: neg r12
098700  mov 0xfe0c,r12
098704  divlu r13
098706  jmpr cc_V,0x098720
098708  mov r4,0xfe0e
09870c  jb r4.0xf,0x098720
098710  sub r13,0xfe0c
098714  cmp r13,0xfe0c
098718  jmpr cc_UGT,0x09871c
09871a  add r4,#0x1
09871c  LAB_09871c: neg r4
09871e  rets
098720  LAB_098720: mov r4,#0x8000
098724  rets
*/
