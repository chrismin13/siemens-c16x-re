// lib_muldiv_s16_u16_s16_sat_u16 @ 0987ba  (62 bytes)

/* round(s16 a * u16 b / s16 c) -> u16 saturated [0..0xFFFF] */

short lib_muldiv_s16_u16_s16_sat_u16(ushort param_1,ushort param_2,ushort param_3)

{
  bool bVar1;
  uint uVar2;
  ushort uVar3;
  byte bVar4;
  byte bVar5;
  short sVar6;
  
  if (param_3 == 0) {
    if ((param_2 != 0) && ((param_1 & 0x8000) != 0)) {
      return 0;
    }
  }
  else {
    bVar5 = (byte)(param_3 >> 8) & 0x80;
    bVar4 = (byte)(param_1 >> 8);
    if ((bool)((bVar4 ^ bVar5) >> 7)) {
      return 0;
    }
    if ((bool)((bVar4 & bVar5) >> 7)) {
      param_1 = -param_1;
      param_3 = -param_3;
    }
    uVar2 = ((uint)param_1 * (uint)param_2) / (uint)param_3;
    sVar6 = (short)uVar2;
    uVar3 = (ushort)(((uint)param_1 * (uint)param_2) % (uint)param_3);
    if ((param_3 != 0 && uVar2 < 0x10000) &&
       ((uVar3 < param_3 - uVar3 || (bVar1 = sVar6 != -1, sVar6 = sVar6 + 1, bVar1)))) {
      return sVar6;
    }
  }
  return -1;
}


/* ---- disassembly ----
0987ba  or r14,r14
0987bc  jmpr cc_EQ,0x0987ee
0987be  bcmp r12.0xf,r14.0xf
0987c2  jmpr cc_N,0x0987ea
0987c4  jmpr cc_NC,0x0987ca
0987c6  neg r12
0987c8  neg r14
0987ca  LAB_0987ca: mulu r12,r13
0987cc  divlu r14
0987ce  jmpr cc_V,0x0987e4
0987d0  mov r4,0xfe0e
0987d4  sub r14,0xfe0c
0987d8  cmp r14,0xfe0c
0987dc  jmpr cc_UGT,0x0987e2
0987de  add r4,#0x1
0987e0  jmpr cc_C,0x0987e4
0987e2  LAB_0987e2: rets
0987e4  LAB_0987e4: mov r4,#0xffff
0987e8  rets
0987ea  LAB_0987ea: mov r4,#0x0
0987ec  rets
0987ee  LAB_0987ee: or r13,r13
0987f0  jmpr cc_EQ,0x0987e4
0987f2  jb r12.0xf,0x0987ea
0987f6  jmpr cc_UC,0x0987e4
*/
