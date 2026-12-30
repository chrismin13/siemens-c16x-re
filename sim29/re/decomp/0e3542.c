// can2_hw_init @ 0e3542  (292 bytes)

/* CAN2 HW init at 0xEE00: CSR=0x074B, BTR=0x3601 (500 kbit/s @ 24 MHz: BRP=1, SJW=0, TSEG1=6,
   TSEG2=3, 12 tq), masks=0xFFFF, configures active msg objs from v_can2_obj_mask (0xE518) /
   v_can2_obj_ptrs (0xE51A), MCR 0x5599 rx / 0x55A5 tx, clears INIT (S75 09bbba) */

void can2_hw_init(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  byte bVar5;
  ushort uVar6;
  
  DAT_0f2e00 = 0x74b;
  DAT_0f2e02 = 0;
  DAT_0f2e04 = 0x3601;
  DAT_0f2e06 = 0xffff;
  DAT_0f2e08 = 0xffff;
  DAT_0f2e0a = 0xffff;
  DAT_0f2e0c = 0xffff;
  DAT_0f2e0e = 0xffff;
  uVar6 = 0xee10;
  for (bVar5 = 0; bVar5 < 0xf; bVar5 = bVar5 + 1) {
    uVar1 = DAT_00e518;
    if ((1 << (ushort)bVar5 & uVar1) == 0) {
      *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000) = 0x5555;
      *(undefined2 *)((uint3)(uVar6 + 2 & 0x3fff) + 0xf0000) = 0xffff;
      *(undefined2 *)((uint3)(uVar6 + 4 & 0x3fff) + 0xf0000) = 0xffff;
      *(undefined1 *)((uint3)(uVar6 + 6 & 0x3fff) + 0xf0000) = 0;
      can2_memcpy_thunk(uVar6 + 7,0x4358,8);
    }
    else {
      uVar1 = (&DAT_00e51a)[bVar5];
      sVar2 = *(short *)((uint3)(uVar1 + 6 & 0x3fff) + 0xf0000);
      uVar3 = sVar2 + 1;
      if (*(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) >> 1 == 0) {
        uVar4 = 0x5599;
      }
      else {
        uVar4 = 0x55a5;
      }
      *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000) = uVar4;
      *(undefined2 *)((uint3)(uVar6 + 2 & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
      *(ushort *)((uint3)(uVar6 + 4 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(uVar1 + 2 & 0x3fff) + 0xf0000) & 0xf8ff;
      *(char *)((uint3)(uVar6 + 6 & 0x3fff) + 0xf0000) =
           (char)(((ushort)*(byte *)((uint3)(sVar2 + 3U & 0x3fff) + 0xf0000) << 2 |
                   (ushort)(*(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) >> 1) << 1 |
                  (*(ushort *)((uint3)(uVar1 + 2 & 0x3fff) + 0xf0000) & 0x100) >> 6) << 2);
      can2_memcpy_thunk(uVar6 + 7,0x4358,8);
      (&v_can2_tx_q)[bVar5] = 0;
    }
    uVar6 = uVar6 + 0x10;
  }
  DAT_0f2e00 = DAT_0f2e00 & 0xfffe;
  return;
}


/* ---- disassembly ----
0e3542  mov [-r0],r9
0e3544  mov [-r0],r8
0e3546  mov [-r0],r7
0e3548  mov [-r0],r6
0e354a  sub r0,#0x2
0e354c  mov r9,#0xee00
0e3550  mov r4,#0x74b
0e3554  mov [r9],r4
0e3556  mov r9,#0xee02
0e355a  mov r4,#0x0
0e355c  mov [r9],r4
0e355e  mov r9,#0xee04
0e3562  mov r4,#0x3601
0e3566  mov [r9],r4
0e3568  mov r9,#0xee06
0e356c  mov r4,#0xffff
0e3570  mov [r9],r4
0e3572  mov r9,#0xee08
0e3576  mov [r9],r4
0e3578  mov r9,#0xee0a
0e357c  mov [r9],r4
0e357e  mov r9,#0xee0c
0e3582  mov [r9],r4
0e3584  mov r9,#0xee0e
0e3588  mov [r9],r4
0e358a  movb RL6,#0x0
0e358c  mov r8,#0xee10
0e3590  jmpr cc_UC,0x0e3648
0e3592  LAB_0e3592: movbz r4,RL6
0e3594  mov r5,#0x1
0e3596  shl r5,r4
0e3598  and r5,0xe518
0e359c  cmp r5,#0x0
0e359e  jmpr cc_EQ,0x0e361c
0e35a0  movbz r4,RL6
0e35a2  shl r4,#0x1
0e35a4  mov r7,[r4+#0xe51a]
0e35a8  mov r4,[r7+#0x6]
0e35ac  mov [r0],r4
0e35ae  mov r1,r4
0e35b0  add r1,#0x1
0e35b2  movb RL4,[r1]
0e35b4  movbz r4,RL4
0e35b6  shr r4,#0x1
0e35b8  cmpb RL4,#0x0
0e35ba  jmpr cc_EQ,0x0e35c4
0e35bc  jmpr cc_UC,0x0e35be
0e35be  LAB_0e35be: mov r4,#0x55a5
0e35c2  jmpr cc_UC,0x0e35c8
0e35c4  LAB_0e35c4: mov r4,#0x5599
0e35c8  LAB_0e35c8: mov [r8],r4
0e35ca  mov r4,[r7]
0e35cc  mov [r8+#0x2],r4
0e35d0  mov r2,r7
0e35d2  add r2,#0x2
0e35d4  mov r4,[r2]
0e35d6  and r4,#0xf8ff
0e35da  mov [r8+#0x4],r4
0e35de  mov r4,[r0]
0e35e0  movb RL5,[r4+#0x3]
0e35e4  movbz r5,RL5
0e35e6  shl r5,#0x2
0e35e8  movb RL4,[r1]
0e35ea  movbz r4,RL4
0e35ec  shr r4,#0x1
0e35ee  shl r4,#0x1
0e35f0  or r5,r4
0e35f2  mov r4,[r2]
0e35f4  and r4,#0x100
0e35f8  shr r4,#0x6
0e35fa  or r5,r4
0e35fc  shl r5,#0x2
0e35fe  movb [r8+#0x6],RL5
0e3602  mov r12,r8
0e3604  add r12,#0x7
0e3606  mov r13,#0x4358
0e360a  mov r14,#0x8
0e360c  calls 0x0e3afc
0e3610  mov r4,#0x0
0e3612  movbz r5,RL6
0e3614  shl r5,#0x1
0e3616  mov [r5+#0xd50c],r4
0e361a  jmpr cc_UC,0x0e3642
0e361c  LAB_0e361c: mov r4,#0x5555
0e3620  mov [r8],r4
0e3622  mov r4,#0xffff
0e3626  mov [r8+#0x2],r4
0e362a  mov [r8+#0x4],r4
0e362e  movb RL4,#0x0
0e3630  movb [r8+#0x6],RL4
0e3634  mov r12,r8
0e3636  add r12,#0x7
0e3638  mov r13,#0x4358
0e363c  mov r14,#0x8
0e363e  calls 0x0e3afc
0e3642  LAB_0e3642: add r8,#0x10
0e3646  addb RL6,#0x1
0e3648  LAB_0e3648: cmpb RL6,#0xf
0e364c  jmpr cc_C,0x0e3592
0e364e  mov r9,#0xee00
0e3652  mov r4,[r9]
0e3654  and r4,#0xfffe
0e3658  mov [r9],r4
0e365a  add r0,#0x2
0e365c  mov r6,[r0+]
0e365e  mov r7,[r0+]
0e3660  mov r8,[r0+]
0e3662  mov r9,[r0+]
0e3664  rets
*/
