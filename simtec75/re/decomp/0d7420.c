// obd_m06_misf_cyl3 @ 0d7420  (118 bytes)

/* Test results mode $06, test A4 = misfires of cylinder 3. TID A0: last 200 revolutions (E0EA)
   against 70658 (3070), A1: last 1000 revolutions (E0F2) against E112. The limits shown are those
   for the whole engine */

char obd_m06_misf_cyl3(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  ushort uVar4;
  
  cVar3 = '\0';
  uVar4 = 0;
  do {
    sVar2 = uVar4 * 0xe;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0xa4;
    *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar2 + 0xa77aU & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar2 + 0xa77bU & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa77cU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa77eU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa780U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa782U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    uVar1 = param_1 + 8;
    *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa784U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    param_1 = param_1 + 9;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa786U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    cVar3 = cVar3 + '\t';
    uVar4 = uVar4 + 1;
  } while (uVar4 < 2);
  return cVar3;
}


/* ---- disassembly ----
0d7420  movb RL1,#0x0
0d7422  mov r13,#0x0
0d7424  LAB_0d7424: mov r14,#0xa77a
0d7428  mov r15,r13
0d742a  shl r15,#0x3
0d742c  sub r15,r13
0d742e  shl r15,#0x1
0d7430  add r14,r15
0d7432  movb RL2,#0xa4
0d7436  mov r15,r12
0d7438  add r12,#0x1
0d743a  movb [r15],RL2
0d743c  mov r15,r12
0d743e  add r12,#0x1
0d7440  movb [r15],[r14]
0d7442  movb RL3,[r14+#0x1]
0d7446  mov r15,r12
0d7448  add r12,#0x1
0d744a  movb [r15],RL3
0d744c  mov r15,[r14+#0x2]
0d7450  mov r3,r12
0d7452  add r12,#0x1
0d7454  movb [r3],[r15]
0d7456  mov r15,[r14+#0x4]
0d745a  mov r3,r12
0d745c  add r12,#0x1
0d745e  movb [r3],[r15]
0d7460  mov r15,[r14+#0x6]
0d7464  mov r3,r12
0d7466  add r12,#0x1
0d7468  movb [r3],[r15]
0d746a  mov r15,[r14+#0x8]
0d746e  mov r3,r12
0d7470  add r12,#0x1
0d7472  movb [r3],[r15]
0d7474  mov r15,[r14+#0xa]
0d7478  mov r3,r12
0d747a  add r12,#0x1
0d747c  movb [r3],[r15]
0d747e  mov r15,[r14+#0xc]
0d7482  mov r14,r12
0d7484  add r12,#0x1
0d7486  movb [r14],[r15]
0d7488  addb RL1,#0x9
0d748c  add r13,#0x1
0d748e  cmp r13,#0x2
0d7490  jmpr cc_C,0x0d7424
0d7492  movb RL4,RL1
0d7494  rets
*/
