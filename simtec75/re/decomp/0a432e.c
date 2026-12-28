// lib_add3_sat_s16 @ 0a432e  (36 bytes)

/* s16 a + b + c, clamp 0x8000..0x7FFF (intermediate overflow tolerated) */

ushort lib_add3_sat_s16(short param_1,short param_2,short param_3)

{
  bool bVar1;
  ushort uVar2;
  
  uVar2 = param_1 + param_2;
  if (SCARRY2(param_1,param_2)) {
    if (SCARRY2(param_3,uVar2)) {
      return param_3 + uVar2;
    }
  }
  else {
    bVar1 = SCARRY2(uVar2,param_3);
    uVar2 = uVar2 + param_3;
    if (!bVar1) {
      return uVar2;
    }
  }
  if ((uVar2 & 0x8000) == 0) {
    return 0x8000;
  }
  return 0x7fff;
}


/* ---- disassembly ----
0a432e  add r12,r13
0a4330  jmpr cc_V,0x0a433a
0a4332  add r12,r14
0a4334  jmpr cc_V,0x0a4342
0a4336  mov r4,r12
0a4338  rets
0a433a  LAB_0a433a: add r14,r12
0a433c  jmpr cc_NV,0x0a4342
0a433e  mov r4,r14
0a4340  rets
0a4342  LAB_0a4342: jb r12.0xf,0x0a434c
0a4346  mov r4,#0x8000
0a434a  rets
0a434c  LAB_0a434c: mov r4,#0x7fff
0a4350  rets
*/
