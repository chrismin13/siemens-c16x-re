// obd_m06_misf_cyl1 @ 0d7334  (118 bytes)

/* Test results mode $06, test A2 = misfires of cylinder 1. TID A0: last 200 revolutions (E0E8)
   against 70658 (3070), A1: last 1000 revolutions (E0F0) against E112. The limits shown are those
   for the whole engine */

char obd_m06_misf_cyl1(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  ushort uVar4;
  
  cVar3 = '\0';
  uVar4 = 0;
  do {
    sVar2 = uVar4 * 0xe;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0xa2;
    *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar2 + 0xa73eU & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar2 + 0xa73fU & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa740U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa742U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa744U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa746U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    uVar1 = param_1 + 8;
    *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa748U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    param_1 = param_1 + 9;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa74aU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    cVar3 = cVar3 + '\t';
    uVar4 = uVar4 + 1;
  } while (uVar4 < 2);
  return cVar3;
}


/* ---- disassembly ----
0d7334  movb RL1,#0x0
0d7336  mov r13,#0x0
0d7338  LAB_0d7338: mov r14,#0xa73e
0d733c  mov r15,r13
0d733e  shl r15,#0x3
0d7340  sub r15,r13
0d7342  shl r15,#0x1
0d7344  add r14,r15
0d7346  movb RL2,#0xa2
0d734a  mov r15,r12
0d734c  add r12,#0x1
0d734e  movb [r15],RL2
0d7350  mov r15,r12
0d7352  add r12,#0x1
0d7354  movb [r15],[r14]
0d7356  movb RL3,[r14+#0x1]
0d735a  mov r15,r12
0d735c  add r12,#0x1
0d735e  movb [r15],RL3
0d7360  mov r15,[r14+#0x2]
0d7364  mov r3,r12
0d7366  add r12,#0x1
0d7368  movb [r3],[r15]
0d736a  mov r15,[r14+#0x4]
0d736e  mov r3,r12
0d7370  add r12,#0x1
0d7372  movb [r3],[r15]
0d7374  mov r15,[r14+#0x6]
0d7378  mov r3,r12
0d737a  add r12,#0x1
0d737c  movb [r3],[r15]
0d737e  mov r15,[r14+#0x8]
0d7382  mov r3,r12
0d7384  add r12,#0x1
0d7386  movb [r3],[r15]
0d7388  mov r15,[r14+#0xa]
0d738c  mov r3,r12
0d738e  add r12,#0x1
0d7390  movb [r3],[r15]
0d7392  mov r15,[r14+#0xc]
0d7396  mov r14,r12
0d7398  add r12,#0x1
0d739a  movb [r14],[r15]
0d739c  addb RL1,#0x9
0d73a0  add r13,#0x1
0d73a2  cmp r13,#0x2
0d73a4  jmpr cc_C,0x0d7338
0d73a6  movb RL4,RL1
0d73a8  rets
*/
