// can_hw_init @ 0e57c0  (580 bytes)

/* CAN1 HW init at 0xEF00: CSR=0x074B, BTR=0x1841 (500 kbit/s @ 24 MHz: BRP=1, SJW=1, TSEG1=8,
   TSEG2=1, 12 tq), masks=0xFFFF/0xE0FF, MO1 shared TX (MCR 0x55A5), MO2..MO15 from table 0x90698
   (0x90388 IDs), default data 0x9071A, clears INIT (S75 099592) */

void can_hw_init(void)

{
  ushort uVar1;
  bool bVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined1 *puVar6;
  byte bVar7;
  ushort uVar8;
  undefined1 auStack_12 [10];
  
  uVar3 = 0x471a;
  puVar6 = auStack_12;
  uVar8 = 8;
  do {
    uVar1 = uVar3 & 0x3fff;
    uVar3 = uVar3 + 1;
    *(undefined1 *)((uint3)((ushort)puVar6 & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)uVar1 + 0xf0000);
    puVar6 = puVar6 + 1;
    bVar2 = 1 < uVar8;
    uVar8 = uVar8 - 1;
  } while (bVar2);
  DAT_0f2f00 = 0x74b;
  DAT_0f2f02 = 0;
  DAT_0f2f04 = SUB32(&c_cool_thst_ect_mid,0);
  DAT_0f2f06 = 0xffff;
  DAT_0f2f08 = 0xffff;
  DAT_0f2f0a = 0xffff;
  DAT_0f2f0c = 0xe0ff;
  DAT_0f2f0e = 0;
  uVar8 = 0xef10;
  for (bVar7 = 1; bVar7 < 0x10; bVar7 = bVar7 + 1) {
    if ((0x7ffeU >> (ushort)(byte)(bVar7 - 1) & 1) == 0) {
      if (bVar7 == 1) {
        *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0x55a5;
        *(undefined1 *)((uint3)(uVar8 + 6 & 0x3fff) + 0xf0000) = 8;
      }
      else {
        *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0x5555;
        *(undefined1 *)((uint3)(uVar8 + 6 & 0x3fff) + 0xf0000) = 0;
      }
      *(undefined2 *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) = 0xffff;
      *(undefined2 *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) = 0xffff;
    }
    else {
      uVar3 = *(ushort *)((uint3)bVar7 * 2 + 0x90698);
      uVar1 = *(ushort *)((uint3)(uVar3 + 4 & 0x3fff) + 0xf0000);
      if ((*(byte *)((uint3)(uVar1 + 1 & 0x3fff) + 0xf0000) & 2) == 2) {
        if (((*(char *)((uint3)(uVar3 + 7 & 0x3fff) + 0xf0000) == '\0') &&
            (*(char *)((uint3)*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + 0x906b8) == -1)) &&
           (*(short *)((uint3)(uVar1 + 10 & 0x3fff) + 0xf0000) == 0 &&
            *(short *)((uint3)(uVar1 + 0xc & 0x3fff) + 0xf0000) == 0)) {
          uVar4 = 0x5595;
        }
        else {
          uVar4 = 0x55a5;
        }
      }
      else {
        uVar4 = 0x5599;
      }
      *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = uVar4;
      if ((*(ushort *)
            ((uint3)(*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) + 2U & 0x3fff) + 0xf0000) &
          0x8000) == 0) {
        uVar5 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        uVar5 = *(short *)((uint3)(*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x3fff) +
                          0xf0000) << 0xd |
                *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000) >> 3 |
                *(short *)((uint3)(uVar5 + 2 & 0x3fff) + 0xf0000) << 0xd;
      }
      else {
        uVar5 = (*(ushort *)
                  ((uint3)(*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) + 2U & 0x3fff) + 0xf0000) &
                0x1fff) >> 5 |
                *(short *)((uint3)(*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
                          0xf0000) << 0xb |
                (*(ushort *)
                  ((uint3)(*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) &
                0xe000) >> 5;
      }
      *(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) = uVar5;
      if ((*(ushort *)
            ((uint3)(*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) + 2U & 0x3fff) + 0xf0000) &
          0x8000) == 0) {
        uVar5 = 0;
      }
      else {
        uVar5 = *(short *)((uint3)(*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x3fff) +
                          0xf0000) << 0xb |
                (*(ushort *)
                  ((uint3)(*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) &
                0x1fff) >> 5;
      }
      *(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) = uVar5;
      *(byte *)((uint3)(uVar8 + 6 & 0x3fff) + 0xf0000) =
           (*(char *)((uint3)(uVar1 + 5 & 0x3fff) + 0xf0000) << 2 |
            (byte)(((short)(*(byte *)((uint3)(uVar1 + 1 & 0x3fff) + 0xf0000) & 2) >> 1) << 1) |
           (byte)((ushort)*(undefined2 *)
                           ((uint3)(*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) + 2U & 0x3fff) +
                           0xf0000) >> 0xf)) << 2;
    }
    can_memcpy_thunk(uVar8 + 7,auStack_12,8);
    uVar8 = uVar8 + 0x10;
  }
  DAT_0f2f00 = DAT_0f2f00 & 0xfffe;
  return;
}


/* ---- disassembly ----
0e57c0  mov [-r0],r9
0e57c2  mov [-r0],r8
0e57c4  mov [-r0],r7
0e57c6  mov [-r0],r6
0e57c8  sub r0,#0xc
0e57cc  mov r4,#0x471a
0e57d0  mov r5,#0x2
0e57d2  add r5,r0
0e57d4  mov r2,#0x8
0e57d6  LAB_0e57d6: movb [r5],[r4+]
0e57d8  add r5,#0x1
0e57da  cmpd1 r2,#0x1
0e57dc  jmpr cc_UGT,0x0e57d6
0e57de  mov r9,#0xef00
0e57e2  mov r4,#0x74b
0e57e6  mov [r9],r4
0e57e8  mov r9,#0xef02
0e57ec  mov r4,#0x0
0e57ee  mov [r9],r4
0e57f0  mov r9,#0xef04
0e57f4  mov r4,#0x1841
0e57f8  mov [r9],r4
0e57fa  mov r9,#0xef06
0e57fe  mov r4,#0xffff
0e5802  mov [r9],r4
0e5804  mov r9,#0xef08
0e5808  mov [r9],r4
0e580a  mov r9,#0xef0a
0e580e  mov [r9],r4
0e5810  mov r9,#0xef0c
0e5814  mov r4,#0xe0ff
0e5818  mov [r9],r4
0e581a  mov r9,#0xef0e
0e581e  mov r4,#0x0
0e5820  mov [r9],r4
0e5822  movb RL6,#0x1
0e5824  mov r4,#0x7ffe
0e5828  mov [r0+#0xa],r4
0e582c  mov r8,#0xef10
0e5830  jmpa cc_UC,0x0e59e2
0e5834  LAB_0e5834: movb RL4,RL6
0e5836  subb RL4,#0x1
0e5838  movbz r4,RL4
0e583a  mov r5,[r0+#0xa]
0e583e  shr r5,r4
0e5840  and r5,#0x1
0e5842  cmp r5,#0x0
0e5844  jmpa cc_EQ,0x0e59a4
0e5848  movbz r4,RL6
0e584a  shl r4,#0x1
0e584c  mov r7,[r4+#0x4698]
0e5850  mov r4,[r7+#0x4]
0e5854  mov [r0],r4
0e5856  mov r1,r4
0e5858  add r1,#0x1
0e585a  movb RL4,[r1]
0e585c  movbz r4,RL4
0e585e  and r4,#0x2
0e5860  cmp r4,#0x2
0e5862  jmpr cc_NE,0x0e58a2
0e5864  jmpr cc_UC,0x0e5866
0e5866  LAB_0e5866: movb RL4,[r7+#0x7]
0e586a  cmpb RL4,#0x0
0e586c  jmpr cc_NE,0x0e5896
0e586e  jmpr cc_UC,0x0e5870
0e5870  LAB_0e5870: mov r4,[r0]
0e5872  movb RL5,[r4]
0e5874  movbz r5,RL5
0e5876  movb RL4,[r5+#0x46b8]
0e587a  movbz r4,RL4
0e587c  cmp r4,#0xff
0e5880  jmpr cc_NE,0x0e5896
0e5882  jmpr cc_UC,0x0e5884
0e5884  LAB_0e5884: mov r4,[r0]
0e5886  add r4,#0xa
0e588a  mov r10,[r4+]
0e588c  mov r11,[r4]
0e588e  mov r4,r10
0e5890  or r4,r11
0e5892  jmpr cc_NE,0x0e5896
0e5894  jmpr cc_UC,0x0e589c
0e5896  LAB_0e5896: mov r4,#0x55a5
0e589a  jmpr cc_UC,0x0e58a0
0e589c  LAB_0e589c: mov r4,#0x5595
0e58a0  LAB_0e58a0: jmpr cc_UC,0x0e58a6
0e58a2  LAB_0e58a2: mov r4,#0x5599
0e58a6  LAB_0e58a6: mov [r8],r4
0e58a8  mov r4,[r7]
0e58aa  mov r10,[r4+]
0e58ac  mov r11,[r4]
0e58ae  and r10,#0x0
0e58b0  and r11,#0x8000
0e58b4  mov r4,r10
0e58b6  or r4,r11
0e58b8  jmpr cc_EQ,0x0e58bc
0e58ba  jmpr cc_UC,0x0e58d8
0e58bc  LAB_0e58bc: mov r4,[r7]
0e58be  mov r10,[r4+]
0e58c0  mov r11,[r4]
0e58c2  shl r10,#0xd
0e58c4  mov r4,[r7]
0e58c6  mov r2,[r4+]
0e58c8  mov r3,[r4]
0e58ca  mov r4,r3
0e58cc  shr r2,#0x3
0e58ce  shr r3,#0x3
0e58d0  shl r4,#0xd
0e58d2  or r2,r4
0e58d4  or r10,r2
0e58d6  jmpr cc_UC,0x0e591a
0e58d8  LAB_0e58d8: mov r4,[r7]
0e58da  mov r10,[r4+]
0e58dc  mov r11,[r4]
0e58de  and r10,#0x0
0e58e0  and r11,#0x1fff
0e58e4  mov r10,r11
0e58e6  mov r11,0xff1c
0e58ea  shr r10,#0x5
0e58ec  mov r4,[r7]
0e58ee  mov r2,[r4+]
0e58f0  mov r3,[r4]
0e58f2  and r2,#0x0
0e58f4  and r3,#0x1fff
0e58f8  mov r2,r3
0e58fa  mov r3,0xff1c
0e58fe  shl r2,#0xb
0e5900  or r10,r2
0e5902  mov r4,[r7]
0e5904  mov r2,[r4+]
0e5906  mov r3,[r4]
0e5908  and r2,#0xe000
0e590c  and r3,#0x0
0e590e  mov r4,r3
0e5910  shr r2,#0x5
0e5912  shr r3,#0x5
0e5914  shl r4,#0xb
0e5916  or r2,r4
0e5918  or r10,r2
0e591a  LAB_0e591a: mov [r8+#0x2],r10
0e591e  mov r4,[r7]
0e5920  mov r10,[r4+]
0e5922  mov r11,[r4]
0e5924  and r10,#0x0
0e5926  and r11,#0x8000
0e592a  mov r4,r10
0e592c  or r4,r11
0e592e  jmpr cc_EQ,0x0e5932
0e5930  jmpr cc_UC,0x0e5936
0e5932  LAB_0e5932: mov r4,#0x0
0e5934  jmpr cc_UC,0x0e595c
0e5936  LAB_0e5936: mov r4,[r7]
0e5938  mov r10,[r4+]
0e593a  mov r11,[r4]
0e593c  mov r4,r10
0e593e  and r4,#0x1fff
0e5942  shl r4,#0xb
0e5944  mov r5,[r7]
0e5946  mov r10,[r5+]
0e5948  mov r11,[r5]
0e594a  and r10,#0x1fff
0e594e  and r11,#0x0
0e5950  mov r5,r11
0e5952  shr r10,#0x5
0e5954  shr r11,#0x5
0e5956  shl r5,#0xb
0e5958  or r10,r5
0e595a  or r4,r10
0e595c  LAB_0e595c: mov [r8+#0x4],r4
0e5960  mov r4,[r0]
0e5962  movb RL5,[r4+#0x5]
0e5966  movbz r5,RL5
0e5968  shl r5,#0x2
0e596a  movb RL4,[r1]
0e596c  movbz r4,RL4
0e596e  and r4,#0x2
0e5970  ashr r4,#0x1
0e5972  shl r4,#0x1
0e5974  or r5,r4
0e5976  mov r10,r5
0e5978  mov r11,r10
0e597a  ashr r11,#0xf
0e597c  mov r4,[r7]
0e597e  mov r2,[r4+]
0e5980  mov r3,[r4]
0e5982  and r2,#0x0
0e5984  and r3,#0x8000
0e5988  mov r2,r3
0e598a  shr r2,#0xf
0e598c  mov r3,0xff1c
0e5990  or r10,r2
0e5992  or r11,r3
0e5994  add r10,r10
0e5996  addc r11,r11
0e5998  add r10,r10
0e599a  addc r11,r11
0e599c  mov r4,r10
0e599e  movb [r8+#0x6],RL4
0e59a2  jmpr cc_UC,0x0e59ce
0e59a4  LAB_0e59a4: cmpb RL6,#0x1
0e59a6  jmpr cc_NE,0x0e59b6
0e59a8  mov r4,#0x55a5
0e59ac  mov [r8],r4
0e59ae  movb RL4,#0x8
0e59b0  movb [r8+#0x6],RL4
0e59b4  jmpr cc_UC,0x0e59c2
0e59b6  LAB_0e59b6: mov r4,#0x5555
0e59ba  mov [r8],r4
0e59bc  movb RL4,#0x0
0e59be  movb [r8+#0x6],RL4
0e59c2  LAB_0e59c2: mov r4,#0xffff
0e59c6  mov [r8+#0x2],r4
0e59ca  mov [r8+#0x4],r4
0e59ce  LAB_0e59ce: mov r12,r8
0e59d0  add r12,#0x7
0e59d2  mov r13,#0x2
0e59d4  add r13,r0
0e59d6  mov r14,#0x8
0e59d8  calls 0x0e5a40
0e59dc  addb RL6,#0x1
0e59de  add r8,#0x10
0e59e2  LAB_0e59e2: cmpb RL6,#0xf
0e59e6  jmpa cc_ULE,0x0e5834
0e59ea  mov r9,#0xef00
0e59ee  mov r4,[r9]
0e59f0  and r4,#0xfffe
0e59f4  mov [r9],r4
0e59f6  add r0,#0xc
0e59fa  mov r6,[r0+]
0e59fc  mov r7,[r0+]
0e59fe  mov r8,[r0+]
0e5a00  mov r9,[r0+]
0e5a02  rets
*/
