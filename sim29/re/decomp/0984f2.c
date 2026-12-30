// lib_add3_sat_s16 @ 0984f2  (36 bytes)

/* s16 a + b + c, clamp 0x8000..0x7FFF */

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
0984f2  add r12,r13
0984f4  jmpr cc_V,0x0984fe
0984f6  add r12,r14
0984f8  jmpr cc_V,0x098506
0984fa  mov r4,r12
0984fc  rets
0984fe  LAB_0984fe: add r14,r12
098500  jmpr cc_NV,0x098506
098502  mov r4,r14
098504  rets
098506  LAB_098506: jb r12.0xf,0x098510
09850a  mov r4,#0x8000
09850e  rets
098510  LAB_098510: mov r4,#0x7fff
098514  rets
*/
