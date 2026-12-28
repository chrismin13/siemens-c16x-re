// can2_msgobj_write @ 09bcda  (44 bytes)

/* Copies 8 bytes into a CAN2 message object (bytes +7 to +14, control word marked busy meanwhile)
   and starts sending with control word 0xE7FF (09bcda) */

undefined1 can2_msgobj_write(short param_1)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)
           ((uint3)(*(short *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) + 4U & 0x3fff) + 0x70000);
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0xfaff;
  can2_memcpy_thunk(uVar1 + 7,param_1 + 5,8);
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0xe7ff;
  return 0;
}


/* ---- disassembly ----
09bcda  mov r14,[r12+#0x2]
09bcde  mov r13,[r14+#0x4]
09bce2  mov r14,#0xfaff
09bce6  mov [r13],r14
09bce8  mov [-r0],r13
09bcea  mov r15,r12
09bcec  mov r12,[r0]
09bcee  add r12,#0x7
09bcf0  mov r13,r15
09bcf2  add r13,#0x5
09bcf4  mov r14,#0x8
09bcf6  calls 0x09bf64
09bcfa  mov r13,[r0+]
09bcfc  mov r12,#0xe7ff
09bd00  mov [r13],r12
09bd02  movb RL4,#0x0
09bd04  rets
*/
