// lib_div_s16_u16_rnd_l @ 0a444a  (84 bytes)

/* s16 a / u16 b (DIVLU), rounded half away from zero, clamp s16; b=0 -> 0x7FFF/0x8000 */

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
0a444a  mov 0xfe0e,#0x0
0a444e  jb r12.0xf,0x0a4476
0a4452  mov 0xfe0c,r12
0a4456  divlu r13
0a4458  jmpr cc_V,0x0a4470
0a445a  mov r4,0xfe0e
0a445e  jb r4.0xf,0x0a4470
0a4462  sub r13,0xfe0c
0a4466  cmp r13,0xfe0c
0a446a  jmpr cc_UGT,0x0a446e
0a446c  add r4,#0x1
0a446e  LAB_0a446e: rets
0a4470  LAB_0a4470: mov r4,#0x7fff
0a4474  rets
0a4476  LAB_0a4476: neg r12
0a4478  mov 0xfe0c,r12
0a447c  divlu r13
0a447e  jmpr cc_V,0x0a4498
0a4480  mov r4,0xfe0e
0a4484  jb r4.0xf,0x0a4498
0a4488  sub r13,0xfe0c
0a448c  cmp r13,0xfe0c
0a4490  jmpr cc_UGT,0x0a4494
0a4492  add r4,#0x1
0a4494  LAB_0a4494: neg r4
0a4496  rets
0a4498  LAB_0a4498: mov r4,#0x8000
0a449c  rets
*/
