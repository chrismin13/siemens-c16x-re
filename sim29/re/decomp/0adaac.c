// diag_io_ctrl_boot_init @ 0adaac  (88 bytes)

/* Boot init: clears actuator control/test flags (0xFD32.12/13, 0xFD34.6..8) and resets all 0x92030
   channel override words & active bits */

void diag_io_ctrl_boot_init(void)

{
  ushort uVar1;
  byte bVar2;
  
  diag_io_seq_flag_clr();
  diag_io_ctrl_flag_clr();
  uVar1 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar1 | 0x40;
  uVar1 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar1 & 0xff7f;
  uVar1 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar1 & 0xfeff;
  for (bVar2 = 0; bVar2 < DAT_00f3e9; bVar2 = bVar2 + 1) {
    uVar1 = (ushort)bVar2 * 0x18;
    if (*(short *)((uint3)(uVar1 + 0x6038 & 0x3fff) + 0xf0000) == 0) {
      *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) = 0;
    }
    else {
      *(undefined2 *)
       ((uint3)(*(ushort *)((uint3)(uVar1 + 0x6038 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000);
    }
    *(ushort *)((uint3)(*(ushort *)((uint3)uVar1 + 0x9203c) & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(*(ushort *)((uint3)uVar1 + 0x9203c) & 0x3fff) + 0xf0000) & 0xff7f;
  }
  return;
}


/* ---- disassembly ----
0adaac  mov [-r0],r7
0adaae  mov [-r0],r6
0adab0  calls 0x0ad4ba
0adab4  calls 0x0ad382
0adab8  bset 0xfd34.0x6
0adaba  bclr 0xfd34.0x7
0adabc  bclr 0xfd34.0x8
0adabe  movb RL6,#0x0
0adac0  jmpr cc_UC,0x0adaf8
0adac2  LAB_0adac2: mov r7,#0x6038
0adac6  movbz r4,RL6
0adac8  mov r1,r4
0adaca  shl r1,#0x2
0adacc  sub r1,r4
0adace  shl r1,#0x3
0adad0  add r7,r1
0adad2  mov r4,[r7]
0adad4  cmp r4,#0x0
0adad6  jmpr cc_NE,0x0adae2
0adad8  mov r4,#0x0
0adada  mov r5,[r1+#0x6036]
0adade  mov [r5],r4
0adae0  jmpr cc_UC,0x0adaea
0adae2  LAB_0adae2: mov r4,[r1+#0x6036]
0adae6  mov r5,[r7]
0adae8  mov [r5],[r4]
0adaea  LAB_0adaea: mov r4,[r1+#0x603c]
0adaee  mov r5,[r4]
0adaf0  and r5,#0xff7f
0adaf4  mov [r4],r5
0adaf6  addb RL6,#0x1
0adaf8  LAB_0adaf8: cmpb RL6,0xf3e9
0adafc  jmpr cc_C,0x0adac2
0adafe  mov r6,[r0+]
0adb00  mov r7,[r0+]
0adb02  rets
*/
