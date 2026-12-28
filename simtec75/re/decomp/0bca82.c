// cam_struct_init_a @ 0bca82  (166 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* initializes phaser struct & param block from R12; seeds [r13+#0x30] (0xD534/0xD668), +0x31,
   +0x12/+0x14/+0x15/+0x20 to nominal park (70104/70103) */

void cam_struct_init_a(ushort *param_1)

{
  undefined1 uVar1;
  short *psVar2;
  short sVar3;
  short sVar4;
  
  sVar4 = v_cam_struct_ptr;
  sVar3 = v_cam_param_ptr;
  if (v_cam_struct_ptr == -0x2bf4) {
    uRam071414 = 0xd3ee;
    uRam07141a = 0xd3f0;
    uRam07141c = DAT_00d3f0;
  }
  if (v_cam_struct_ptr == -0x2ac0) {
    uRam071548 = 0xd3f2;
    uRam07154e = 0xd3f4;
    _ax_cat_exotherm_fa = -DAT_00d3f4;
  }
  *(undefined1 *)((uint3)(v_cam_struct_ptr + 0x1cU & 0x3fff) + 0x70000) = 0;
  psVar2 = (short *)(sVar4 + 0xc);
  *(ushort *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000) =
       (ushort)*(byte *)((uint3)(*(ushort *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000) & 0x3fff)
                        + 0x70000) -
       (ushort)*(byte *)((uint3)(*(short *)((uint3)(sVar4 + 8U & 0x3fff) + 0x70000) + 1U & 0x3fff) +
                        0x70000);
  if (sVar3 == -0x2afc) {
    *(undefined2 *)((uint3)(sVar4 + 10U & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000);
  }
  if (sVar3 == -0x29c8) {
    *(short *)((uint3)(sVar4 + 10U & 0x3fff) + 0x70000) = -*psVar2;
  }
  uVar1 = *(undefined1 *)
           ((uint3)(*(ushort *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
  *(undefined1 *)((uint3)(sVar3 + 0x31U & 0x3fff) + 0x70000) = uVar1;
  *(undefined1 *)((uint3)(sVar3 + 0x30U & 0x3fff) + 0x70000) = uVar1;
  *(undefined1 *)((uint3)(sVar4 + 0x15U & 0x3fff) + 0x70000) = uVar1;
  *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0x70000) = uVar1;
  *(undefined1 *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000) = uVar1;
  *(ushort *)((uint3)(sVar4 + 0x20U & 0x3fff) + 0x70000) =
       (ushort)*(byte *)((uint3)(*param_1 & 0x3fff) + 0x70000) << 8;
  return;
}


/* ---- disassembly ----
0bca82  mov r14,0xd676
0bca86  mov r13,0xd674
0bca8a  cmp r14,#0xd40c
0bca8e  jmpr cc_NE,0x0bcaa8
0bca90  mov r15,#0xd3ee
0bca94  mov [r14+#0x8],r15
0bca98  mov r15,#0xd3f0
0bca9c  mov [r14+#0xe],r15
0bcaa0  mov r15,0xd3f0
0bcaa4  mov [r14+#0x10],r15
0bcaa8  LAB_0bcaa8: cmp r14,#0xd540
0bcaac  jmpr cc_NE,0x0bcac8
0bcaae  mov r15,#0xd3f2
0bcab2  mov [r14+#0x8],r15
0bcab6  mov r15,#0xd3f4
0bcaba  mov [r14+#0xe],r15
0bcabe  mov r15,0xd3f4
0bcac2  neg r15
0bcac4  mov [r14+#0x10],r15
0bcac8  LAB_0bcac8: movb RL1,#0x0
0bcaca  movb [r14+#0x1c],RL1
0bcace  mov r2,[r12]
0bcad0  movb RL2,[r2]
0bcad2  movbz r2,RL2
0bcad4  mov r3,[r14+#0x8]
0bcad8  movb RL4,[r3+#0x1]
0bcadc  movbz r3,RL4
0bcade  sub r2,r3
0bcae0  mov r15,r14
0bcae2  add r15,#0xc
0bcae6  mov [r15],r2
0bcae8  cmp r13,#0xd504
0bcaec  jmpr cc_NE,0x0bcaf4
0bcaee  mov r2,[r15]
0bcaf0  mov [r14+#0xa],r2
0bcaf4  LAB_0bcaf4: cmp r13,#0xd638
0bcaf8  jmpr cc_NE,0x0bcb02
0bcafa  mov r15,[r15]
0bcafc  neg r15
0bcafe  mov [r14+#0xa],r15
0bcb02  LAB_0bcb02: mov r15,[r12]
0bcb04  movb RL1,[r15]
0bcb06  movb [r13+#0x31],RL1
0bcb0a  movb [r13+#0x30],RL1
0bcb0e  movb [r14+#0x15],RL1
0bcb12  movb [r14+#0x14],RL1
0bcb16  movb [r14+#0x12],RL1
0bcb1a  mov r12,[r12]
0bcb1c  movb RL1,[r12]
0bcb1e  movbz r12,RL1
0bcb20  shl r12,#0x8
0bcb22  mov [r14+#0x20],r12
0bcb26  rets
*/
