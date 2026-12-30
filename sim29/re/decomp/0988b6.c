// lib_muldiv_s16_u16_s16_rnd_sat @ 0988b6  (108 bytes)

/* round(s16 a * u16 b / s16 c) -> s16 saturated */

ushort lib_muldiv_s16_u16_s16_rnd_sat(ushort param_1,ushort param_2,ushort param_3)

{
  uint uVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  
  if (param_3 == 0) {
    if ((param_2 != 0) && ((param_1 & 0x8000) != 0)) {
      return 0x8000;
    }
  }
  else {
    bVar4 = (byte)(param_3 >> 8) & 0x80;
    bVar3 = (byte)(param_1 >> 8);
    if ((bool)((bVar3 ^ bVar4) >> 7)) {
      if ((param_1 & 0x8000) != 0) {
        param_1 = -param_1;
      }
      if ((param_3 & 0x8000) != 0) {
        param_3 = -param_3;
      }
      uVar1 = ((uint)param_1 * (uint)param_2) / (uint)param_3;
      uVar5 = (ushort)uVar1;
      uVar2 = (ushort)(((uint)param_1 * (uint)param_2) % (uint)param_3);
      if (param_3 == 0 || 0xffff < uVar1) {
        return 0x8000;
      }
      if (param_3 - uVar2 <= uVar2) {
        uVar5 = uVar5 + 1;
      }
      if ((uVar5 & 0x8000) != 0) {
        return 0x8000;
      }
      return -uVar5;
    }
    if ((bool)((bVar3 & bVar4) >> 7)) {
      param_1 = -param_1;
      param_3 = -param_3;
    }
    uVar1 = ((uint)param_1 * (uint)param_2) / (uint)param_3;
    uVar5 = (ushort)uVar1;
    uVar2 = (ushort)(((uint)param_1 * (uint)param_2) % (uint)param_3);
    if (param_3 != 0 && uVar1 < 0x10000) {
      if (param_3 - uVar2 <= uVar2) {
        uVar5 = uVar5 + 1;
      }
      if ((uVar5 & 0x8000) == 0) {
        return uVar5;
      }
    }
  }
  return 0x7fff;
}


/* ---- disassembly ----
0988b6  or r14,r14
0988b8  jmpr cc_EQ,0x098918
0988ba  bcmp r12.0xf,r14.0xf
0988be  jmpr cc_N,0x0988e8
0988c0  jmpr cc_NC,0x0988c6
0988c2  neg r12
0988c4  neg r14
0988c6  LAB_0988c6: mulu r12,r13
0988c8  divlu r14
0988ca  jmpr cc_V,0x0988e2
0988cc  mov r4,0xfe0e
0988d0  sub r14,0xfe0c
0988d4  cmp r14,0xfe0c
0988d8  jmpr cc_UGT,0x0988dc
0988da  add r4,#0x1
0988dc  LAB_0988dc: jb r4.0xf,0x0988e2
0988e0  rets
0988e2  LAB_0988e2: mov r4,#0x7fff
0988e6  rets
0988e8  LAB_0988e8: jnb r12.0xf,0x0988ee
0988ec  neg r12
0988ee  LAB_0988ee: jnb r14.0xf,0x0988f4
0988f2  neg r14
0988f4  LAB_0988f4: mulu r12,r13
0988f6  divlu r14
0988f8  jmpr cc_V,0x098912
0988fa  mov r4,0xfe0e
0988fe  sub r14,0xfe0c
098902  cmp r14,0xfe0c
098906  jmpr cc_UGT,0x09890a
098908  add r4,#0x1
09890a  LAB_09890a: jb r4.0xf,0x098912
09890e  neg r4
098910  rets
098912  LAB_098912: mov r4,#0x8000
098916  rets
098918  LAB_098918: or r13,r13
09891a  jmpr cc_EQ,0x0988e2
09891c  jb r12.0xf,0x098912
098920  jmpr cc_UC,0x0988e2
*/
