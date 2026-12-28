// diag_dtc_status_bitmap @ 0b7766  (112 bytes)

/* Data for $1A 3F 02: 16 bytes at R12 with one bit for every fault that is there right now. Reads
   the fault bits FD9E to FDAC (fault number = word x 16 + bit) and looks up the place of each bit
   in table 0x91248. Returns the length 16. Only caller 0b7f98 */

undefined2 diag_dtc_status_bitmap(short param_1)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  byte bVar5;
  
  bVar4 = 0;
  do {
    *(undefined1 *)((uint3)(param_1 + (ushort)bVar4 & 0x3fff) + 0x70000) = 0;
    bVar4 = bVar4 + 1;
  } while (bVar4 < 0x10);
  bVar4 = 0;
  do {
    uVar1 = (&v_flt_present_bits)[bVar4];
    if (uVar1 != 0) {
      bVar5 = 0;
      do {
        if ((uVar1 & 1 << (ushort)bVar5) != 0) {
          bVar2 = *(byte *)((uint3)((bVar4 & 0xf) * 0x10 + (ushort)bVar5) + 0x91248);
          uVar3 = param_1 + (ushort)(bVar2 >> 3);
          *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
               *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) | (byte)(1 << (ushort)(bVar2 & 7));
        }
        bVar5 = bVar5 + 1;
      } while (bVar5 < 0x10);
    }
    bVar4 = bVar4 + 1;
  } while (bVar4 < 8);
  return 0x10;
}


/* ---- disassembly ----
0b7766  mov [-r0],r6
0b7768  movb RL1,#0x0
0b776a  LAB_0b776a: movb RL6,#0x0
0b776c  movbz r13,RL1
0b776e  mov r14,r12
0b7770  add r14,r13
0b7772  movb [r14],RL6
0b7774  addb RL1,#0x1
0b7776  movbz r13,RL1
0b7778  cmp r13,#0x10
0b777c  jmpr cc_SLT,0x0b776a
0b777e  movb RL1,RL6
0b7780  LAB_0b7780: movbz r14,RL1
0b7782  shl r14,#0x1
0b7784  mov r13,[r14+#0xfd9e]
0b7788  jmpr cc_EQ,0x0b77c4
0b778a  movbz r6,RL1
0b778c  shl r6,#0x4
0b778e  movb RL2,#0x0
0b7790  LAB_0b7790: movbz r14,RL2
0b7792  mov r15,#0x1
0b7794  shl r15,r14
0b7796  mov r14,r13
0b7798  and r14,r15
0b779a  jmpr cc_EQ,0x0b77bc
0b779c  movbz r14,RL6
0b779e  movbz r15,RL2
0b77a0  add r14,r15
0b77a2  movb RL3,[r14+#0x9248]
0b77a6  movbz r4,RL3
0b77a8  shr r4,#0x3
0b77aa  mov r14,r12
0b77ac  add r14,r4
0b77ae  andb RL3,#0x7
0b77b0  movbz r15,RL3
0b77b2  mov r3,#0x1
0b77b4  shl r3,r15
0b77b6  movb RL4,[r14]
0b77b8  orb RL4,RL3
0b77ba  movb [r14],RL4
0b77bc  LAB_0b77bc: addb RL2,#0x1
0b77be  cmpb RL2,#0x10
0b77c2  jmpr cc_C,0x0b7790
0b77c4  LAB_0b77c4: addb RL1,#0x1
0b77c6  movbz r13,RL1
0b77c8  cmp r13,#0x8
0b77cc  jmpr cc_SLT,0x0b7780
0b77ce  movb RL4,#0x10
0b77d2  mov r6,[r0+]
0b77d4  rets
*/
