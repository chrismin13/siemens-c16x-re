// obd_m09_calid @ 0d7586  (66 bytes)

/* GAP fn (mode $09 InfoType 04): CALID, 8 bytes program id 0x9004E + 8 bytes cal 0x70000, length 19
    */

void obd_m09_calid(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 4;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = 1;
  uVar3 = 0;
  uVar1 = param_1 + 2;
  do {
    uVar2 = uVar1 + 1;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = *(undefined1 *)((uint3)uVar3 + 0x9004e);
    uVar3 = uVar3 + 1;
    uVar1 = uVar2;
  } while (uVar3 < 8);
  uVar3 = 0;
  do {
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000);
    uVar3 = uVar3 + 1;
    uVar2 = uVar2 + 1;
  } while (uVar3 < 8);
  v_diag_len = 0x13;
  return;
}


/* ---- disassembly ----
0d7586  movb RL1,#0x4
0d7588  mov r13,r12
0d758a  add r12,#0x1
0d758c  movb [r13],RL1
0d758e  movb RL2,#0x1
0d7590  mov r13,r12
0d7592  add r12,#0x1
0d7594  movb [r13],RL2
0d7596  mov r13,#0x0
0d7598  LAB_0d7598: movb RL1,[r13+#0x804e]
0d759c  mov r14,r12
0d759e  add r12,#0x1
0d75a0  movb [r14],RL1
0d75a2  add r13,#0x1
0d75a4  cmp r13,#0x8
0d75a8  jmpr cc_C,0x0d7598
0d75aa  mov r13,#0x0
0d75ac  LAB_0d75ac: movb RL1,[r13+#0x0]
0d75b0  mov r14,r12
0d75b2  add r12,#0x1
0d75b4  movb [r14],RL1
0d75b6  add r13,#0x1
0d75b8  cmp r13,#0x8
0d75bc  jmpr cc_C,0x0d75ac
0d75be  mov r12,#0x13
0d75c2  mov 0xf428,r12
0d75c6  rets
*/
