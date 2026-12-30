// lib_hyst_u16 @ 0e697e  (30 bytes)

/* Unsigned 16-bit hysteresis comparator: R12=val, R13=hi_thresh, R14=lo_thresh, R15=prev_state ->
   returns new bool in R4 and PSW.C */

undefined2 lib_hyst_u16(ushort param_1,ushort param_2,ushort param_3,undefined2 param_4)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  if ((char)param_4 == '\0') {
    if (param_2 < param_1) {
      param_4 = 1;
    }
  }
  else if (param_1 <= param_3) {
    param_4 = 0;
  }
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  return param_4;
}


/* ---- disassembly ----
0e697e  mov r4,r15
0e6980  cmpb RL4,#0x0
0e6982  jmpr cc_EQ,0x0e698c
0e6984  cmp r12,r14
0e6986  jmpr cc_UGT,0x0e6992
0e6988  mov r15,#0x0
0e698a  jmpr cc_UC,0x0e6992
0e698c  LAB_0e698c: cmp r12,r13
0e698e  jmpr cc_ULE,0x0e6992
0e6990  mov r15,#0x1
0e6992  LAB_0e6992: mov r4,r15
0e6994  cmpb RL4,#0x0
0e6996  bmovn 0xff10.0x6,0xff10.0x3
0e699a  rets
*/
