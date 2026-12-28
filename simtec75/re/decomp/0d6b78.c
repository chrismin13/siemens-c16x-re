// obd_m06_mid01_front_o2 @ 0d6b78  (762 bytes)

/* Test results mode $06, test 01 = front oxygen sensor. TID 03/04 switching voltages, 05/06
   switching times lean/rich (ms), 81/82 slow response against 70428/70429 (64), 83/84 hanging
   sensor against 70426/70427 (125). All zero until the checks (P0134 family, E1DC.11/.12) have
   finished since the last clear. The older name counted the table one row off */

char obd_m06_mid01_front_o2(ushort param_1)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  char cVar6;
  ushort uVar7;
  ushort uVar8;
  
  cVar6 = '\0';
  uVar8 = 0;
  do {
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 1;
    uVar3 = uVar8 * 0xe;
    cVar1 = *(char *)((uint3)uVar3 + 0x92652);
    *(char *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = cVar1;
    uVar7 = (ushort)*(byte *)((uint3)uVar3 + 0x92653);
    uVar2 = param_1 + 3;
    *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = *(byte *)((uint3)uVar3 + 0x92653);
    if ((((cVar1 == '\x03') || (cVar1 == '\x04')) || (cVar1 == '\x05')) || (cVar1 == '\x06')) {
      uVar4 = DAT_00e1dc & 0x800;
joined_r0x0d6bea:
      if (uVar4 != 0) {
        uVar7 = 0xa55a;
      }
    }
    else if (((cVar1 == -0x7f) || (cVar1 == -0x7e)) || ((cVar1 == -0x7d || (cVar1 == -0x7c)))) {
      uVar4 = DAT_00e1dc & 0x1000;
      goto joined_r0x0d6bea;
    }
    if (uVar7 == 10) {
      uVar5 = lib_mul_u16_shrn_sat
                        (CONCAT11(*(undefined1 *)
                                   ((uint3)(*(ushort *)((uint3)uVar3 + 0x92654) & 0x3fff) + 0x70000)
                                  ,*(undefined1 *)
                                    ((uint3)(*(ushort *)((uint3)uVar3 + 0x92656) & 0x3fff) + 0x70000
                                    )),0xa019,10);
      *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (char)((ushort)uVar5 >> 8);
      *(char *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = (char)uVar5;
      uVar5 = lib_mul_u16_shrn_sat
                        (CONCAT11(*(undefined1 *)
                                   ((uint3)(*(ushort *)((uint3)uVar3 + 0x92658) & 0x3fff) + 0x70000)
                                  ,*(undefined1 *)
                                    ((uint3)(*(ushort *)((uint3)uVar3 + 0x9265a) & 0x3fff) + 0x70000
                                    )),0xa019,10);
      *(char *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = (char)((ushort)uVar5 >> 8);
      *(char *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) = (char)uVar5;
      uVar5 = lib_mul_u16_shrn_sat
                        (CONCAT11(*(undefined1 *)
                                   ((uint3)(*(ushort *)((uint3)uVar3 + 0x9265c) & 0x3fff) + 0x70000)
                                  ,*(undefined1 *)
                                    ((uint3)(*(ushort *)((uint3)uVar3 + 0x9265e) & 0x3fff) + 0x70000
                                    )),0xa019,10);
LAB_0d6dde:
      *(char *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) = (char)((ushort)uVar5 >> 8);
      *(char *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) = (char)uVar5;
    }
    else {
      if (uVar7 == 0x10) {
        uVar5 = lib_mul_u16_shrn_sat
                          (CONCAT11(*(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x92654) & 0x3fff) +
                                     0x70000),
                                    *(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x92656) & 0x3fff) +
                                     0x70000)),0xa000,0xc);
        *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (char)((ushort)uVar5 >> 8);
        *(char *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = (char)uVar5;
        uVar5 = lib_mul_u16_shrn_sat
                          (CONCAT11(*(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x92658) & 0x3fff) +
                                     0x70000),
                                    *(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x9265a) & 0x3fff) +
                                     0x70000)),0xa000,0xc);
        *(char *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = (char)((ushort)uVar5 >> 8);
        *(char *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) = (char)uVar5;
        uVar5 = lib_mul_u16_shrn_sat
                          (CONCAT11(*(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x9265c) & 0x3fff) +
                                     0x70000),
                                    *(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x9265e) & 0x3fff) +
                                     0x70000)),0xa000,0xc);
        goto LAB_0d6dde;
      }
      if (uVar7 == 0x20) {
        uVar5 = lib_mul_u16_shrn_sat
                          (CONCAT11(*(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x92654) & 0x3fff) +
                                     0x70000),
                                    *(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x92656) & 0x3fff) +
                                     0x70000)),0xfeb8,0xe);
        *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (char)((ushort)uVar5 >> 8);
        *(char *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = (char)uVar5;
        uVar5 = lib_mul_u16_shrn_sat
                          (CONCAT11(*(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x92658) & 0x3fff) +
                                     0x70000),
                                    *(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x9265a) & 0x3fff) +
                                     0x70000)),0xfeb8,0xe);
        *(char *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = (char)((ushort)uVar5 >> 8);
        *(char *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) = (char)uVar5;
        uVar5 = lib_mul_u16_shrn_sat
                          (CONCAT11(*(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x9265c) & 0x3fff) +
                                     0x70000),
                                    *(undefined1 *)
                                     ((uint3)(*(ushort *)((uint3)uVar3 + 0x9265e) & 0x3fff) +
                                     0x70000)),0xfeb8,0xe);
        goto LAB_0d6dde;
      }
      if (uVar7 == 0xa55a) {
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
        *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = 0;
        *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = 0;
        *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) = 0;
        *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) = 0;
        *(undefined1 *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) = 0;
      }
      else {
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)uVar3 + 0x92654) & 0x3fff) + 0x70000);
        *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)uVar3 + 0x92656) & 0x3fff) + 0x70000);
        *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)uVar3 + 0x92658) & 0x3fff) + 0x70000);
        *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)uVar3 + 0x9265a) & 0x3fff) + 0x70000);
        *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)uVar3 + 0x9265c) & 0x3fff) + 0x70000);
        *(undefined1 *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)uVar3 + 0x9265e) & 0x3fff) + 0x70000);
      }
    }
    param_1 = param_1 + 9;
    cVar6 = cVar6 + '\t';
    uVar8 = uVar8 + 1;
    if (7 < uVar8) {
      return cVar6;
    }
  } while( true );
}


/* ---- disassembly ----
0d6b78  mov [-r0],r9
0d6b7a  mov [-r0],r8
0d6b7c  mov [-r0],r7
0d6b7e  mov [-r0],r6
0d6b80  mov r7,r12
0d6b82  movb RL6,#0x0
0d6b84  mov r9,#0x0
0d6b86  LAB_0d6b86: movb RL1,#0x1
0d6b88  mov r8,r7
0d6b8a  add r7,#0x1
0d6b8c  movb [r8],RL1
0d6b8e  mov r12,r9
0d6b90  shl r12,#0x3
0d6b92  sub r12,r9
0d6b94  shl r12,#0x1
0d6b96  movb RL2,[r12+#0xa652]
0d6b9a  movb RL1,RL2
0d6b9c  mov r8,r7
0d6b9e  add r7,#0x1
0d6ba0  movb [r8],RL1
0d6ba2  movb RL2,[r12+#0xa653]
0d6ba6  movbz r13,RL2
0d6ba8  mov r8,r13
0d6baa  mov r2,r8
0d6bac  mov r13,r7
0d6bae  add r7,#0x1
0d6bb0  movb [r13],RL2
0d6bb2  cmpb RL1,#0x3
0d6bb4  jmpr cc_EQ,0x0d6bdc
0d6bb6  cmpb RL1,#0x4
0d6bb8  jmpr cc_EQ,0x0d6bdc
0d6bba  cmpb RL1,#0x5
0d6bbc  jmpr cc_EQ,0x0d6bdc
0d6bbe  cmpb RL1,#0x6
0d6bc0  jmpr cc_EQ,0x0d6bdc
0d6bc2  cmpb RL1,#0x81
0d6bc6  jmpr cc_EQ,0x0d6be6
0d6bc8  cmpb RL1,#0x82
0d6bcc  jmpr cc_EQ,0x0d6be6
0d6bce  cmpb RL1,#0x83
0d6bd2  jmpr cc_EQ,0x0d6be6
0d6bd4  cmpb RL1,#0x84
0d6bd8  jmpr cc_EQ,0x0d6be6
0d6bda  jmpr cc_UC,0x0d6bf2
0d6bdc  LAB_0d6bdc: mov r13,0xe1dc
0d6be0  jnb r13.0xb,0x0d6bf2
0d6be4  jmpr cc_UC,0x0d6bee
0d6be6  LAB_0d6be6: mov r13,0xe1dc
0d6bea  jnb r13.0xc,0x0d6bf2
0d6bee  LAB_0d6bee: mov r8,#0xa55a
0d6bf2  LAB_0d6bf2: cmp r8,#0xa
0d6bf6  jmpr cc_EQ,0x0d6c14
0d6bf8  cmp r8,#0x10
0d6bfc  jmpa cc_EQ,0x0d6cae
0d6c00  cmp r8,#0x20
0d6c04  jmpa cc_EQ,0x0d6d48
0d6c08  cmp r8,#0xa55a
0d6c0c  jmpa cc_EQ,0x0d6df4
0d6c10  jmpa cc_UC,0x0d6e1c
0d6c14  LAB_0d6c14: mov r13,[r12+#0xa654]
0d6c18  movb RL1,[r13]
0d6c1a  movbz r8,RL1
0d6c1c  shl r8,#0x8
0d6c1e  mov r13,[r12+#0xa656]
0d6c22  movb RL1,[r13]
0d6c24  movbz r13,RL1
0d6c26  or r8,r13
0d6c28  mov [-r0],r12
0d6c2a  mov r12,r8
0d6c2c  mov r13,#0xa019
0d6c30  mov r14,#0xa
0d6c32  calls 0x0a4b52
0d6c36  mov r8,r4
0d6c38  mov r12,[r0+]
0d6c3a  mov r13,r8
0d6c3c  shr r13,#0x8
0d6c3e  mov r1,r13
0d6c40  mov r13,r7
0d6c42  add r7,#0x1
0d6c44  movb [r13],RL1
0d6c46  mov r1,r8
0d6c48  mov r8,r7
0d6c4a  add r7,#0x1
0d6c4c  movb [r8],RL1
0d6c4e  mov r13,[r12+#0xa658]
0d6c52  movb RL1,[r13]
0d6c54  movbz r8,RL1
0d6c56  shl r8,#0x8
0d6c58  mov r13,[r12+#0xa65a]
0d6c5c  movb RL1,[r13]
0d6c5e  movbz r13,RL1
0d6c60  or r8,r13
0d6c62  mov [-r0],r12
0d6c64  mov r12,r8
0d6c66  mov r13,#0xa019
0d6c6a  mov r14,#0xa
0d6c6c  calls 0x0a4b52
0d6c70  mov r8,r4
0d6c72  mov r12,[r0+]
0d6c74  mov r13,r8
0d6c76  shr r13,#0x8
0d6c78  mov r1,r13
0d6c7a  mov r13,r7
0d6c7c  add r7,#0x1
0d6c7e  movb [r13],RL1
0d6c80  mov r1,r8
0d6c82  mov r8,r7
0d6c84  add r7,#0x1
0d6c86  movb [r8],RL1
0d6c88  mov r13,[r12+#0xa65c]
0d6c8c  movb RL1,[r13]
0d6c8e  movbz r8,RL1
0d6c90  shl r8,#0x8
0d6c92  mov r13,[r12+#0xa65e]
0d6c96  movb RL1,[r13]
0d6c98  movbz r12,RL1
0d6c9a  or r8,r12
0d6c9c  mov r12,r8
0d6c9e  mov r13,#0xa019
0d6ca2  mov r14,#0xa
0d6ca4  calls 0x0a4b52
0d6ca8  mov r8,r4
0d6caa  jmpa cc_UC,0x0d6dde
0d6cae  LAB_0d6cae: mov r13,[r12+#0xa654]
0d6cb2  movb RL1,[r13]
0d6cb4  movbz r8,RL1
0d6cb6  shl r8,#0x8
0d6cb8  mov r13,[r12+#0xa656]
0d6cbc  movb RL1,[r13]
0d6cbe  movbz r13,RL1
0d6cc0  or r8,r13
0d6cc2  mov [-r0],r12
0d6cc4  mov r12,r8
0d6cc6  mov r13,#0xa000
0d6cca  mov r14,#0xc
0d6ccc  calls 0x0a4b52
0d6cd0  mov r8,r4
0d6cd2  mov r12,[r0+]
0d6cd4  mov r13,r8
0d6cd6  shr r13,#0x8
0d6cd8  mov r1,r13
0d6cda  mov r13,r7
0d6cdc  add r7,#0x1
0d6cde  movb [r13],RL1
0d6ce0  mov r1,r8
0d6ce2  mov r8,r7
0d6ce4  add r7,#0x1
0d6ce6  movb [r8],RL1
0d6ce8  mov r13,[r12+#0xa658]
0d6cec  movb RL1,[r13]
0d6cee  movbz r8,RL1
0d6cf0  shl r8,#0x8
0d6cf2  mov r13,[r12+#0xa65a]
0d6cf6  movb RL1,[r13]
0d6cf8  movbz r13,RL1
0d6cfa  or r8,r13
0d6cfc  mov [-r0],r12
0d6cfe  mov r12,r8
0d6d00  mov r13,#0xa000
0d6d04  mov r14,#0xc
0d6d06  calls 0x0a4b52
0d6d0a  mov r8,r4
0d6d0c  mov r12,[r0+]
0d6d0e  mov r13,r8
0d6d10  shr r13,#0x8
0d6d12  mov r1,r13
0d6d14  mov r13,r7
0d6d16  add r7,#0x1
0d6d18  movb [r13],RL1
0d6d1a  mov r1,r8
0d6d1c  mov r8,r7
0d6d1e  add r7,#0x1
0d6d20  movb [r8],RL1
0d6d22  mov r13,[r12+#0xa65c]
0d6d26  movb RL1,[r13]
0d6d28  movbz r8,RL1
0d6d2a  shl r8,#0x8
0d6d2c  mov r13,[r12+#0xa65e]
0d6d30  movb RL1,[r13]
0d6d32  movbz r12,RL1
0d6d34  or r8,r12
0d6d36  mov r12,r8
0d6d38  mov r13,#0xa000
0d6d3c  mov r14,#0xc
0d6d3e  calls 0x0a4b52
0d6d42  mov r8,r4
0d6d44  jmpa cc_UC,0x0d6dde
0d6d48  LAB_0d6d48: mov r13,[r12+#0xa654]
0d6d4c  movb RL1,[r13]
0d6d4e  movbz r8,RL1
0d6d50  shl r8,#0x8
0d6d52  mov r13,[r12+#0xa656]
0d6d56  movb RL1,[r13]
0d6d58  movbz r13,RL1
0d6d5a  or r8,r13
0d6d5c  mov [-r0],r12
0d6d5e  mov r12,r8
0d6d60  mov r13,#0xfeb8
0d6d64  mov r14,#0xe
0d6d66  calls 0x0a4b52
0d6d6a  mov r8,r4
0d6d6c  mov r12,[r0+]
0d6d6e  mov r13,r8
0d6d70  shr r13,#0x8
0d6d72  mov r1,r13
0d6d74  mov r13,r7
0d6d76  add r7,#0x1
0d6d78  movb [r13],RL1
0d6d7a  mov r1,r8
0d6d7c  mov r8,r7
0d6d7e  add r7,#0x1
0d6d80  movb [r8],RL1
0d6d82  mov r13,[r12+#0xa658]
0d6d86  movb RL1,[r13]
0d6d88  movbz r8,RL1
0d6d8a  shl r8,#0x8
0d6d8c  mov r13,[r12+#0xa65a]
0d6d90  movb RL1,[r13]
0d6d92  movbz r13,RL1
0d6d94  or r8,r13
0d6d96  mov [-r0],r12
0d6d98  mov r12,r8
0d6d9a  mov r13,#0xfeb8
0d6d9e  mov r14,#0xe
0d6da0  calls 0x0a4b52
0d6da4  mov r8,r4
0d6da6  mov r12,[r0+]
0d6da8  mov r13,r8
0d6daa  shr r13,#0x8
0d6dac  mov r1,r13
0d6dae  mov r13,r7
0d6db0  add r7,#0x1
0d6db2  movb [r13],RL1
0d6db4  mov r1,r8
0d6db6  mov r8,r7
0d6db8  add r7,#0x1
0d6dba  movb [r8],RL1
0d6dbc  mov r13,[r12+#0xa65c]
0d6dc0  movb RL1,[r13]
0d6dc2  movbz r8,RL1
0d6dc4  shl r8,#0x8
0d6dc6  mov r13,[r12+#0xa65e]
0d6dca  movb RL1,[r13]
0d6dcc  movbz r12,RL1
0d6dce  or r8,r12
0d6dd0  mov r12,r8
0d6dd2  mov r13,#0xfeb8
0d6dd6  mov r14,#0xe
0d6dd8  calls 0x0a4b52
0d6ddc  mov r8,r4
0d6dde  LAB_0d6dde: mov r12,r8
0d6de0  shr r12,#0x8
0d6de2  mov r1,r12
0d6de4  mov r12,r7
0d6de6  add r7,#0x1
0d6de8  movb [r12],RL1
0d6dea  mov r1,r8
0d6dec  mov r8,r7
0d6dee  add r7,#0x1
0d6df0  movb [r8],RL1
0d6df2  jmpr cc_UC,0x0d6e58
0d6df4  LAB_0d6df4: movb RL1,#0x0
0d6df6  mov r8,r7
0d6df8  add r7,#0x1
0d6dfa  movb [r8],RL1
0d6dfc  mov r8,r7
0d6dfe  add r7,#0x1
0d6e00  movb [r8],RL1
0d6e02  mov r8,r7
0d6e04  add r7,#0x1
0d6e06  movb [r8],RL1
0d6e08  mov r8,r7
0d6e0a  add r7,#0x1
0d6e0c  movb [r8],RL1
0d6e0e  mov r8,r7
0d6e10  add r7,#0x1
0d6e12  movb [r8],RL1
0d6e14  mov r8,r7
0d6e16  add r7,#0x1
0d6e18  movb [r8],RL1
0d6e1a  jmpr cc_UC,0x0d6e58
0d6e1c  LAB_0d6e1c: mov r8,[r12+#0xa654]
0d6e20  mov r13,r7
0d6e22  add r7,#0x1
0d6e24  movb [r13],[r8]
0d6e26  mov r8,[r12+#0xa656]
0d6e2a  mov r13,r7
0d6e2c  add r7,#0x1
0d6e2e  movb [r13],[r8]
0d6e30  mov r8,[r12+#0xa658]
0d6e34  mov r13,r7
0d6e36  add r7,#0x1
0d6e38  movb [r13],[r8]
0d6e3a  mov r8,[r12+#0xa65a]
0d6e3e  mov r13,r7
0d6e40  add r7,#0x1
0d6e42  movb [r13],[r8]
0d6e44  mov r8,[r12+#0xa65c]
0d6e48  mov r13,r7
0d6e4a  add r7,#0x1
0d6e4c  movb [r13],[r8]
0d6e4e  mov r8,[r12+#0xa65e]
0d6e52  mov r12,r7
0d6e54  add r7,#0x1
0d6e56  movb [r12],[r8]
0d6e58  LAB_0d6e58: addb RL6,#0x9
0d6e5c  add r9,#0x1
0d6e5e  cmp r9,#0x8
0d6e62  jmpa cc_C,0x0d6b86
0d6e66  movb RL4,RL6
0d6e68  mov r6,[r0+]
0d6e6a  mov r7,[r0+]
0d6e6c  mov r8,[r0+]
0d6e6e  mov r9,[r0+]
0d6e70  rets
*/
