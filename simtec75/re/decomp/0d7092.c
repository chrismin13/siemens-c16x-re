// obd_m06_mid41_front_heater @ 0d7092  (214 bytes)

/* WARNING: Removing unreachable block (ram,0x0d7162) */
/* Test results mode $06, test 41 = heater of the front oxygen sensor (P0030). TID 98: heater
   resistance E382 in ohm, allowed 706c6 to 706c4 (9 to 125 ohm). Zero until the check has finished
   (E1DE.2) */

undefined1 obd_m06_mid41_front_heater(ushort param_1)

{
  undefined1 uVar1;
  
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0x41;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = DAT_0926e4;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = DAT_0926e5;
  if ((DAT_00e1de & 4) == 0) {
    uVar1 = *(undefined1 *)((uint3)(DAT_0926e6 & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = uVar1;
    uVar1 = *(undefined1 *)((uint3)(DAT_0926ea & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) = uVar1;
    uVar1 = *(undefined1 *)((uint3)(DAT_0926ee & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) = uVar1;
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
0d7092  movb RL1,#0x0
0d7094  mov r14,#0x0
0d7096  LAB_0d7096: movb RL2,#0x41
0d709a  mov r13,r12
0d709c  add r12,#0x1
0d709e  movb [r13],RL2
0d70a0  mov r15,r14
0d70a2  shl r15,#0x3
0d70a4  sub r15,r14
0d70a6  shl r15,#0x1
0d70a8  movb RL3,[r15+#0xa6e4]
0d70ac  mov r13,r12
0d70ae  add r12,#0x1
0d70b0  movb [r13],RL3
0d70b2  movb RL3,[r15+#0xa6e5]
0d70b6  mov r13,r12
0d70b8  add r12,#0x1
0d70ba  movb [r13],RL3
0d70bc  mov r13,0xe1de
0d70c0  jb r13.0x2,0x0d7134
0d70c4  mov r3,[r15+#0xa6e6]
0d70c8  movb RL3,[r3]
0d70ca  movbz r13,RL3
0d70cc  shl r13,#0x8
0d70ce  mov r3,[r15+#0xa6e8]
0d70d2  movb RL3,[r3]
0d70d4  movbz r3,RL3
0d70d6  or r13,r3
0d70d8  movb RL3,#0x0
0d70da  mov r4,r12
0d70dc  add r12,#0x1
0d70de  movb [r4],RL3
0d70e0  shr r13,#0x8
0d70e2  mov r4,r13
0d70e4  mov r13,r12
0d70e6  add r12,#0x1
0d70e8  movb [r13],RL4
0d70ea  mov r4,[r15+#0xa6ea]
0d70ee  movb RL4,[r4]
0d70f0  movbz r13,RL4
0d70f2  shl r13,#0x8
0d70f4  mov r4,[r15+#0xa6ec]
0d70f8  movb RL4,[r4]
0d70fa  movbz r4,RL4
0d70fc  or r13,r4
0d70fe  mov r4,r12
0d7100  add r12,#0x1
0d7102  movb [r4],RL3
0d7104  shr r13,#0x8
0d7106  mov r4,r13
0d7108  mov r13,r12
0d710a  add r12,#0x1
0d710c  movb [r13],RL4
0d710e  mov r4,[r15+#0xa6ee]
0d7112  movb RL4,[r4]
0d7114  movbz r13,RL4
0d7116  shl r13,#0x8
0d7118  mov r4,[r15+#0xa6f0]
0d711c  movb RL4,[r4]
0d711e  movbz r15,RL4
0d7120  or r13,r15
0d7122  mov r15,r12
0d7124  add r12,#0x1
0d7126  movb [r15],RL3
0d7128  shr r13,#0x8
0d712a  mov r4,r13
0d712c  mov r13,r12
0d712e  add r12,#0x1
0d7130  movb [r13],RL4
0d7132  jmpr cc_UC,0x0d715a
0d7134  LAB_0d7134: movb RL2,#0x0
0d7136  mov r13,r12
0d7138  add r12,#0x1
0d713a  movb [r13],RL2
0d713c  mov r13,r12
0d713e  add r12,#0x1
0d7140  movb [r13],RL2
0d7142  mov r13,r12
0d7144  add r12,#0x1
0d7146  movb [r13],RL2
0d7148  mov r13,r12
0d714a  add r12,#0x1
0d714c  movb [r13],RL2
0d714e  mov r13,r12
0d7150  add r12,#0x1
0d7152  movb [r13],RL2
0d7154  mov r13,r12
0d7156  add r12,#0x1
0d7158  movb [r13],RL2
0d715a  LAB_0d715a: addb RL1,#0x9
0d715e  add r14,#0x1
0d7160  cmp r14,#0x1
0d7162  jmpr cc_C,0x0d7096
0d7164  movb RL4,RL1
0d7166  rets
*/
