// can2_tx_queue @ 09bd06  (128 bytes)

/* Queues a frame for a CAN2 message object: list head 0xE78E[], elements of 12 bytes (next, flags,
   8 data bytes, status 3 free / 4 sending / 5 waiting, identifier). An empty list starts sending at
   once, else the frame waits for the interrupt 0a2176 (09bd06) */

undefined1 can2_tx_queue(short param_1)

{
  short sVar1;
  ushort uVar2;
  ushort *puVar3;
  
  CC11IC = CC11IC & 0xffbf;
  puVar3 = *(ushort **)
            ((uint3)(*(short *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) + 8U & 0x3fff) + 0x70000);
  if (*(short *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) == 0) {
    *(undefined2 *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000);
    CC11IC = CC11IC | 0x40;
    uVar2 = *(ushort *)
             ((uint3)(*(short *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) + 4U & 0x3fff) + 0x70000)
    ;
    *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0xfaff;
    sVar1 = *(short *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000);
    can2_memcpy_thunk(uVar2 + 7,sVar1 + 3,8);
    if (*(char *)((uint3)(sVar1 + 2U & 0x3fff) + 0x70000) == '\x01') {
      *(undefined2 *)((uint3)(uVar2 + 2 & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(sVar1 + 0xcU & 0x3fff) + 0x70000);
      *(undefined2 *)((uint3)(uVar2 + 4 & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(sVar1 + 0xeU & 0x3fff) + 0x70000);
    }
    *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0xe7ff;
  }
  else {
    sVar1 = *(short *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000);
    while ((sVar1 != 0 &&
           (*(short *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) !=
            *(short *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000)))) {
      puVar3 = (ushort *)*puVar3;
      sVar1 = *(short *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000);
    }
    *(undefined2 *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000);
    CC11IC = CC11IC | 0x40;
  }
  return 0;
}


/* ---- disassembly ----
09bd06  extr #0x1
09bd08  bclr 0xff8e.0x6
09bd0a  mov r14,r12
09bd0c  add r14,#0x2
09bd0e  mov r15,[r14]
09bd10  mov r13,[r15+#0x8]
09bd14  mov r15,[r13]
09bd16  jmpr cc_EQ,0x09bd38
09bd18  mov r14,[r13]
09bd1a  jmpr cc_EQ,0x09bd2c
09bd1c  LAB_09bd1c: mov r14,[r13]
09bd1e  mov r15,[r12+#0x6]
09bd22  cmp r14,r15
09bd24  jmpr cc_EQ,0x09bd2c
09bd26  mov r13,[r13]
09bd28  mov r14,[r13]
09bd2a  jmpr cc_NE,0x09bd1c
09bd2c  LAB_09bd2c: mov r14,[r12+#0x6]
09bd30  mov [r13],r14
09bd32  extr #0x1
09bd34  bset 0xff8e.0x6
09bd36  jmpr cc_UC,0x09bd82
09bd38  LAB_09bd38: mov r15,r12
09bd3a  add r15,#0x6
09bd3c  mov r12,[r15]
09bd3e  mov [r13],r12
09bd40  extr #0x1
09bd42  bset 0xff8e.0x6
09bd44  mov r13,[r14]
09bd46  mov r12,[r13+#0x4]
09bd4a  mov r13,#0xfaff
09bd4e  mov [r12],r13
09bd50  mov r13,[r15]
09bd52  mov [-r0],r12
09bd54  mov [-r0],r13
09bd56  add r12,#0x7
09bd58  add r13,#0x3
09bd5a  mov r14,#0x8
09bd5c  calls 0x09bf64
09bd60  mov r13,[r0+]
09bd62  mov r12,[r0+]
09bd64  movb RL1,[r13+#0x2]
09bd68  cmpb RL1,#0x1
09bd6a  jmpr cc_NE,0x09bd7c
09bd6c  mov r14,[r13+#0xc]
09bd70  mov [r12+#0x2],r14
09bd74  mov r14,[r13+#0xe]
09bd78  mov [r12+#0x4],r14
09bd7c  LAB_09bd7c: mov r13,#0xe7ff
09bd80  mov [r12],r13
09bd82  LAB_09bd82: movb RL4,#0x0
09bd84  rets
*/
