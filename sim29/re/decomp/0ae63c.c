// obd_fault_status_clr @ 0ae63c  (72 bytes)

/* Clears single fault ID's RAM status bits (0..5,8..10) & test/fail counters (+2/+3) in 0x92316[id]
   without touching stored slot */

void obd_fault_status_clr(short param_1)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231c);
  *(undefined1 *)((uint3)(uVar1 + 3 & 0x3fff) + 0xf0000) = 0;
  *(undefined1 *)((uint3)(uVar1 + 2 & 0x3fff) + 0xf0000) = 0;
  *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfff0;
  *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xffef;
  *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfbff;
  *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xffdf;
  *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfeff;
  *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfdff;
  return;
}


/* ---- disassembly ----
0ae63c  mov r4,r12
0ae63e  shl r4,#0x2
0ae640  add r4,r12
0ae642  shl r4,#0x1
0ae644  mov r13,[r4+#0x631c]
0ae648  movb RL4,#0x0
0ae64a  movb [r13+#0x3],RL4
0ae64e  movb [r13+#0x2],RL4
0ae652  mov r4,[r13]
0ae654  and r4,#0xfff0
0ae658  mov [r13],r4
0ae65a  mov r4,[r13]
0ae65c  and r4,#0xffef
0ae660  mov [r13],r4
0ae662  mov r4,[r13]
0ae664  and r4,#0xfbff
0ae668  mov [r13],r4
0ae66a  mov r4,[r13]
0ae66c  and r4,#0xffdf
0ae670  mov [r13],r4
0ae672  mov r4,[r13]
0ae674  and r4,#0xfeff
0ae678  mov [r13],r4
0ae67a  mov r4,[r13]
0ae67c  and r4,#0xfdff
0ae680  mov [r13],r4
0ae682  rets
*/
