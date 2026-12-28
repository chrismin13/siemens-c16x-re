// lib_muldiv_s16_s16_u16_rnd_sat @ 0a4702  (66 bytes)

/* round(s16 a * s16 b / u16 c) -> s16 saturated; c=0 -> by sign */

ushort lib_muldiv_s16_s16_u16_rnd_sat(ushort param_1,ushort param_2,ushort param_3)

{
  uint uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = 0;
  if ((param_1 & 0x8000) != 0) {
    param_1 = -param_1;
    uVar3 = 0xffff;
  }
  if ((param_2 & 0x8000) != 0) {
    param_2 = -param_2;
    uVar3 = ~uVar3;
  }
  if (param_3 != 0) {
    uVar1 = ((uint)param_1 * (uint)param_2) / (uint)param_3;
    uVar4 = (ushort)uVar1;
    uVar2 = (ushort)(((uint)param_1 * (uint)param_2) % (uint)param_3);
    if (param_3 != 0 && uVar1 < 0x10000) {
      if (param_3 - uVar2 <= uVar2) {
        uVar4 = uVar4 + 1;
      }
      if ((uVar4 & 0x8000) == 0) {
        if ((uVar3 & 0x8000) != 0) {
          uVar4 = -uVar4;
        }
        return uVar4;
      }
    }
  }
  return 0x7fff - ((short)uVar3 >> 0xf);
}


/* ---- disassembly ----
0a4702  xor r1,r1
0a4704  jnb r12.0xf,0x0a470c
0a4708  neg r12
0a470a  cpl r1
0a470c  LAB_0a470c: jnb r13.0xf,0x0a4714
0a4710  neg r13
0a4712  cpl r1
0a4714  LAB_0a4714: or r14,r14
0a4716  jmpr cc_EQ,0x0a473a
0a4718  mulu r12,r13
0a471a  divlu r14
0a471c  jmpr cc_V,0x0a473a
0a471e  mov r4,0xfe0e
0a4722  sub r14,0xfe0c
0a4726  cmp r14,0xfe0c
0a472a  jmpr cc_UGT,0x0a472e
0a472c  add r4,#0x1
0a472e  LAB_0a472e: jb r4.0xf,0x0a473a
0a4732  jnb r1.0xf,0x0a4738
0a4736  neg r4
0a4738  LAB_0a4738: rets
0a473a  LAB_0a473a: shr r1,#0xf
0a473c  add r1,#0x7fff
0a4740  mov r4,r1
0a4742  rets
*/
