// lib_div_s32_u16_rnd_u16 @ 098860  (46 bytes)

/* round(s32 (R13:R12) / u16 R14) -> u16 saturated [0..0xFFFF] (<0 -> 0) */

short lib_div_s32_u16_rnd_u16(undefined2 param_1,ushort param_2,ushort param_3)

{
  bool bVar1;
  uint uVar2;
  ushort uVar3;
  short sVar4;
  
  if ((param_2 & 0x8000) != 0) {
    return 0;
  }
  uVar2 = CONCAT22(param_2,param_1) / (uint)param_3;
  sVar4 = (short)uVar2;
  uVar3 = (ushort)(CONCAT22(param_2,param_1) % (uint)param_3);
  if ((param_3 != 0 && uVar2 < 0x10000) &&
     ((uVar3 < param_3 - uVar3 || (bVar1 = sVar4 != -1, sVar4 = sVar4 + 1, bVar1)))) {
    return sVar4;
  }
  return -1;
}


/* ---- disassembly ----
098860  jb r13.0xf,0x09888a
098864  mov 0xfe0c,r13
098868  mov 0xfe0e,r12
09886c  divlu r14
09886e  jmpr cc_V,0x098884
098870  mov r4,0xfe0e
098874  sub r14,0xfe0c
098878  cmp r14,0xfe0c
09887c  jmpr cc_UGT,0x098882
09887e  add r4,#0x1
098880  jmpr cc_C,0x098884
098882  LAB_098882: rets
098884  LAB_098884: mov r4,#0xffff
098888  rets
09888a  LAB_09888a: mov r4,#0x0
09888c  rets
*/
