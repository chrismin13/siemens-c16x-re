// can2_hw_tx_queued @ 0e36a8  (146 bytes)

/* CAN2 queued transmit on msg obj [R12+2] with XP1IC masked: loads slot pointer into [obj+8],
   writes 8 bytes (+ optional ID) to MOx, sets MCR=0xE7FF, or queues pending buffer */

ushort can2_hw_tx_queued(short param_1)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = CC11IC;
  CC11IC = uVar3 & 0xffbf;
  uVar3 = *(ushort *)
           ((uint3)(*(short *)((uint3)(param_1 + 2U & 0x3fff) + 0xf0000) + 8U & 0x3fff) + 0xf0000);
  if (*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) == 0) {
    *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)(param_1 + 6U & 0x3fff) + 0xf0000);
    uVar3 = CC11IC;
    CC11IC = uVar3 | 0x40;
    uVar3 = *(ushort *)
             ((uint3)(*(short *)((uint3)(param_1 + 2U & 0x3fff) + 0xf0000) + 4U & 0x3fff) + 0xf0000)
    ;
    *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = 0xfaff;
    sVar1 = *(short *)((uint3)(param_1 + 6U & 0x3fff) + 0xf0000);
    can2_memcpy_thunk(uVar3 + 7,sVar1 + 3,8);
    if (*(char *)((uint3)(sVar1 + 2U & 0x3fff) + 0xf0000) == '\x01') {
      *(undefined2 *)((uint3)(uVar3 + 2 & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar1 + 0xcU & 0x3fff) + 0xf0000);
      *(undefined2 *)((uint3)(uVar3 + 4 & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar1 + 0xeU & 0x3fff) + 0xf0000);
    }
    uVar2 = 0xe7ff;
    *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = 0xe7ff;
  }
  else {
    while ((*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) != 0 &&
           (*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) !=
            *(short *)((uint3)(param_1 + 6U & 0x3fff) + 0xf0000)))) {
      uVar3 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
    }
    uVar2 = *(ushort *)((uint3)(param_1 + 6U & 0x3fff) + 0xf0000);
    *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = uVar2;
    uVar3 = CC11IC;
    CC11IC = uVar3 | 0x40;
  }
  return uVar2 & 0xff00;
}


/* ---- disassembly ----
0e36a8  mov [-r0],r9
0e36aa  mov [-r0],r8
0e36ac  mov [-r0],r7
0e36ae  mov [-r0],r6
0e36b0  mov r7,r12
0e36b2  extr #0x1
0e36b4  bclr 0xff8e.0x6
0e36b6  mov r6,r7
0e36b8  add r6,#0x2
0e36ba  mov r4,[r6]
0e36bc  mov r9,[r4+#0x8]
0e36c0  mov r4,[r9]
0e36c2  cmp r4,#0x0
0e36c4  jmpr cc_EQ,0x0e36e8
0e36c6  jmpr cc_UC,0x0e36d6
0e36c8  LAB_0e36c8: mov r4,[r7+#0x6]
0e36cc  mov r5,[r9]
0e36ce  cmp r5,r4
0e36d0  jmpr cc_EQ,0x0e36dc
0e36d2  mov r4,[r9]
0e36d4  mov r9,r4
0e36d6  LAB_0e36d6: mov r4,[r9]
0e36d8  cmp r4,#0x0
0e36da  jmpr cc_NE,0x0e36c8
0e36dc  LAB_0e36dc: mov r4,[r7+#0x6]
0e36e0  mov [r9],r4
0e36e2  extr #0x1
0e36e4  bset 0xff8e.0x6
0e36e6  jmpr cc_UC,0x0e372e
0e36e8  LAB_0e36e8: mov r1,r7
0e36ea  add r1,#0x6
0e36ec  mov r4,[r1]
0e36ee  mov [r9],r4
0e36f0  extr #0x1
0e36f2  bset 0xff8e.0x6
0e36f4  mov r4,[r6]
0e36f6  mov r8,[r4+#0x4]
0e36fa  mov r4,#0xfaff
0e36fe  mov [r8],r4
0e3700  mov r9,[r1]
0e3702  mov r12,r8
0e3704  add r12,#0x7
0e3706  mov r13,r9
0e3708  add r13,#0x3
0e370a  mov r14,#0x8
0e370c  calls 0x0e3afc
0e3710  movb RL4,[r9+#0x2]
0e3714  cmpb RL4,#0x1
0e3716  jmpr cc_NE,0x0e3728
0e3718  mov r4,[r9+#0xc]
0e371c  mov [r8+#0x2],r4
0e3720  mov r4,[r9+#0xe]
0e3724  mov [r8+#0x4],r4
0e3728  LAB_0e3728: mov r4,#0xe7ff
0e372c  mov [r8],r4
0e372e  LAB_0e372e: movb RL4,#0x0
0e3730  mov r6,[r0+]
0e3732  mov r7,[r0+]
0e3734  mov r8,[r0+]
0e3736  mov r9,[r0+]
0e3738  rets
*/
