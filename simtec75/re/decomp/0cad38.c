// misf_fifo_shift_u16 @ 0cad38  (14 bytes)

/* shifts 8-word segment-period FIFO 0xE3AC[8] left and appends newest T_corr at 0xE3BA */

void misf_fifo_shift_u16(ushort param_1,short param_2,undefined2 param_3)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = param_1;
  do {
    param_1 = param_1 + 2;
    uVar1 = uVar2 & 0x3fff;
    uVar2 = uVar2 + 2;
    *(undefined2 *)((uint3)uVar1 + 0x70000) = *(undefined2 *)((uint3)(param_1 & 0x3fff) + 0x70000);
    param_2 = param_2 + -1;
  } while (param_2 != 0);
  *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = param_3;
  return;
}


/* ---- disassembly ----
0cad38  mov r2,r12
0cad3a  LAB_0cad3a: add r2,#0x2
0cad3c  mov [r12+],[r2]
0cad3e  sub r13,#0x1
0cad40  jmpr cc_NE,0x0cad3a
0cad42  mov [r12],r14
0cad44  ret
*/
