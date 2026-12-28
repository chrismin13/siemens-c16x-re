// FUN_09904a @ 09904a  (16 bytes)

short FUN_09904a(short param_1,short param_2)

{
  if (SBORROW2(param_1,param_2)) {
    return (param_1 - param_2 >> 0xf) + -0x8000;
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
09904a  mov r4,r12
09904c  sub r4,r13
09904e  jmpr cc_V,0x099052
099050  rets
099052  LAB_099052: ashr r4,#0xf
099054  add r4,#0x8000
099058  rets
*/
