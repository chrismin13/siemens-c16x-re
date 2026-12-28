// lib_mul_s8_u16_shr8_sat @ 0a4854  (48 bytes)

/* s8 a * u16 b >> 8 toward zero -> s8 saturated */

char lib_mul_s8_u16_shr8_sat(char param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = (ushort)param_1;
  if ((uVar1 & 0x80) != 0) {
    if (((uint)-uVar1 * (uint)param_2 < 0x10000) && (-1 < DAT_00fe0f)) {
      return -DAT_00fe0f;
    }
    return -0x80;
  }
  if (((uint)uVar1 * (uint)param_2 < 0x10000) && (-1 < DAT_00fe0f)) {
    return DAT_00fe0f;
  }
  return '\x7f';
}


/* ---- disassembly ----
0a4854  mov r4,r12
0a4856  movbs r12,RL4
0a4858  jnb r12.0x7,0x0a4872
0a485c  neg r12
0a485e  mulu r12,r13
0a4860  movb RL4,0xfe0f
0a4864  jmpr cc_V,0x0a486c
0a4866  jmpr cc_N,0x0a486c
0a4868  negb RL4
0a486a  rets
0a486c  LAB_0a486c: movb RL4,#0x80
0a4870  rets
0a4872  LAB_0a4872: mulu r12,r13
0a4874  movb RL4,0xfe0f
0a4878  jmpr cc_V,0x0a487e
0a487a  jmpr cc_N,0x0a487e
0a487c  rets
0a487e  LAB_0a487e: movb RL4,#0x7f
0a4882  rets
*/
