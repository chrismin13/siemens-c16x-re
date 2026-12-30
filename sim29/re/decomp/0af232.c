// obd_ff_copy_sections @ 0af232  (266 bytes)

/* WARNING: Removing unreachable block (ram,0x0af330) */
/* Copies requested freeze-frame sections (18 B OBD Mode $02, 9 B snapshot, 4 B fault env) from 32 B
   buffer 0xC656[ff_idx] into diagnostic output buffer (called by 0af610) */

undefined2
obd_ff_copy_sections
          (ushort param_1,ushort param_2,ushort param_3,ushort param_4,ushort unaff_00000000)

{
  ushort uVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  if (((param_1 & 1) != 0) || ((param_1 & 2) != 0)) {
    if ((short)((param_3 & 0xff) - (ushort)*(byte *)((uint3)(param_4 & 0x3fff) + 0xf0000)) < 0x12) {
      return 2;
    }
    *(char *)((uint3)(param_4 & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(param_4 & 0x3fff) + 0xf0000) + '\x12';
    uVar3 = 0;
    do {
      uVar2 = (&UNK_00c664)[(param_2 & 0xff) * 0x20 + uVar3];
      uVar1 = *(ushort *)((uint3)(unaff_00000000 & 0x3fff) + 0xf0000);
      *(ushort *)((uint3)(unaff_00000000 & 0x3fff) + 0xf0000) = uVar1 + 1;
      *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar2;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x12);
  }
  if (((param_1 & 1) != 0) || ((param_1 & 4) != 0)) {
    if ((short)((param_3 & 0xff) - (ushort)*(byte *)((uint3)(param_4 & 0x3fff) + 0xf0000)) < 9) {
      return 2;
    }
    *(char *)((uint3)(param_4 & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(param_4 & 0x3fff) + 0xf0000) + '\t';
    uVar3 = 0;
    do {
      uVar2 = (&UNK_00c65b)[(param_2 & 0xff) * 0x20 + uVar3];
      uVar1 = *(ushort *)((uint3)(unaff_00000000 & 0x3fff) + 0xf0000);
      *(ushort *)((uint3)(unaff_00000000 & 0x3fff) + 0xf0000) = uVar1 + 1;
      *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar2;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 9);
  }
  if (((param_1 & 1) != 0) || ((param_1 & 8) != 0)) {
    if ((short)((param_3 & 0xff) - (ushort)*(byte *)((uint3)(param_4 & 0x3fff) + 0xf0000)) < 4) {
      return 2;
    }
    *(char *)((uint3)(param_4 & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(param_4 & 0x3fff) + 0xf0000) + '\x04';
    uVar3 = 0;
    do {
      uVar2 = (&DAT_00c657)[uVar3 + (param_2 & 0xff) * 0x20];
      uVar1 = *(ushort *)((uint3)(unaff_00000000 & 0x3fff) + 0xf0000);
      *(ushort *)((uint3)(unaff_00000000 & 0x3fff) + 0xf0000) = uVar1 + 1;
      *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar2;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 4);
  }
  return 1;
}


/* ---- disassembly ----
0af232  mov [-r0],r9
0af234  mov [-r0],r7
0af236  mov [-r0],r6
0af238  movb RL6,#0x1
0af23a  mov r1,r12
0af23c  andb RL1,#0x1
0af23e  cmpb RL1,#0x0
0af240  jmpr cc_NE,0x0af24a
0af242  mov r4,r12
0af244  andb RL4,#0x2
0af246  cmpb RL4,#0x0
0af248  jmpr cc_EQ,0x0af28c
0af24a  LAB_0af24a: movb RL4,[r15]
0af24c  movbz r4,RL4
0af24e  mov r5,r14
0af250  movbz r5,RL5
0af252  sub r5,r4
0af254  cmp r5,#0x12
0af258  jmpr cc_SGE,0x0af260
0af25a  movb RL6,#0x2
0af25c  movb RL4,RL6
0af25e  jmpr cc_UC,0x0af334
0af260  LAB_0af260: movb RL4,[r15]
0af262  addb RL4,#0x12
0af266  movb [r15],RL4
0af268  mov r9,#0x0
0af26a  LAB_0af26a: mov r4,r13
0af26c  movbz r4,RL4
0af26e  shl r4,#0x5
0af270  add r4,r9
0af272  movb RL5,[r4+#0xc664]
0af276  mov r4,[r0+#0x6]
0af27a  mov r3,#0x1
0af27c  mov r2,[r4]
0af27e  add r3,r2
0af280  mov [r4],r3
0af282  movb [r2],RL5
0af284  add r9,#0x1
0af286  cmp r9,#0x12
0af28a  jmpr cc_C,0x0af26a
0af28c  LAB_0af28c: cmpb RL1,#0x0
0af28e  jmpr cc_NE,0x0af298
0af290  mov r4,r12
0af292  andb RL4,#0x4
0af294  cmpb RL4,#0x0
0af296  jmpr cc_EQ,0x0af2da
0af298  LAB_0af298: movb RL4,[r15]
0af29a  movbz r4,RL4
0af29c  mov r5,r14
0af29e  movbz r5,RL5
0af2a0  sub r5,r4
0af2a2  cmp r5,#0x9
0af2a6  jmpr cc_SGE,0x0af2ae
0af2a8  movb RL6,#0x2
0af2aa  movb RL4,RL6
0af2ac  jmpr cc_UC,0x0af334
0af2ae  LAB_0af2ae: movb RL4,[r15]
0af2b0  addb RL4,#0x9
0af2b4  movb [r15],RL4
0af2b6  mov r9,#0x0
0af2b8  LAB_0af2b8: mov r4,r13
0af2ba  movbz r4,RL4
0af2bc  shl r4,#0x5
0af2be  add r4,r9
0af2c0  movb RL5,[r4+#0xc65b]
0af2c4  mov r4,[r0+#0x6]
0af2c8  mov r3,#0x1
0af2ca  mov r2,[r4]
0af2cc  add r3,r2
0af2ce  mov [r4],r3
0af2d0  movb [r2],RL5
0af2d2  add r9,#0x1
0af2d4  cmp r9,#0x9
0af2d8  jmpr cc_C,0x0af2b8
0af2da  LAB_0af2da: cmpb RL1,#0x0
0af2dc  jmpr cc_NE,0x0af2e8
0af2de  mov r4,r12
0af2e0  andb RL4,#0x8
0af2e4  cmpb RL4,#0x0
0af2e6  jmpr cc_EQ,0x0af332
0af2e8  LAB_0af2e8: movb RL4,[r15]
0af2ea  movbz r4,RL4
0af2ec  mov r5,r14
0af2ee  movbz r5,RL5
0af2f0  sub r5,r4
0af2f2  cmp r5,#0x4
0af2f4  jmpr cc_SGE,0x0af2fc
0af2f6  movb RL6,#0x2
0af2f8  movb RL4,RL6
0af2fa  jmpr cc_UC,0x0af334
0af2fc  LAB_0af2fc: movb RL4,[r15]
0af2fe  addb RL4,#0x4
0af300  movb [r15],RL4
0af302  movb RL7,#0x0
0af304  LAB_0af304: mov r9,#0x0
0af306  LAB_0af306: movbz r4,RL7
0af308  shl r4,#0x2
0af30a  add r4,r9
0af30c  mov r5,r13
0af30e  movbz r5,RL5
0af310  shl r5,#0x5
0af312  add r4,r5
0af314  movb RL5,[r4+#0xc657]
0af318  mov r4,[r0+#0x6]
0af31c  mov r3,#0x1
0af31e  mov r2,[r4]
0af320  add r3,r2
0af322  mov [r4],r3
0af324  movb [r2],RL5
0af326  add r9,#0x1
0af328  cmp r9,#0x4
0af32a  jmpr cc_C,0x0af306
0af32c  addb RL7,#0x1
0af32e  cmpb RL7,#0x1
0af330  jmpr cc_C,0x0af304
0af332  LAB_0af332: movb RL4,RL6
0af334  LAB_0af334: mov r6,[r0+]
0af336  mov r7,[r0+]
0af338  mov r9,[r0+]
0af33a  rets
*/
