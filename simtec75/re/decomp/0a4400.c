// lib_div_s32_s16_rnd_sat @ 0a4400  (74 bytes)

/* s32 (R13:R12) / s16 R14, rounded half away from zero, clamp to s16 */

short lib_div_s32_s16_rnd_sat(undefined2 param_1,undefined2 param_2,short param_3)

{
  short sVar1;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  int iVar2;
  
  iVar2 = CONCAT22(param_2,param_1) / (int)param_3;
  sVar1 = (short)iVar2;
  uVar5 = (ushort)(CONCAT22(param_2,param_1) % (int)param_3);
  bVar3 = (byte)((ushort)param_2 >> 8);
  bVar4 = (byte)((ushort)param_3 >> 8);
  if (param_3 == 0 || iVar2 != sVar1) {
    if (!(bool)((bVar3 ^ bVar4) >> 7)) {
      return 0x7fff;
    }
  }
  else {
    if ((short)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    if (param_3 < 0) {
      param_3 = -param_3;
    }
    if (uVar5 < param_3 - uVar5) {
      return sVar1;
    }
    if (!(bool)((bVar3 ^ bVar4) >> 7)) {
      if (SCARRY2(sVar1,1)) {
        return 0x7fff;
      }
      return sVar1 + 1;
    }
    if (!SBORROW2(sVar1,1)) {
      return sVar1 + -1;
    }
  }
  return -0x8000;
}


/* ---- disassembly ----
0a4400  mov 0xfe0c,r13
0a4404  mov 0xfe0e,r12
0a4408  divl r14
0a440a  jmpr cc_V,0x0a4438
0a440c  mov r4,0xfe0e
0a4410  mov r5,0xfe0c
0a4414  jmpr cc_NN,0x0a4418
0a4416  neg r5
0a4418  LAB_0a4418: mov r12,r14
0a441a  jmpr cc_NN,0x0a441e
0a441c  neg r12
0a441e  LAB_0a441e: sub r12,r5
0a4420  cmp r12,r5
0a4422  jmpr cc_ULE,0x0a4426
0a4424  rets
0a4426  LAB_0a4426: bcmp r13.0xf,r14.0xf
0a442a  jmpr cc_NN,0x0a4432
0a442c  sub r4,#0x1
0a442e  jmpr cc_V,0x0a4444
0a4430  rets
0a4432  LAB_0a4432: add r4,#0x1
0a4434  jmpr cc_V,0x0a443e
0a4436  rets
0a4438  LAB_0a4438: bcmp r13.0xf,r14.0xf
0a443c  jmpr cc_N,0x0a4444
0a443e  LAB_0a443e: mov r4,#0x7fff
0a4442  rets
0a4444  LAB_0a4444: mov r4,#0x8000
0a4448  rets
*/
