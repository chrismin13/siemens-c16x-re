// can2_daq_queue_send @ 0e3f5c  (408 bytes)

/* CAN2 CCP DAQ buffer allocator & TX submitter: finds free 12-byte slot (status==3) in pool
   0x90364[R13] (16+8+1 slots), packs 8 bytes and calls can2_drv_api 0e32ee (0x26) */

ushort can2_daq_queue_send(short param_1,short param_2,ushort param_3)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  ushort local_10;
  short local_6;
  ushort local_2;
  
  uVar1 = DAT_00fdaa;
  local_2 = param_3;
  if ((uVar1 & 1) != 0) {
    uVar1 = param_2 * 6;
    local_10 = *(ushort *)((uint3)uVar1 + 0x90364);
    cVar2 = *(char *)((uint3)uVar1 + 0x90366);
    while ((uVar3 = 0, cVar2 != '\0' &&
           (uVar3 = local_10, *(char *)((uint3)(local_10 + 0xb & 0x3fff) + 0xf0000) != '\x03'))) {
      cVar2 = cVar2 + -1;
      local_10 = local_10 + 0xc;
    }
    local_6 = param_1;
    if (cVar2 == '\0') {
      cVar2 = '\0';
    }
    else {
      DAT_00e6c0 = 0x26;
      DAT_00e6c2 = *(undefined1 *)((uint3)uVar1 + 0x90367);
      DAT_00e6c4 = local_10;
      while ((cVar2 != '\0' && (local_2 != 0))) {
        if (*(char *)((uint3)(uVar3 + 0xb & 0x3fff) + 0xf0000) == '\x03') {
          *(undefined1 *)((uint3)(uVar3 + 2 & 0x3fff) + 0xf0000) = 0;
          *(undefined1 *)((uint3)(uVar3 + 0xb & 0x3fff) + 0xf0000) = 5;
          *(undefined1 *)((uint3)(uVar3 + 3 & 0x3fff) + 0xf0000) =
               *(undefined1 *)((uint3)(local_6 + 1U & 0x3fff) + 0xf0000);
          *(undefined1 *)((uint3)(uVar3 + 4 & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 2U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
          *(undefined1 *)((uint3)(uVar3 + 5 & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 4U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
          *(undefined1 *)((uint3)(uVar3 + 6 & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 6U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
          *(undefined1 *)((uint3)(uVar3 + 7 & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 8U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
          *(undefined1 *)((uint3)(uVar3 + 8 & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 10U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
          ;
          *(undefined1 *)((uint3)(uVar3 + 9 & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 0xcU & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000
                );
          *(undefined1 *)((uint3)(uVar3 + 10 & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 0xeU & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000
                );
          *(ushort *)((uint3)(local_10 & 0x3fff) + 0xf0000) = uVar3;
          local_6 = local_6 + 0x10;
          local_2 = local_2 - 1;
          local_10 = uVar3;
        }
        uVar3 = uVar3 + 0xc;
        cVar2 = cVar2 + -1;
      }
      *(undefined2 *)((uint3)(local_10 & 0x3fff) + 0xf0000) = 0;
      cVar2 = *(char *)((uint3)uVar1 + 0x90368);
      if ((local_2 != 0) && (cVar2 != '\0')) {
        *(byte *)((uint3)(local_10 + 2 & 0x3fff) + 0xf0000) =
             *(byte *)((uint3)(local_10 + 2 & 0x3fff) + 0xf0000) | 0x80;
      }
      can2_drv_api(0xe6c0,param_2);
    }
    if ((local_2 != 0) && (cVar2 == '\0')) {
      DAT_00e584 = 0;
      DAT_00e586 = 1;
      DAT_00e587 = 0xfe;
      DAT_00e588 = 1;
      DAT_00e589 = 0;
      DAT_00e58a = *(undefined1 *)((uint3)(local_6 + 1U & 0x3fff) + 0xf0000);
      DAT_00e58b = 0x44;
      DAT_00e58c = 0x45;
      DAT_00e58d = 0x41;
      DAT_00e58e = 0x44;
      DAT_00e58f = 5;
      DAT_00e6c0 = 0x26;
      DAT_00e6c2 = 1;
      DAT_00e6c4 = 0xe584;
      can2_drv_api(0xe6c0,param_2);
    }
  }
  return local_2 & 0xff;
}


/* ---- disassembly ----
0e3f5c  mov [-r0],r14
0e3f5e  mov [-r0],r13
0e3f60  mov [-r0],r12
0e3f62  mov [-r0],r9
0e3f64  mov [-r0],r8
0e3f66  mov [-r0],r7
0e3f68  mov [-r0],r6
0e3f6a  sub r0,#0x2
0e3f6c  jb 0xfdaa.0x0,0x0e3f74
0e3f70  jmpa cc_UC,0x0e40e2
0e3f74  LAB_0e3f74: mov r7,#0x0
0e3f76  mov r1,r13
0e3f78  shl r1,#0x2
0e3f7a  sub r1,r13
0e3f7c  shl r1,#0x1
0e3f7e  mov r4,[r1+#0x4364]
0e3f82  mov [r0],r4
0e3f84  movb RL6,[r1+#0x4366]
0e3f88  jmpr cc_UC,0x0e3fa2
0e3f8a  LAB_0e3f8a: mov r4,[r0]
0e3f8c  movb RL5,[r4+#0xb]
0e3f90  cmpb RL5,#0x3
0e3f92  jmpr cc_NE,0x0e3f98
0e3f94  mov r7,r4
0e3f96  jmpr cc_UC,0x0e3fa6
0e3f98  LAB_0e3f98: subb RL6,#0x1
0e3f9a  mov r4,[r0]
0e3f9c  add r4,#0xc
0e3fa0  mov [r0],r4
0e3fa2  LAB_0e3fa2: cmpb RL6,#0x0
0e3fa4  jmpr cc_NE,0x0e3f8a
0e3fa6  LAB_0e3fa6: cmpb RL6,#0x0
0e3fa8  jmpr cc_EQ,0x0e4068
0e3faa  movb RL4,#0x26
0e3fae  movb 0xe6c0,RL4
0e3fb2  movb RL5,[r1+#0x4367]
0e3fb6  movb 0xe6c2,RL5
0e3fba  mov r4,[r0]
0e3fbc  mov 0xe6c4,r4
0e3fc0  jmpr cc_UC,0x0e4034
0e3fc2  LAB_0e3fc2: mov r2,r7
0e3fc4  add r2,#0xb
0e3fc8  movb RL4,[r2]
0e3fca  cmpb RL4,#0x3
0e3fcc  jmpr cc_NE,0x0e402e
0e3fce  movb RL4,#0x0
0e3fd0  movb [r7+#0x2],RL4
0e3fd4  movb RL4,#0x5
0e3fd6  movb [r2],RL4
0e3fd8  mov r9,r7
0e3fda  add r9,#0x3
0e3fdc  mov r8,[r0+#0xa]
0e3fe0  add r8,#0x2
0e3fe2  mov r4,[r0+#0xa]
0e3fe6  movb RL5,[r4+#0x1]
0e3fea  movb [r9],RL5
0e3fec  add r9,#0x1
0e3fee  mov r5,[r8+]
0e3ff0  movb [r9],[r5]
0e3ff2  add r9,#0x1
0e3ff4  mov r5,[r8+]
0e3ff6  movb [r9],[r5]
0e3ff8  add r9,#0x1
0e3ffa  mov r5,[r8+]
0e3ffc  movb [r9],[r5]
0e3ffe  add r9,#0x1
0e4000  mov r5,[r8+]
0e4002  movb [r9],[r5]
0e4004  add r9,#0x1
0e4006  mov r5,[r8+]
0e4008  movb [r9],[r5]
0e400a  add r9,#0x1
0e400c  mov r5,[r8+]
0e400e  movb [r9],[r5]
0e4010  add r9,#0x1
0e4012  mov r5,[r8+]
0e4014  movb [r9],[r5]
0e4016  mov r5,[r0]
0e4018  mov [r5],r7
0e401a  mov [r0],r7
0e401c  add r4,#0x10
0e4020  mov [r0+#0xa],r4
0e4024  mov r5,[r0+#0xe]
0e4028  sub r5,#0x1
0e402a  mov [r0+#0xe],r5
0e402e  LAB_0e402e: add r7,#0xc
0e4032  subb RL6,#0x1
0e4034  LAB_0e4034: cmpb RL6,#0x0
0e4036  jmpr cc_EQ,0x0e4040
0e4038  mov r4,[r0+#0xe]
0e403c  cmp r4,#0x0
0e403e  jmpr cc_NE,0x0e3fc2
0e4040  LAB_0e4040: mov r4,#0x0
0e4042  mov r5,[r0]
0e4044  mov [r5],r4
0e4046  movb RL6,[r1+#0x4368]
0e404a  mov r4,[r0+#0xe]
0e404e  cmp r4,#0x0
0e4050  jmpr cc_EQ,0x0e4060
0e4052  cmpb RL6,#0x0
0e4054  jmpr cc_EQ,0x0e4060
0e4056  add r5,#0x2
0e4058  movb RL4,[r5]
0e405a  orb RL4,#0x80
0e405e  movb [r5],RL4
0e4060  LAB_0e4060: mov r12,#0xe6c0
0e4064  calls 0x0e32ee
0e4068  LAB_0e4068: mov r4,[r0+#0xe]
0e406c  cmp r4,#0x0
0e406e  jmpr cc_EQ,0x0e40e2
0e4070  cmpb RL6,#0x0
0e4072  jmpr cc_NE,0x0e40e2
0e4074  mov r5,#0x0
0e4076  mov 0xe584,r5
0e407a  movb RL4,#0x1
0e407c  movb 0xe586,RL4
0e4080  movb RL5,#0xfe
0e4084  movb 0xe587,RL5
0e4088  movb RL3,#0x1
0e408a  movb 0xe588,RL3
0e408e  movb 0xe589,0xff1c
0e4092  mov r4,[r0+#0xa]
0e4096  movb RL2,[r4+#0x1]
0e409a  movb 0xe58a,RL2
0e409e  movb RL4,#0x44
0e40a2  movb 0xe58b,RL4
0e40a6  movb RL1,#0x45
0e40aa  movb 0xe58c,RL1
0e40ae  movb RL4,#0x41
0e40b2  movb 0xe58d,RL4
0e40b6  movb RL4,#0x44
0e40ba  movb 0xe58e,RL4
0e40be  movb RL4,#0x5
0e40c0  movb 0xe58f,RL4
0e40c4  movb RL4,#0x26
0e40c8  movb 0xe6c0,RL4
0e40cc  movb RL4,#0x1
0e40ce  movb 0xe6c2,RL4
0e40d2  mov r4,#0xe584
0e40d6  mov 0xe6c4,r4
0e40da  mov r12,#0xe6c0
0e40de  calls 0x0e32ee
0e40e2  LAB_0e40e2: movb RL4,[r0+#0xe]
0e40e6  add r0,#0x2
0e40e8  mov r6,[r0+]
0e40ea  mov r7,[r0+]
0e40ec  mov r8,[r0+]
0e40ee  mov r9,[r0+]
0e40f0  add r0,#0x6
0e40f2  rets
*/
