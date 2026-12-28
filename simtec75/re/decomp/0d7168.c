// obd_m06_mid42_rear_heater @ 0d7168  (214 bytes)

/* WARNING: Removing unreachable block (ram,0x0d7238) */
/* Test results mode $06, test 42 = heater of the rear oxygen sensor (P0036): heater resistance E38E
   in ohm. The shown limits are taken from the front sensor's row (a GM slip without effect, the
   limits are the same). Zero until the check has finished (E1DE.3) */

undefined1 obd_m06_mid42_rear_heater(ushort param_1)

{
  undefined1 uVar1;
  
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0x42;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = DAT_0926f4;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = DAT_0926f5;
  if ((DAT_00e1de & 8) == 0) {
    uVar1 = *(undefined1 *)((uint3)(DAT_0926f6 & 0x3fff) + 0x70000);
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
0d7168  movb RL1,#0x0
0d716a  mov r14,#0x0
0d716c  LAB_0d716c: movb RL2,#0x42
0d7170  mov r13,r12
0d7172  add r12,#0x1
0d7174  movb [r13],RL2
0d7176  mov r15,r14
0d7178  shl r15,#0x3
0d717a  sub r15,r14
0d717c  shl r15,#0x1
0d717e  movb RL3,[r15+#0xa6f4]
0d7182  mov r13,r12
0d7184  add r12,#0x1
0d7186  movb [r13],RL3
0d7188  movb RL3,[r15+#0xa6f5]
0d718c  mov r13,r12
0d718e  add r12,#0x1
0d7190  movb [r13],RL3
0d7192  mov r13,0xe1de
0d7196  jb r13.0x3,0x0d720a
0d719a  mov r3,[r15+#0xa6f6]
0d719e  movb RL3,[r3]
0d71a0  movbz r13,RL3
0d71a2  shl r13,#0x8
0d71a4  mov r3,[r15+#0xa6f8]
0d71a8  movb RL3,[r3]
0d71aa  movbz r3,RL3
0d71ac  or r13,r3
0d71ae  movb RL3,#0x0
0d71b0  mov r4,r12
0d71b2  add r12,#0x1
0d71b4  movb [r4],RL3
0d71b6  shr r13,#0x8
0d71b8  mov r4,r13
0d71ba  mov r13,r12
0d71bc  add r12,#0x1
0d71be  movb [r13],RL4
0d71c0  mov r4,[r15+#0xa6ea]
0d71c4  movb RL4,[r4]
0d71c6  movbz r13,RL4
0d71c8  shl r13,#0x8
0d71ca  mov r4,[r15+#0xa6ec]
0d71ce  movb RL4,[r4]
0d71d0  movbz r4,RL4
0d71d2  or r13,r4
0d71d4  mov r4,r12
0d71d6  add r12,#0x1
0d71d8  movb [r4],RL3
0d71da  shr r13,#0x8
0d71dc  mov r4,r13
0d71de  mov r13,r12
0d71e0  add r12,#0x1
0d71e2  movb [r13],RL4
0d71e4  mov r4,[r15+#0xa6ee]
0d71e8  movb RL4,[r4]
0d71ea  movbz r13,RL4
0d71ec  shl r13,#0x8
0d71ee  mov r4,[r15+#0xa6f0]
0d71f2  movb RL4,[r4]
0d71f4  movbz r15,RL4
0d71f6  or r13,r15
0d71f8  mov r15,r12
0d71fa  add r12,#0x1
0d71fc  movb [r15],RL3
0d71fe  shr r13,#0x8
0d7200  mov r4,r13
0d7202  mov r13,r12
0d7204  add r12,#0x1
0d7206  movb [r13],RL4
0d7208  jmpr cc_UC,0x0d7230
0d720a  LAB_0d720a: movb RL2,#0x0
0d720c  mov r13,r12
0d720e  add r12,#0x1
0d7210  movb [r13],RL2
0d7212  mov r13,r12
0d7214  add r12,#0x1
0d7216  movb [r13],RL2
0d7218  mov r13,r12
0d721a  add r12,#0x1
0d721c  movb [r13],RL2
0d721e  mov r13,r12
0d7220  add r12,#0x1
0d7222  movb [r13],RL2
0d7224  mov r13,r12
0d7226  add r12,#0x1
0d7228  movb [r13],RL2
0d722a  mov r13,r12
0d722c  add r12,#0x1
0d722e  movb [r13],RL2
0d7230  LAB_0d7230: addb RL1,#0x9
0d7234  add r14,#0x1
0d7236  cmp r14,#0x1
0d7238  jmpr cc_C,0x0d716c
0d723a  movb RL4,RL1
0d723c  rets
*/
