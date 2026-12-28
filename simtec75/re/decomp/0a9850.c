// ccp_daq_send_list @ 0a9850  (144 bytes)

/* Sends the next tables of CCP measuring list R12 (0 to 5) if it runs (0xC706 mode 1). List table
   0x90880, 6 bytes each: RAM of the tables, how many (8, 8, 8, 8, 12, 20), first number. Returns 1
   = finished (or list not running), 0 = some did not fit and must be sent again (0a9850). CORRECTS:
   the old text had the two results swapped */

undefined2 ccp_daq_send_list(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  
  if (((param_1 & 0xff) < 6) &&
     (sVar3 = (param_1 & 0xff) * 8, *(char *)((uint3)(sVar3 + 0xc706U & 0x3fff) + 0x70000) == '\x01'
     )) {
    uVar1 = sVar3 + 0xc708;
    sVar2 = ((ushort)*(byte *)((uint3)(sVar3 + 0xc707U & 0x3fff) + 0x70000) -
            (ushort)*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000)) + 1;
    uVar4 = ccp_dto_send(*(short *)((uint3)((param_1 & 0xff) * 6) + 0x90880) +
                         (ushort)*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) * 0x10,param_1 & 0xff,
                         sVar2,param_1);
    sVar2 = sVar2 - (uVar4 & 0xff);
    if ((ushort)*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) + sVar2 <=
        (ushort)*(byte *)((uint3)(sVar3 + 0xc707U & 0x3fff) + 0x70000)) {
      *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) + (char)sVar2;
      return 0;
    }
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0;
  }
  return 1;
}


/* ---- disassembly ----
0a9850  mov r1,r12
0a9852  movbz r12,RL1
0a9854  cmp r12,#0x6
0a9856  jmpa cc_SGE,0x0a98da
0a985a  mov r12,#0xc706
0a985e  movbz r13,RL1
0a9860  shl r13,#0x3
0a9862  add r12,r13
0a9864  movb RL2,[r12]
0a9866  cmpb RL2,#0x1
0a9868  jmpr cc_NE,0x0a98da
0a986a  movbz r15,RL1
0a986c  mov r2,r15
0a986e  shl r2,#0x2
0a9870  sub r2,r15
0a9872  shl r2,#0x1
0a9874  mov r14,[r2+#0x8880]
0a9878  mov r13,r12
0a987a  add r13,#0x2
0a987c  movb RL2,[r13]
0a987e  movbz r15,RL2
0a9880  shl r15,#0x4
0a9882  add r14,r15
0a9884  mov r15,r12
0a9886  add r15,#0x1
0a9888  movb RL2,[r15]
0a988a  movbz r2,RL2
0a988c  mov r3,r13
0a988e  movb RL3,[r3]
0a9890  movbz r3,RL3
0a9892  sub r2,r3
0a9894  add r2,#0x1
0a9896  mov r12,r2
0a9898  mov [-r0],r1
0a989a  mov [-r0],r15
0a989c  mov [-r0],r13
0a989e  mov [-r0],r12
0a98a0  mov r12,r14
0a98a2  movbz r13,RL1
0a98a4  mov r14,[r0]
0a98a6  calls 0x09c3f6
0a98aa  movbz r12,RL4
0a98ac  mov r13,[r0+]
0a98ae  sub r13,r12
0a98b0  mov r12,r13
0a98b2  mov r13,[r0+]
0a98b4  mov r15,[r0+]
0a98b6  add r0,#0x2
0a98b8  movb RL1,[r15]
0a98ba  movbz r14,RL1
0a98bc  movb RL1,[r13]
0a98be  movbz r15,RL1
0a98c0  add r15,r12
0a98c2  cmp r14,r15
0a98c4  jmpr cc_C,0x0a98d6
0a98c6  mov r1,r13
0a98c8  movb RL2,[r1]
0a98ca  movbz r13,RL2
0a98cc  add r13,r12
0a98ce  mov r2,r13
0a98d0  movb [r1],RL2
0a98d2  mov r12,#0x0
0a98d4  jmpr cc_UC,0x0a98dc
0a98d6  LAB_0a98d6: movb RL1,#0x0
0a98d8  movb [r13],RL1
0a98da  LAB_0a98da: mov r12,#0x1
0a98dc  LAB_0a98dc: mov r4,r12
0a98de  rets
*/
