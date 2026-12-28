// lib_muldiv_s16_u16_s16_rnd_sat @ 0a4550  (108 bytes)

/* round(s16 a * u16 b / s16 c) -> s16 saturated; c=0 -> 0x7FFF/0x8000 */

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
0a4550  or r14,r14
0a4552  jmpr cc_EQ,0x0a45b2
0a4554  bcmp r12.0xf,r14.0xf
0a4558  jmpr cc_N,0x0a4582
0a455a  jmpr cc_NC,0x0a4560
0a455c  neg r12
0a455e  neg r14
0a4560  LAB_0a4560: mulu r12,r13
0a4562  divlu r14
0a4564  jmpr cc_V,0x0a457c
0a4566  mov r4,0xfe0e
0a456a  sub r14,0xfe0c
0a456e  cmp r14,0xfe0c
0a4572  jmpr cc_UGT,0x0a4576
0a4574  add r4,#0x1
0a4576  LAB_0a4576: jb r4.0xf,0x0a457c
0a457a  rets
0a457c  LAB_0a457c: mov r4,#0x7fff
0a4580  rets
0a4582  LAB_0a4582: jnb r12.0xf,0x0a4588
0a4586  neg r12
0a4588  LAB_0a4588: jnb r14.0xf,0x0a458e
0a458c  neg r14
0a458e  LAB_0a458e: mulu r12,r13
0a4590  divlu r14
0a4592  jmpr cc_V,0x0a45ac
0a4594  mov r4,0xfe0e
0a4598  sub r14,0xfe0c
0a459c  cmp r14,0xfe0c
0a45a0  jmpr cc_UGT,0x0a45a4
0a45a2  add r4,#0x1
0a45a4  LAB_0a45a4: jb r4.0xf,0x0a45ac
0a45a8  neg r4
0a45aa  rets
0a45ac  LAB_0a45ac: mov r4,#0x8000
0a45b0  rets
0a45b2  LAB_0a45b2: or r13,r13
0a45b4  jmpr cc_EQ,0x0a457c
0a45b6  jb r12.0xf,0x0a45ac
0a45ba  jmpr cc_UC,0x0a457c
*/
