// obd_m06_misf_all @ 0d72be  (118 bytes)

/* Test results mode $06, test A1 = misfires of all cylinders. TID A0: last 200 revolutions (E0F8)
   against 70658 (3070), A1 its highest value this drive (E10A), A2: last 1000 revolutions (E0FA)
   against E112 (70), A3 its highest value this drive (E10C) */

char obd_m06_misf_all(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  ushort uVar4;
  
  cVar3 = '\0';
  uVar4 = 0;
  do {
    sVar2 = uVar4 * 0xe;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0xa1;
    *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)((short)&m_ve_slp_ex144_b1a1 + sVar2 & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar2 + 0xa705U & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa706U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa708U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa70aU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa70cU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    uVar1 = param_1 + 8;
    *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa70eU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    param_1 = param_1 + 9;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(sVar2 + 0xa710U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    cVar3 = cVar3 + '\t';
    uVar4 = uVar4 + 1;
  } while (uVar4 < 4);
  return cVar3;
}


/* ---- disassembly ----
0d72be  movb RL1,#0x0
0d72c0  mov r13,#0x0
0d72c2  LAB_0d72c2: mov r14,#0xa704
0d72c6  mov r15,r13
0d72c8  shl r15,#0x3
0d72ca  sub r15,r13
0d72cc  shl r15,#0x1
0d72ce  add r14,r15
0d72d0  movb RL2,#0xa1
0d72d4  mov r15,r12
0d72d6  add r12,#0x1
0d72d8  movb [r15],RL2
0d72da  mov r15,r12
0d72dc  add r12,#0x1
0d72de  movb [r15],[r14]
0d72e0  movb RL3,[r14+#0x1]
0d72e4  mov r15,r12
0d72e6  add r12,#0x1
0d72e8  movb [r15],RL3
0d72ea  mov r15,[r14+#0x2]
0d72ee  mov r3,r12
0d72f0  add r12,#0x1
0d72f2  movb [r3],[r15]
0d72f4  mov r15,[r14+#0x4]
0d72f8  mov r3,r12
0d72fa  add r12,#0x1
0d72fc  movb [r3],[r15]
0d72fe  mov r15,[r14+#0x6]
0d7302  mov r3,r12
0d7304  add r12,#0x1
0d7306  movb [r3],[r15]
0d7308  mov r15,[r14+#0x8]
0d730c  mov r3,r12
0d730e  add r12,#0x1
0d7310  movb [r3],[r15]
0d7312  mov r15,[r14+#0xa]
0d7316  mov r3,r12
0d7318  add r12,#0x1
0d731a  movb [r3],[r15]
0d731c  mov r15,[r14+#0xc]
0d7320  mov r14,r12
0d7322  add r12,#0x1
0d7324  movb [r14],[r15]
0d7326  addb RL1,#0x9
0d732a  add r13,#0x1
0d732c  cmp r13,#0x4
0d732e  jmpr cc_C,0x0d72c2
0d7330  movb RL4,RL1
0d7332  rets
*/
