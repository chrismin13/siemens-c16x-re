// can_hw_init @ 099592  (520 bytes)

/* CAN controller init: CSR=0x074B (INIT+CCE), BTR=0x2701 = 500 kbit/s at 24 MHz,
   GMS/UGML/LGML=0xFFFF, UMLM 0xE0FF, message objects from table 0x933C2 (MCR 0x55A5/0x5595/0x5599),
   default data 0x93432 */

void can_hw_init(void)

{
  short *psVar1;
  bool bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined1 *puVar7;
  ushort uVar8;
  undefined1 auStack_14 [12];
  
  uVar5 = 0xb432;
  puVar7 = auStack_14;
  uVar4 = 8;
  do {
    uVar8 = uVar5 & 0x3fff;
    uVar5 = uVar5 + 1;
    *(undefined1 *)((uint3)((ushort)puVar7 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)uVar8 + 0x70000);
    puVar7 = puVar7 + 1;
    bVar2 = 1 < uVar4;
    uVar4 = uVar4 - 1;
  } while (bVar2);
  DAT_072f00 = 0x74b;
  DAT_072f02 = 0x100;
  DAT_072f04 = 0x2701;
  DAT_072f06 = 0xffff;
  DAT_072f08 = 0xffff;
  DAT_072f0a = 0xffff;
  DAT_072f0c = 0xe0ff;
  DAT_072f0e = 0;
  bVar3 = 1;
  uVar4 = 0xef10;
  do {
    if ((0x63ffU >> (ushort)(byte)(bVar3 - 1) & 1) == 0) {
      if (bVar3 == 0xd) {
        *(short *)((uint3)(uVar4 & 0x3fff) + 0x70000) = (short)&m_cam_ex_fl_warm_data;
        *(undefined1 *)((uint3)(uVar4 + 6 & 0x3fff) + 0x70000) = 8;
      }
      else {
        *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 0x5555;
        *(undefined1 *)((uint3)(uVar4 + 6 & 0x3fff) + 0x70000) = 0;
      }
      *(undefined2 *)((uint3)(uVar4 + 2 & 0x3fff) + 0x70000) = 0xffff;
      *(undefined2 *)((uint3)(uVar4 + 4 & 0x3fff) + 0x70000) = 0xffff;
    }
    else {
      psVar1 = *(short **)((uint3)bVar3 * 2 + 0x933c2);
      uVar5 = *(ushort *)((uint3)((ushort)(psVar1 + 2) & 0x3fff) + 0x70000);
      if ((*(byte *)((uint3)(uVar5 + 1 & 0x3fff) + 0x70000) & 2) == 0) {
        uVar6 = 0x5599;
      }
      else if (((*(char *)((uint3)((short)psVar1 + 7U & 0x3fff) + 0x70000) == '\0') &&
               (*(char *)((uint3)*(byte *)((uint3)(uVar5 & 0x3fff) + 0x70000) + 0x933e2) == -1)) &&
              (*(short *)((uint3)(uVar5 + 8 & 0x3fff) + 0x70000) == 0 &&
               *(short *)((uint3)(uVar5 + 10 & 0x3fff) + 0x70000) == 0)) {
        uVar6 = 0x5595;
      }
      else {
        uVar6 = SUB32(&m_cam_ex_fl_warm_data,0);
      }
      *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = uVar6;
      if ((*(ushort *)
            ((uint3)(*(short *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) + 2U & 0x3fff) + 0x70000
            ) & 0x8000) == 0) {
        uVar8 = *(ushort *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000);
        uVar8 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) & 0x3fff)
                          + 0x70000) << 0xd |
                *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000) >> 3 |
                *(short *)((uint3)(uVar8 + 2 & 0x3fff) + 0x70000) << 0xd;
      }
      else {
        uVar8 = *(ushort *)
                 ((uint3)(*(short *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) + 2U & 0x3fff) +
                 0x70000);
        uVar8 = (uVar8 & 0x1fff) >> 5 | uVar8 << 0xb |
                (*(ushort *)
                  ((uint3)(*(ushort *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) & 0x3fff) +
                  0x70000) & 0xe000) >> 5;
      }
      *(ushort *)((uint3)(uVar4 + 2 & 0x3fff) + 0x70000) = uVar8;
      if ((*(ushort *)
            ((uint3)(*(short *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) + 2U & 0x3fff) + 0x70000
            ) & 0x8000) == 0) {
        uVar8 = 0;
      }
      else {
        uVar8 = *(short *)((uint3)(*(ushort *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) & 0x3fff)
                          + 0x70000) << 0xb |
                (*(ushort *)
                  ((uint3)(*(ushort *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) & 0x3fff) +
                  0x70000) & 0x1fff) >> 5;
      }
      *(ushort *)((uint3)(uVar4 + 4 & 0x3fff) + 0x70000) = uVar8;
      *(byte *)((uint3)(uVar4 + 6 & 0x3fff) + 0x70000) =
           (*(char *)((uint3)(uVar5 + 3 & 0x3fff) + 0x70000) << 2 |
            (byte)(((short)(*(byte *)((uint3)(uVar5 + 1 & 0x3fff) + 0x70000) & 2) >> 1) << 1) |
           (byte)((ushort)*(undefined2 *)((uint3)(*psVar1 + 2U & 0x3fff) + 0x70000) >> 0xf)) << 2;
    }
    can_memcpy_thunk(uVar4 + 7,auStack_14,8);
    bVar3 = bVar3 + 1;
    uVar4 = uVar4 + 0x10;
  } while (bVar3 < 0x10);
  DAT_072f00 = DAT_072f00 & 0xfffe;
  return;
}


/* ---- disassembly ----
099592  mov [-r0],r9
099594  mov [-r0],r8
099596  mov [-r0],r7
099598  mov [-r0],r6
09959a  sub r0,#0xe
09959e  mov r12,#0xb432
0995a2  mov r13,#0x2
0995a4  add r13,r0
0995a6  mov r14,#0x8
0995a8  LAB_0995a8: movb [r13],[r12+]
0995aa  add r13,#0x1
0995ac  cmpd1 r14,#0x1
0995ae  jmpr cc_UGT,0x0995a8
0995b0  mov r12,#0xef00
0995b4  mov r8,#0x74b
0995b8  mov [r12],r8
0995ba  mov r12,#0xef02
0995be  mov r9,#0x100
0995c2  mov [r12],r9
0995c4  mov r12,#0xef04
0995c8  mov r6,#0x2701
0995cc  mov [r12],r6
0995ce  mov r12,#0xef06
0995d2  mov r7,#0xffff
0995d6  mov [r12],r7
0995d8  mov r12,#0xef08
0995dc  mov [r12],r7
0995de  mov r12,#0xef0a
0995e2  mov [r12],r7
0995e4  mov r12,#0xef0c
0995e8  mov r13,#0xe0ff
0995ec  mov [r12],r13
0995ee  mov r12,#0xef0e
0995f2  mov r14,#0x0
0995f4  mov [r12],r14
0995f6  movb RL6,#0x1
0995f8  mov r12,#0x63ff
0995fc  mov [r0],r12
0995fe  mov r8,#0xef10
099602  LAB_099602: movb RL7,RL6
099604  subb RL7,#0x1
099606  movbz r9,RL7
099608  mov r7,[r0]
09960a  shr r7,r9
09960c  jb r7.0x0,0x099614
099610  jmpa cc_UC,0x09973a
099614  LAB_099614: movbz r7,RL6
099616  shl r7,#0x1
099618  mov r9,[r7+#0xb3c2]
09961c  mov r7,[r9+#0x4]
099620  movb RL1,[r7+#0x1]
099624  jnb r1.0x1,0x099658
099628  movb RL1,[r9+#0x7]
09962c  jmpr cc_NE,0x09964c
09962e  movb RL1,[r7]
099630  movbz r12,RL1
099632  movb RL1,[r12+#0xb3e2]
099636  movbz r12,RL1
099638  cmp r12,#0xff
09963c  jmpr cc_NE,0x09964c
09963e  mov r12,r7
099640  add r12,#0x8
099644  mov r13,[r12+]
099646  mov r14,[r12]
099648  or r13,r14
09964a  jmpr cc_EQ,0x099652
09964c  LAB_09964c: mov r12,#0x55a5
099650  jmpr cc_UC,0x099656
099652  LAB_099652: mov r12,#0x5595
099656  LAB_099656: jmpr cc_UC,0x09965c
099658  LAB_099658: mov r12,#0x5599
09965c  LAB_09965c: mov [r8],r12
09965e  mov r12,[r9]
099660  mov r13,[r12+]
099662  mov r14,[r12]
099664  jnb r14.0xf,0x0996a6
099668  mov r12,[r9]
09966a  mov r13,[r12+]
09966c  mov r14,[r12]
09966e  and r13,#0x0
099670  and r14,#0x1fff
099674  mov r13,r14
099676  mov r14,0xff1c
09967a  mov [r0+#0xa],r13
09967e  mov [r0+#0xc],r14
099682  shr r13,#0x5
099684  mov r12,[r0+#0xa]
099688  shl r12,#0xb
09968a  or r13,r12
09968c  mov r12,[r9]
09968e  mov r15,[r12+]
099690  mov r1,[r12]
099692  and r15,#0xe000
099696  and r1,#0x0
099698  mov r12,r1
09969a  shr r15,#0x5
09969c  shr r1,#0x5
09969e  shl r12,#0xb
0996a0  or r15,r12
0996a2  or r13,r15
0996a4  jmpr cc_UC,0x0996c0
0996a6  LAB_0996a6: mov r12,[r9]
0996a8  mov r13,[r12+]
0996aa  mov r14,[r12]
0996ac  shl r13,#0xd
0996ae  mov r12,[r9]
0996b0  mov r14,[r12+]
0996b2  mov r15,[r12]
0996b4  mov r12,r15
0996b6  shr r14,#0x3
0996b8  shr r15,#0x3
0996ba  shl r12,#0xd
0996bc  or r14,r12
0996be  or r13,r14
0996c0  LAB_0996c0: mov [r8+#0x2],r13
0996c4  mov r12,[r9]
0996c6  mov r13,[r12+]
0996c8  mov r14,[r12]
0996ca  jnb r14.0xf,0x0996f4
0996ce  mov r12,[r9]
0996d0  mov r13,[r12+]
0996d2  mov r14,[r12]
0996d4  and r13,#0x1fff
0996d8  shl r13,#0xb
0996da  mov r12,[r9]
0996dc  mov r14,[r12+]
0996de  mov r15,[r12]
0996e0  and r14,#0x1fff
0996e4  and r15,#0x0
0996e6  mov r12,r15
0996e8  shr r14,#0x5
0996ea  shr r15,#0x5
0996ec  shl r12,#0xb
0996ee  or r14,r12
0996f0  or r13,r14
0996f2  jmpr cc_UC,0x0996f6
0996f4  LAB_0996f4: mov r13,#0x0
0996f6  LAB_0996f6: mov [r8+#0x4],r13
0996fa  movb RL1,[r7+#0x3]
0996fe  movbz r12,RL1
099700  shl r12,#0x2
099702  movb RL1,[r7+#0x1]
099706  and r1,#0x2
099708  ashr r1,#0x1
09970a  shl r1,#0x1
09970c  or r12,r1
09970e  mov r7,r12
099710  ashr r7,#0xf
099712  mov r9,[r9]
099714  mov r13,[r9+]
099716  mov r14,[r9]
099718  and r13,#0x0
09971a  and r14,#0x8000
09971e  mov r13,r14
099720  shr r13,#0xf
099722  mov r14,0xff1c
099726  or r12,r13
099728  or r7,r14
09972a  add r12,r12
09972c  addc r7,r7
09972e  add r12,r12
099730  addc r7,r7
099732  mov r1,r12
099734  movb [r8+#0x6],RL1
099738  jmpr cc_UC,0x099766
09973a  LAB_09973a: cmpb RL6,#0xd
09973e  jmpr cc_NE,0x09974e
099740  mov r9,#0x55a5
099744  mov [r8],r9
099746  movb RL7,#0x8
099748  movb [r8+#0x6],RL7
09974c  jmpr cc_UC,0x09975a
09974e  LAB_09974e: mov r9,#0x5555
099752  mov [r8],r9
099754  movb RL7,#0x0
099756  movb [r8+#0x6],RL7
09975a  LAB_09975a: mov r9,#0xffff
09975e  mov [r8+#0x2],r9
099762  mov [r8+#0x4],r9
099766  LAB_099766: mov r12,r8
099768  add r12,#0x7
09976a  mov r13,#0x2
09976c  add r13,r0
09976e  mov r14,#0x8
099770  calls 0x0997ca
099774  addb RL6,#0x1
099776  add r8,#0x10
09977a  cmpb RL6,#0xf
09977e  jmpa cc_ULE,0x099602
099782  mov r12,#0xef00
099786  mov r8,[r12]
099788  bclr r8.0x0
09978a  mov [r12],r8
09978c  add r0,#0xe
099790  mov r6,[r0+]
099792  mov r7,[r0+]
099794  mov r8,[r0+]
099796  mov r9,[r0+]
099798  rets
*/
