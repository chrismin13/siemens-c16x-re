// obd_m06_mid21_catalyst @ 0d6fbc  (164 bytes)

/* WARNING: Removing unreachable block (ram,0x0d705a) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Test results mode $06, test 21 = catalytic converter (P0420). TID 90: value F5D6 against 7011b
   (58). Zero until the check has finished (E1DE.6) */

undefined1 obd_m06_mid21_catalyst(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0x21;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = DAT_0926d4;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = DAT_0926d5;
  if ((DAT_00e1de & 0x40) == 0) {
    *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(_DAT_0926d6 & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(DAT_0926d8 & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(_DAT_0926da & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(DAT_0926dc & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(DAT_0926de & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(DAT_0926e0 & 0x3fff) + 0x70000);
  }
  else {
    *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) = 0;
  }
  return 9;
}


/* ---- disassembly ----
0d6fbc  movb RL1,#0x0
0d6fbe  mov r13,#0x0
0d6fc0  LAB_0d6fc0: movb RL2,#0x21
0d6fc4  mov r14,r12
0d6fc6  add r12,#0x1
0d6fc8  movb [r14],RL2
0d6fca  mov r14,r13
0d6fcc  shl r14,#0x3
0d6fce  sub r14,r13
0d6fd0  shl r14,#0x1
0d6fd2  movb RL3,[r14+#0xa6d4]
0d6fd6  mov r15,r12
0d6fd8  add r12,#0x1
0d6fda  movb [r15],RL3
0d6fdc  movb RL3,[r14+#0xa6d5]
0d6fe0  mov r15,r12
0d6fe2  add r12,#0x1
0d6fe4  movb [r15],RL3
0d6fe6  mov r15,0xe1de
0d6fea  jb r15.0x6,0x0d702c
0d6fee  mov r3,[r14+#0xa6d6]
0d6ff2  mov r4,r12
0d6ff4  add r12,#0x1
0d6ff6  movb [r4],[r3]
0d6ff8  mov r15,[r14+#0xa6d8]
0d6ffc  mov r3,r12
0d6ffe  add r12,#0x1
0d7000  movb [r3],[r15]
0d7002  mov r15,[r14+#0xa6da]
0d7006  mov r3,r12
0d7008  add r12,#0x1
0d700a  movb [r3],[r15]
0d700c  mov r15,[r14+#0xa6dc]
0d7010  mov r3,r12
0d7012  add r12,#0x1
0d7014  movb [r3],[r15]
0d7016  mov r15,[r14+#0xa6de]
0d701a  mov r3,r12
0d701c  add r12,#0x1
0d701e  movb [r3],[r15]
0d7020  mov r15,[r14+#0xa6e0]
0d7024  mov r14,r12
0d7026  add r12,#0x1
0d7028  movb [r14],[r15]
0d702a  jmpr cc_UC,0x0d7052
0d702c  LAB_0d702c: movb RL2,#0x0
0d702e  mov r14,r12
0d7030  add r12,#0x1
0d7032  movb [r14],RL2
0d7034  mov r14,r12
0d7036  add r12,#0x1
0d7038  movb [r14],RL2
0d703a  mov r14,r12
0d703c  add r12,#0x1
0d703e  movb [r14],RL2
0d7040  mov r14,r12
0d7042  add r12,#0x1
0d7044  movb [r14],RL2
0d7046  mov r14,r12
0d7048  add r12,#0x1
0d704a  movb [r14],RL2
0d704c  mov r14,r12
0d704e  add r12,#0x1
0d7050  movb [r14],RL2
0d7052  LAB_0d7052: addb RL1,#0x9
0d7056  add r13,#0x1
0d7058  cmp r13,#0x1
0d705a  jmpr cc_C,0x0d6fc0
0d705c  movb RL4,RL1
0d705e  rets
*/
