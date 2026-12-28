// lib_blend_u8_q5 @ 0a4bba  (64 bytes)

/* u8 b + (u8 a - b) * s8 c / 32 toward zero, clamp 0..255 (c=32 -> a) */

short lib_blend_u8_q5(ushort param_1,ushort param_2,char param_3)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  
  param_2 = param_2 & 0xff;
  sVar1 = (param_1 & 0xff) - param_2;
  if (!(bool)(((byte)((ushort)sVar1 >> 8) & 0x80 ^ param_3 >> 7 & 0x80U) >> 7)) {
    sVar1 = ((ushort)(sVar1 * param_3) >> 5) + param_2;
    cVar3 = (char)((ushort)sVar1 >> 8);
    if (cVar3 != '\0') {
      return CONCAT11(cVar3,0xff);
    }
    return sVar1;
  }
  uVar2 = sVar1 * -(short)param_3;
  sVar1 = param_2 - (uVar2 >> 5);
  if (sVar1 < 0) {
    return (uVar2 >> 0xd) << 8;
  }
  return sVar1;
}


/* ---- disassembly ----
0a4bba  mov r4,r12
0a4bbc  movbz r12,RL4
0a4bbe  mov r4,r13
0a4bc0  movbz r13,RL4
0a4bc2  mov r4,r14
0a4bc4  movbs r14,RL4
0a4bc6  sub r12,r13
0a4bc8  bcmp r12.0xf,r14.0xf
0a4bcc  jmpr cc_N,0x0a4be4
0a4bce  mul r12,r14
0a4bd0  mov r4,0xfe0e
0a4bd4  shr r4,#0x5
0a4bd6  add r4,r13
0a4bd8  orb RH4,RH4
0a4bda  jmpr cc_NE,0x0a4bde
0a4bdc  rets
0a4bde  LAB_0a4bde: movb RL4,#0xff
0a4be2  rets
0a4be4  LAB_0a4be4: neg r14
0a4be6  mul r12,r14
0a4be8  mov r4,0xfe0e
0a4bec  shr r4,#0x5
0a4bee  sub r13,r4
0a4bf0  jmpr cc_N,0x0a4bf6
0a4bf2  mov r4,r13
0a4bf4  rets
0a4bf6  LAB_0a4bf6: movb RL4,#0x0
0a4bf8  rets
*/
