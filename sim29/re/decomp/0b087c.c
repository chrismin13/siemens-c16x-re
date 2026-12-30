// obd_ff_buf_clear @ 0b087c  (86 bytes)

/* Clears all 10 x 32 B freeze-frame buffers (0xC656..C795) if arg==0xFF, else clears the 32 B
   buffer assigned to slot +9 (0xC3F3) */

void obd_ff_buf_clear(byte param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  if (param_1 == 0xff) {
    uVar3 = 0;
    do {
      uVar2 = 0;
      do {
        (&v_obd_ff_bufs)[uVar3 * 0x20 + uVar2] = 0;
        uVar2 = uVar2 + 1;
      } while (uVar2 < 0x20);
      uVar3 = uVar3 + 1;
    } while (uVar3 < 10);
  }
  else {
    bVar1 = (&UNK_00c3f3)[(ushort)param_1 * 10];
    uVar3 = 0;
    do {
      (&v_obd_ff_bufs)[(ushort)bVar1 * 0x20 + uVar3] = 0;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x20);
  }
  return;
}


/* ---- disassembly ----
0b087c  mov [-r0],r6
0b087e  mov r4,r12
0b0880  cmpb RL4,#0xff
0b0884  jmpr cc_NE,0x0b08a8
0b0886  mov r14,#0x0
0b0888  LAB_0b0888: mov r13,#0x0
0b088a  LAB_0b088a: movb RL4,#0x0
0b088c  mov r5,r14
0b088e  shl r5,#0x5
0b0890  add r5,r13
0b0892  movb [r5+#0xc656],RL4
0b0896  add r13,#0x1
0b0898  cmp r13,#0x20
0b089c  jmpr cc_C,0x0b088a
0b089e  add r14,#0x1
0b08a0  cmp r14,#0xa
0b08a4  jmpr cc_C,0x0b0888
0b08a6  jmpr cc_UC,0x0b08ce
0b08a8  LAB_0b08a8: mov r4,r12
0b08aa  movbz r4,RL4
0b08ac  mov r5,r4
0b08ae  shl r5,#0x2
0b08b0  add r5,r4
0b08b2  shl r5,#0x1
0b08b4  movb RL6,[r5+#0xc3f3]
0b08b8  mov r13,#0x0
0b08ba  LAB_0b08ba: movb RL4,#0x0
0b08bc  movbz r5,RL6
0b08be  shl r5,#0x5
0b08c0  add r5,r13
0b08c2  movb [r5+#0xc656],RL4
0b08c6  add r13,#0x1
0b08c8  cmp r13,#0x20
0b08cc  jmpr cc_C,0x0b08ba
0b08ce  LAB_0b08ce: mov r6,[r0+]
0b08d0  rets
*/
