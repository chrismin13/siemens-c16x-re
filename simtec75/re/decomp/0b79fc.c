// obd_freeze_frame_fill @ 0b79fc  (152 bytes)

/* Stores the snapshot (freeze frame) of a new fault: 8 live values into the fault slot at +0x10.
   Which values is listed in the fault's record (PID high bytes at +0x18, low bytes at +0x20), read
   through diag_pid_read 0cc570; 0xFE = value not available. Called from 0b7950 when a slot is taken
    */

void obd_freeze_frame_fill(ushort param_1,short param_2)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = 0;
  do {
    cVar2 = diag_pid_read(CONCAT11(*(undefined1 *)
                                    ((uint3)(*(short *)((uint3)(param_1 & 0x3fff) + 0x70000) + 0x18
                                             + uVar3 & 0x3fff) + 0x70000),
                                   *(undefined1 *)
                                    ((uint3)(*(short *)((uint3)(param_1 & 0x3fff) + 0x70000) + 0x20
                                             + uVar3 & 0x3fff) + 0x70000)),0xd1f8,2,0);
    if (cVar2 == '\x01') {
      *(ushort *)((uint3)(param_2 + uVar3 * 2 + 0x10 & 0x3fff) + 0x70000) = DAT_00d1f8 & 0xff;
    }
    else if (cVar2 == '\x02') {
      uVar1 = param_2 + 0x10 + uVar3 * 2;
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) = DAT_00d1f8 << 8;
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | DAT_00d1f8 >> 8;
    }
    else {
      *(undefined2 *)((uint3)(param_2 + uVar3 * 2 + 0x10 & 0x3fff) + 0x70000) = 0xfe;
    }
    uVar3 = uVar3 + 1;
  } while (uVar3 < 8);
  return;
}


/* ---- disassembly ----
0b79fc  mov [-r0],r6
0b79fe  mov r14,#0x0
0b7a00  LAB_0b7a00: mov [-r0],r12
0b7a02  mov [-r0],r13
0b7a04  mov [-r0],r14
0b7a06  mov r1,[r12]
0b7a08  add r1,#0x20
0b7a0c  add r1,r14
0b7a0e  movb RL1,[r1]
0b7a10  movbz r15,RL1
0b7a12  mov r1,[r12]
0b7a14  add r1,#0x18
0b7a18  add r1,r14
0b7a1a  movb RL1,[r1]
0b7a1c  movbz r12,RL1
0b7a1e  shl r12,#0x8
0b7a20  or r12,r15
0b7a22  mov r13,#0xd1f8
0b7a26  mov r14,#0x2
0b7a28  mov r15,#0x0
0b7a2a  calls 0x0cc570
0b7a2e  movb RL6,RL4
0b7a30  mov r14,[r0+]
0b7a32  mov r13,[r0+]
0b7a34  mov r12,[r0+]
0b7a36  cmpb RL6,#0x1
0b7a38  jmpr cc_EQ,0x0b7a40
0b7a3a  cmpb RL6,#0x2
0b7a3c  jmpr cc_EQ,0x0b7a56
0b7a3e  jmpr cc_UC,0x0b7a78
0b7a40  LAB_0b7a40: mov r6,0xd1f8
0b7a44  and r6,#0xff
0b7a48  mov r15,r14
0b7a4a  shl r15,#0x1
0b7a4c  mov r1,r13
0b7a4e  add r1,r15
0b7a50  mov [r1+#0x10],r6
0b7a54  jmpr cc_UC,0x0b7a88
0b7a56  LAB_0b7a56: mov r6,0xd1f8
0b7a5a  shl r6,#0x8
0b7a5c  mov r15,r13
0b7a5e  add r15,#0x10
0b7a62  mov r1,r14
0b7a64  shl r1,#0x1
0b7a66  add r15,r1
0b7a68  mov [r15],r6
0b7a6a  mov r6,[r15]
0b7a6c  mov r1,0xd1f8
0b7a70  shr r1,#0x8
0b7a72  or r6,r1
0b7a74  mov [r15],r6
0b7a76  jmpr cc_UC,0x0b7a88
0b7a78  LAB_0b7a78: mov r6,#0xfe
0b7a7c  mov r15,r14
0b7a7e  shl r15,#0x1
0b7a80  mov r1,r13
0b7a82  add r1,r15
0b7a84  mov [r1+#0x10],r6
0b7a88  LAB_0b7a88: add r14,#0x1
0b7a8a  cmp r14,#0x8
0b7a8e  jmpr cc_C,0x0b7a00
0b7a90  mov r6,[r0+]
0b7a92  rets
*/
