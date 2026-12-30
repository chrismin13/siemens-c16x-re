// lib_memcpy_near @ 0df442  (36 bytes)

/* Tasking C166 runtime memcpy(near dst R12, near src R13, u16 n R14) -> dst R4 */

ushort lib_memcpy_near(ushort param_1,ushort param_2,short param_3)

{
  ushort uVar1;
  
  uVar1 = param_1;
  for (; param_3 != 0; param_3 = param_3 + -1) {
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000);
    param_2 = param_2 + 1;
    uVar1 = uVar1 + 1;
  }
  return param_1;
}


/* ---- disassembly ----
0df442  mov r15,r12
0df444  mov r4,r14
0df446  sub r14,#0x1
0df448  cmp r4,#0x0
0df44a  jmpr cc_EQ,0x0df462
0df44c  LAB_0df44c: mov r4,r13
0df44e  mov r5,r15
0df450  add r15,#0x1
0df452  movb [r5],[r4]
0df454  mov r4,r13
0df456  add r4,#0x1
0df458  mov r13,r4
0df45a  mov r4,r14
0df45c  sub r14,#0x1
0df45e  cmp r4,#0x0
0df460  jmpr cc_NE,0x0df44c
0df462  LAB_0df462: mov r4,r12
0df464  rets
*/
