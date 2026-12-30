// lib_div_s32_s16_rnd_sat @ 098726  (74 bytes)

/* s32 (R13:R12) / s16 R14, rounded half away from zero, clamp s16 */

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
098726  mov 0xfe0c,r13
09872a  mov 0xfe0e,r12
09872e  divl r14
098730  jmpr cc_V,0x09875e
098732  mov r4,0xfe0e
098736  mov r5,0xfe0c
09873a  jmpr cc_NN,0x09873e
09873c  neg r5
09873e  LAB_09873e: mov r12,r14
098740  jmpr cc_NN,0x098744
098742  neg r12
098744  LAB_098744: sub r12,r5
098746  cmp r12,r5
098748  jmpr cc_ULE,0x09874c
09874a  rets
09874c  LAB_09874c: bcmp r13.0xf,r14.0xf
098750  jmpr cc_NN,0x098758
098752  sub r4,#0x1
098754  jmpr cc_V,0x09876a
098756  rets
098758  LAB_098758: add r4,#0x1
09875a  jmpr cc_V,0x098764
09875c  rets
09875e  LAB_09875e: bcmp r13.0xf,r14.0xf
098762  jmpr cc_N,0x09876a
098764  LAB_098764: mov r4,#0x7fff
098768  rets
09876a  LAB_09876a: mov r4,#0x8000
09876e  rets
*/
