// ccp_dto_send @ 09c3f6  (338 bytes)

/* Sends R14 measurement tables (ODT, 16 bytes: number and up to 7 RAM pointers) of CCP list R13 as
   CAN2 message 0x707 and returns how many did NOT fit; nothing while 0xFD92.9 = 0. Table 0x9352A
   gives each list its frame buffers: 16 each for lists 0 to 3, 12 for list 4, 1 for list 5. Full
   buffer: lists 4 and 5 ask for a confirmation and are tried again, lists 0 to 3 lose the data and
   an overload message FE 01 .. "DEAD" goes out on 0x706 (09c3f6). Dormant here */

ushort ccp_dto_send(short param_1,short param_2,ushort param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  char cVar4;
  ushort uVar5;
  
  if ((DAT_00fd92 & 0x200) != 0) {
    uVar2 = param_2 * 6;
    uVar1 = *(ushort *)((uint3)uVar2 + 0x9352a);
    cVar4 = *(char *)((uint3)uVar2 + 0x9352c);
    while ((cVar4 != '\0' && (*(char *)((uint3)(uVar1 + 0xb & 0x3fff) + 0x70000) != '\x03'))) {
      cVar4 = cVar4 + -1;
      uVar1 = uVar1 + 0xc;
    }
    if (cVar4 == '\0') {
      cVar4 = '\0';
    }
    else {
      DAT_00fb60 = 0x26;
      DAT_00fb62 = *(undefined1 *)((uint3)uVar2 + 0x9352d);
      uVar5 = param_3;
      uVar3 = uVar1;
      DAT_00fb64 = uVar1;
      while ((cVar4 != '\0' && (param_3 != 0))) {
        uVar5 = uVar1 + 0xb;
        if (*(char *)((uint3)(uVar5 & 0x3fff) + 0x70000) == '\x03') {
          *(undefined1 *)((uint3)(uVar1 + 2 & 0x3fff) + 0x70000) = 0;
          *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = 5;
          *(undefined1 *)((uint3)(uVar1 + 3 & 0x3fff) + 0x70000) =
               *(undefined1 *)((uint3)(param_1 + 1U & 0x3fff) + 0x70000);
          *(undefined1 *)((uint3)(uVar1 + 4 & 0x3fff) + 0x70000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
          *(undefined1 *)((uint3)(uVar1 + 5 & 0x3fff) + 0x70000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
          *(undefined1 *)((uint3)(uVar1 + 6 & 0x3fff) + 0x70000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
          *(undefined1 *)((uint3)(uVar1 + 7 & 0x3fff) + 0x70000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 + 8U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
          *(undefined1 *)((uint3)(uVar1 + 8 & 0x3fff) + 0x70000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 + 10U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000)
          ;
          *(undefined1 *)((uint3)(uVar1 + 9 & 0x3fff) + 0x70000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 + 0xcU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000
                );
          uVar5 = param_1 + 0x10;
          *(undefined1 *)((uint3)(uVar1 + 10 & 0x3fff) + 0x70000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 + 0xeU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000
                );
          *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x70000) = uVar1;
          param_1 = param_1 + 0x10;
          param_3 = param_3 - 1;
          uVar3 = uVar1;
        }
        uVar1 = uVar1 + 0xc;
        cVar4 = cVar4 + -1;
      }
      *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = 0;
      cVar4 = *(char *)((uint3)uVar2 + 0x9352e);
      if ((param_3 != 0) && (cVar4 != '\0')) {
        *(byte *)((uint3)(uVar3 + 2 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(uVar3 + 2 & 0x3fff) + 0x70000) | 0x80;
      }
      can2_drv_api(0xfb60,uVar5);
    }
    if ((param_3 != 0) && (cVar4 == '\0')) {
      DAT_00f9f4 = 0;
      DAT_00f9f6 = 1;
      DAT_00f9f7 = 0xfe;
      DAT_00f9f8 = 1;
      DAT_00f9f9 = 0;
      DAT_00f9fa = *(undefined1 *)((uint3)(param_1 + 1U & 0x3fff) + 0x70000);
      DAT_00f9fb = 0x44;
      DAT_00f9fc = 0x45;
      DAT_00f9fd = 0x41;
      DAT_00f9fe = 0x44;
      DAT_00f9ff = 5;
      DAT_00fb60 = 0x26;
      DAT_00fb62 = 5;
      DAT_00fb64 = 0xf9f4;
      can2_drv_api(0xfb60);
    }
  }
  return param_3;
}


/* ---- disassembly ----
09c3f6  mov [-r0],r8
09c3f8  mov [-r0],r6
09c3fa  mov r8,r14
09c3fc  jb 0xfd92.0x9,0x09c404
09c400  jmpa cc_UC,0x09c540
09c404  LAB_09c404: mov r2,r13
09c406  shl r2,#0x2
09c408  sub r2,r13
09c40a  shl r2,#0x1
09c40c  mov r1,[r2+#0xb52a]
09c410  movb RL6,[r2+#0xb52c]
09c414  jmpr cc_EQ,0x09c428
09c416  LAB_09c416: movb RL3,[r1+#0xb]
09c41a  cmpb RL3,#0x3
09c41c  jmpr cc_EQ,0x09c428
09c41e  subb RL6,#0x1
09c420  add r1,#0xc
09c424  cmpb RL6,#0x0
09c426  jmpr cc_NE,0x09c416
09c428  LAB_09c428: cmpb RL6,#0x0
09c42a  jmpa cc_EQ,0x09c4d4
09c42e  mov r13,r1
09c430  movb RL3,#0x26
09c434  movb 0xfb60,RL3
09c438  movb RL4,[r2+#0xb52d]
09c43c  movb 0xfb62,RL4
09c440  mov 0xfb64,r1
09c444  cmpb RL6,#0x0
09c446  jmpr cc_EQ,0x09c4b0
09c448  cmp r8,#0x0
09c44a  jmpr cc_EQ,0x09c4b0
09c44c  LAB_09c44c: mov r14,r13
09c44e  add r14,#0xb
09c452  movb RL3,[r14]
09c454  cmpb RL3,#0x3
09c456  jmpr cc_NE,0x09c4a4
09c458  movb RL3,#0x0
09c45a  movb [r13+#0x2],RL3
09c45e  movb RL4,#0x5
09c460  movb [r14],RL4
09c462  mov r15,r13
09c464  add r15,#0x3
09c466  mov r14,r12
09c468  add r14,#0x2
09c46a  movb RL5,[r12+#0x1]
09c46e  movb [r15],RL5
09c470  add r15,#0x1
09c472  mov r5,[r14+]
09c474  movb [r15],[r5]
09c476  add r15,#0x1
09c478  mov r5,[r14+]
09c47a  movb [r15],[r5]
09c47c  add r15,#0x1
09c47e  mov r5,[r14+]
09c480  movb [r15],[r5]
09c482  add r15,#0x1
09c484  mov r5,[r14+]
09c486  movb [r15],[r5]
09c488  add r15,#0x1
09c48a  mov r5,[r14+]
09c48c  movb [r15],[r5]
09c48e  add r15,#0x1
09c490  mov r5,[r14+]
09c492  movb [r15],[r5]
09c494  add r15,#0x1
09c496  mov r5,[r14+]
09c498  movb [r15],[r5]
09c49a  mov [r1],r13
09c49c  mov r1,r13
09c49e  add r12,#0x10
09c4a2  sub r8,#0x1
09c4a4  LAB_09c4a4: add r13,#0xc
09c4a8  subb RL6,#0x1
09c4aa  jmpr cc_EQ,0x09c4b0
09c4ac  cmp r8,#0x0
09c4ae  jmpr cc_NE,0x09c44c
09c4b0  LAB_09c4b0: mov r6,#0x0
09c4b2  mov [r1],r6
09c4b4  movb RL6,[r2+#0xb52e]
09c4b8  cmp r8,#0x0
09c4ba  jmpr cc_EQ,0x09c4c8
09c4bc  cmpb RL6,#0x0
09c4be  jmpr cc_EQ,0x09c4c8
09c4c0  add r1,#0x2
09c4c2  movb RL2,[r1]
09c4c4  bset r2.0x7
09c4c6  movb [r1],RL2
09c4c8  LAB_09c4c8: mov [-r0],r12
09c4ca  mov r12,#0xfb60
09c4ce  calls 0x09b834
09c4d2  mov r12,[r0+]
09c4d4  LAB_09c4d4: cmp r8,#0x0
09c4d6  jmpr cc_EQ,0x09c540
09c4d8  cmpb RL6,#0x0
09c4da  jmpr cc_NE,0x09c540
09c4dc  mov r6,#0x0
09c4de  mov 0xf9f4,r6
09c4e2  movb RL1,#0x1
09c4e4  movb 0xf9f6,RL1
09c4e8  movb RL2,#0xfe
09c4ec  movb 0xf9f7,RL2
09c4f0  movb 0xf9f8,RL1
09c4f4  movb 0xf9f9,0xff1c
09c4f8  movb RL3,[r12+#0x1]
09c4fc  movb 0xf9fa,RL3
09c500  movb RL4,#0x44
09c504  movb 0xf9fb,RL4
09c508  movb RL5,#0x45
09c50c  movb 0xf9fc,RL5
09c510  movb RL6,#0x41
09c514  movb 0xf9fd,RL6
09c518  movb 0xf9fe,RL4
09c51c  movb RL6,#0x5
09c51e  movb 0xf9ff,RL6
09c522  movb RL6,#0x26
09c526  movb 0xfb60,RL6
09c52a  movb RL6,#0x5
09c52c  movb 0xfb62,RL6
09c530  mov r12,#0xf9f4
09c534  mov 0xfb64,r12
09c538  mov r12,#0xfb60
09c53c  calls 0x09b834
09c540  LAB_09c540: mov r4,r8
09c542  mov r6,[r0+]
09c544  mov r8,[r0+]
09c546  rets
*/
