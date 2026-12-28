// obd_m06_misf_cyl4 @ 0d7496  (118 bytes)

/* Test results mode $06, test A5 = misfires of cylinder 4. TID A0: last 200 revolutions (E0EC)
   against 70658 (3070), A1: last 1000 revolutions (E0F4) against E112. The limits shown are those
   for the whole engine */

char obd_m06_misf_cyl4(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  ushort uVar4;
  
  cVar3 = '\0';
  uVar4 = 0;
  do {
    sVar2 = uVar4 * 0xe;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0xa5;
    *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar2 + 0xa798U & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar2 + 0xa799U & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa79aU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa79cU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa79eU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa7a0U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    uVar1 = param_1 + 8;
    *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa7a2U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    param_1 = param_1 + 9;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)((short)&m_ve_slp_ex107_b0a0 + sVar2 & 0x3fff) + 0x70000) &
                  0x3fff) + 0x70000);
    cVar3 = cVar3 + '\t';
    uVar4 = uVar4 + 1;
  } while (uVar4 < 2);
  return cVar3;
}


/* ---- disassembly ----
0d7496  movb RL1,#0x0
0d7498  mov r13,#0x0
0d749a  LAB_0d749a: mov r14,#0xa798
0d749e  mov r15,r13
0d74a0  shl r15,#0x3
0d74a2  sub r15,r13
0d74a4  shl r15,#0x1
0d74a6  add r14,r15
0d74a8  movb RL2,#0xa5
0d74ac  mov r15,r12
0d74ae  add r12,#0x1
0d74b0  movb [r15],RL2
0d74b2  mov r15,r12
0d74b4  add r12,#0x1
0d74b6  movb [r15],[r14]
0d74b8  movb RL3,[r14+#0x1]
0d74bc  mov r15,r12
0d74be  add r12,#0x1
0d74c0  movb [r15],RL3
0d74c2  mov r15,[r14+#0x2]
0d74c6  mov r3,r12
0d74c8  add r12,#0x1
0d74ca  movb [r3],[r15]
0d74cc  mov r15,[r14+#0x4]
0d74d0  mov r3,r12
0d74d2  add r12,#0x1
0d74d4  movb [r3],[r15]
0d74d6  mov r15,[r14+#0x6]
0d74da  mov r3,r12
0d74dc  add r12,#0x1
0d74de  movb [r3],[r15]
0d74e0  mov r15,[r14+#0x8]
0d74e4  mov r3,r12
0d74e6  add r12,#0x1
0d74e8  movb [r3],[r15]
0d74ea  mov r15,[r14+#0xa]
0d74ee  mov r3,r12
0d74f0  add r12,#0x1
0d74f2  movb [r3],[r15]
0d74f4  mov r15,[r14+#0xc]
0d74f8  mov r14,r12
0d74fa  add r12,#0x1
0d74fc  movb [r14],[r15]
0d74fe  addb RL1,#0x9
0d7502  add r13,#0x1
0d7504  cmp r13,#0x2
0d7506  jmpr cc_C,0x0d749a
0d7508  movb RL4,RL1
0d750a  rets
*/
