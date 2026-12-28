// FUN_09907a @ 09907a  (18 bytes)

undefined4 FUN_09907a(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  if (param_2 < param_4 || param_2 == param_4 && param_1 < param_3) {
    return 0;
  }
  return CONCAT22((param_2 - param_4) - (ushort)(param_1 < param_3),param_1 - param_3);
}


/* ---- disassembly ----
09907a  sub r12,r14
09907c  subc r13,r15
09907e  jmpr cc_C,0x099086
099080  mov r4,r12
099082  mov r5,r13
099084  rets
099086  LAB_099086: mov r4,#0x0
099088  mov r5,r4
09908a  rets
*/
