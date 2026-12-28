// obd_m06_misf_cyl2 @ 0d73aa  (118 bytes)

/* Test results mode $06, test A3 = misfires of cylinder 2. TID A0: last 200 revolutions (E0EE)
   against 70658 (3070), A1: last 1000 revolutions (E0F6) against E112. The limits shown are those
   for the whole engine */

char obd_m06_misf_cyl2(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  ushort uVar4;
  
  cVar3 = '\0';
  uVar4 = 0;
  do {
    sVar2 = uVar4 * 0xe;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0xa3;
    *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar2 + 0xa75cU & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar2 + 0xa75dU & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa75eU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa760U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa762U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa764U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    uVar1 = param_1 + 8;
    *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa766U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    param_1 = param_1 + 9;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa768U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    cVar3 = cVar3 + '\t';
    uVar4 = uVar4 + 1;
  } while (uVar4 < 2);
  return cVar3;
}


/* ---- disassembly ----
0d73aa  movb RL1,#0x0
0d73ac  mov r13,#0x0
0d73ae  LAB_0d73ae: mov r14,#0xa75c
0d73b2  mov r15,r13
0d73b4  shl r15,#0x3
0d73b6  sub r15,r13
0d73b8  shl r15,#0x1
0d73ba  add r14,r15
0d73bc  movb RL2,#0xa3
0d73c0  mov r15,r12
0d73c2  add r12,#0x1
0d73c4  movb [r15],RL2
0d73c6  mov r15,r12
0d73c8  add r12,#0x1
0d73ca  movb [r15],[r14]
0d73cc  movb RL3,[r14+#0x1]
0d73d0  mov r15,r12
0d73d2  add r12,#0x1
0d73d4  movb [r15],RL3
0d73d6  mov r15,[r14+#0x2]
0d73da  mov r3,r12
0d73dc  add r12,#0x1
0d73de  movb [r3],[r15]
0d73e0  mov r15,[r14+#0x4]
0d73e4  mov r3,r12
0d73e6  add r12,#0x1
0d73e8  movb [r3],[r15]
0d73ea  mov r15,[r14+#0x6]
0d73ee  mov r3,r12
0d73f0  add r12,#0x1
0d73f2  movb [r3],[r15]
0d73f4  mov r15,[r14+#0x8]
0d73f8  mov r3,r12
0d73fa  add r12,#0x1
0d73fc  movb [r3],[r15]
0d73fe  mov r15,[r14+#0xa]
0d7402  mov r3,r12
0d7404  add r12,#0x1
0d7406  movb [r3],[r15]
0d7408  mov r15,[r14+#0xc]
0d740c  mov r14,r12
0d740e  add r12,#0x1
0d7410  movb [r14],[r15]
0d7412  addb RL1,#0x9
0d7416  add r13,#0x1
0d7418  cmp r13,#0x2
0d741a  jmpr cc_C,0x0d73ae
0d741c  movb RL4,RL1
0d741e  rets
*/
