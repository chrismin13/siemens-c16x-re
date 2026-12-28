// lib_div_s16_u16_rnd @ 0a449e  (72 bytes)

/* s16 a / u16 b (DIVU), rounded half away from zero; b=0 -> 0x7FFF/0x8000 */

ushort lib_div_s16_u16_rnd(ushort param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  if ((param_1 & 0x8000) != 0) {
    uVar2 = -param_1 / param_2;
    uVar1 = -param_1 % param_2;
    if (param_2 != 0) {
      if (param_2 - uVar1 <= uVar1) {
        uVar2 = uVar2 + 1;
      }
      return -uVar2;
    }
    return 0x8000;
  }
  uVar2 = param_1 / param_2;
  if (param_2 != 0) {
    if (param_2 - param_1 % param_2 <= param_1 % param_2) {
      uVar2 = uVar2 + 1;
    }
    return uVar2;
  }
  return 0x7fff;
}


/* ---- disassembly ----
0a449e  jnb r12.0xf,0x0a44c6
0a44a2  neg r12
0a44a4  mov 0xfe0e,r12
0a44a8  divu r13
0a44aa  jmpr cc_V,0x0a44c0
0a44ac  mov r4,0xfe0e
0a44b0  sub r13,0xfe0c
0a44b4  cmp r13,0xfe0c
0a44b8  jmpr cc_UGT,0x0a44bc
0a44ba  add r4,#0x1
0a44bc  LAB_0a44bc: neg r4
0a44be  rets
0a44c0  LAB_0a44c0: mov r4,#0x8000
0a44c4  rets
0a44c6  LAB_0a44c6: mov 0xfe0e,r12
0a44ca  divu r13
0a44cc  jmpr cc_V,0x0a44e0
0a44ce  mov r4,0xfe0e
0a44d2  sub r13,0xfe0c
0a44d6  cmp r13,0xfe0c
0a44da  jmpr cc_UGT,0x0a44de
0a44dc  add r4,#0x1
0a44de  LAB_0a44de: rets
0a44e0  LAB_0a44e0: mov r4,#0x7fff
0a44e4  rets
*/
