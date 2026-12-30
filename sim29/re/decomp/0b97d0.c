// cam_struct_init @ 0b97d0  (162 bytes)

/* Initializes phaser struct park/offset pointers (0xC31E..0xC324), clears filters, seeds actual &
   target angles to park (0x92EEE/0x92EF2; S75 twin 0bca82) */

void cam_struct_init(ushort param_1)

{
  undefined1 uVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  
  sVar4 = v_cam_struct_ptr;
  sVar3 = v_cam_param_ptr;
  if (sVar4 == -0x3482) {
    uRam0f0b88 = 0xc31e;
    uRam0f0b8e = 0xc320;
    uRam0f0b90 = v_cam_in_park_ofs_nvm;
  }
  if (sVar4 == -0x336c) {
    uRam0f0c9e = 0xc322;
    uRam0f0ca4 = 0xc324;
    sRam0f0ca6 = v_cam_ex_park_ofs_nvm;
    sRam0f0ca6 = -sRam0f0ca6;
  }
  *(undefined1 *)((uint3)(sVar4 + 0x1eU & 0x3fff) + 0xf0000) = 0;
  uVar2 = sVar4 + 0xe;
  *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
       (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                        0xf0000) -
       (ushort)*(byte *)((uint3)(*(short *)((uint3)(sVar4 + 10U & 0x3fff) + 0xf0000) + 1U & 0x3fff)
                        + 0xf0000);
  if (sVar3 == -0x3394) {
    *(undefined2 *)((uint3)(sVar4 + 0xcU & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
  }
  if (sVar3 == -0x327e) {
    *(short *)((uint3)(sVar4 + 0xcU & 0x3fff) + 0xf0000) =
         -*(short *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
  }
  uVar1 = *(undefined1 *)
           ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
  *(undefined1 *)((uint3)(sVar3 + 0x25U & 0x3fff) + 0xf0000) = uVar1;
  *(undefined1 *)((uint3)(sVar3 + 0x24U & 0x3fff) + 0xf0000) = uVar1;
  *(undefined1 *)((uint3)(sVar4 + 0x17U & 0x3fff) + 0xf0000) = uVar1;
  *(undefined1 *)((uint3)(sVar4 + 0x16U & 0x3fff) + 0xf0000) = uVar1;
  *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) = uVar1;
  DAT_00e19c = 0x40;
  return;
}


/* ---- disassembly ----
0b97d0  mov r14,0xcdac
0b97d4  mov r13,0xcdaa
0b97d8  cmp r14,#0xcb7e
0b97dc  jmpr cc_NE,0x0b97f6
0b97de  mov r4,#0xc31e
0b97e2  mov [r14+#0xa],r4
0b97e6  mov r4,#0xc320
0b97ea  mov [r14+#0x10],r4
0b97ee  mov r4,0xc320
0b97f2  mov [r14+#0x12],r4
0b97f6  LAB_0b97f6: cmp r14,#0xcc94
0b97fa  jmpr cc_NE,0x0b9816
0b97fc  mov r4,#0xc322
0b9800  mov [r14+#0xa],r4
0b9804  mov r4,#0xc324
0b9808  mov [r14+#0x10],r4
0b980c  mov r4,0xc324
0b9810  neg r4
0b9812  mov [r14+#0x12],r4
0b9816  LAB_0b9816: movb RL4,#0x0
0b9818  movb [r14+#0x1e],RL4
0b981c  mov r4,[r14+#0xa]
0b9820  movb RL5,[r4+#0x1]
0b9824  movbz r4,RL5
0b9826  mov r5,[r12]
0b9828  movb RL3,[r5]
0b982a  movbz r5,RL3
0b982c  sub r5,r4
0b982e  mov r15,r14
0b9830  add r15,#0xe
0b9834  mov [r15],r5
0b9836  cmp r13,#0xcc6c
0b983a  jmpr cc_NE,0x0b9842
0b983c  mov r4,[r15]
0b983e  mov [r14+#0xc],r4
0b9842  LAB_0b9842: cmp r13,#0xcd82
0b9846  jmpr cc_NE,0x0b9850
0b9848  mov r4,[r15]
0b984a  neg r4
0b984c  mov [r14+#0xc],r4
0b9850  LAB_0b9850: mov r4,[r12]
0b9852  movb RL5,[r4]
0b9854  movb [r13+#0x25],RL5
0b9858  movb [r13+#0x24],RL5
0b985c  movb [r14+#0x17],RL5
0b9860  movb [r14+#0x16],RL5
0b9864  movb [r14+#0x14],RL5
0b9868  movb RL4,#0x40
0b986c  movb 0xe19c,RL4
0b9870  rets
*/
