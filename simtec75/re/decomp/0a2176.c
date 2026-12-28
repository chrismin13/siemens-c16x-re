// can2_isr @ 0a2176  (250 bytes)

/* Interrupt of CAN2 (0xEE00). Sent frame: marks its queue element free, notes it for the
   confirmation if asked (0xF7D8, 0xF7D6.0) and starts the next waiting frame. Received: list 0xF7DA
   and 0xF7D6.1. Bus-off: 0xF7D6.2, over: .3. Raises event 12 (0a2176) */

void can2_isr(void)

{
  short *psVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  bool bVar5;
  short sVar6;
  short sVar7;
  ushort unaff_r6;
  ushort uVar8;
  
  uVar8 = unaff_r6 & 0xfffd;
  bVar5 = false;
  while (uVar4 = (ushort)C2IR, uVar4 != 0) {
    if (uVar4 == 1) {
      if ((bool)((byte)uVar8 & 1 ^ (byte)PSW & 1)) {
        uVar4 = uVar8 & 1;
        uVar8 = C2CSR >> 0xf;
        bVar5 = true;
        if (uVar4 == 1) {
          DAT_00f7d6 = DAT_00f7d6 | 4;
        }
        else {
          DAT_00f7d6 = DAT_00f7d6 | 8;
        }
      }
    }
    else {
      sVar6 = uVar4 - 3;
      if (sVar6 < 0) {
        sVar6 = 0xe;
      }
      sVar2 = sVar6 * 0x10;
      uVar4 = sVar2 + 0xee10;
      *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 0xfffd;
      uVar3 = 0x8000 >> sVar6;
      if ((*(byte *)((uint3)(sVar2 + 0xee16U & 0x3fff) + 0x70000) & 8) == 0) {
        DAT_00f7d6 = DAT_00f7d6 | 2;
        DAT_00f7da = DAT_00f7da | uVar3;
        bVar5 = true;
      }
      else {
        psVar1 = *(short **)(sVar6 * 2 + -0x1872);
        if (psVar1 == (short *)0x0) {
          DAT_00f7d6 = DAT_00f7d6 | 1;
          DAT_00f7d8 = DAT_00f7d8 | uVar3;
          bVar5 = true;
        }
        else {
          *(undefined1 *)((uint3)((short)psVar1 + 0xbU & 0x3fff) + 0x70000) = 3;
          if ((*(byte *)((uint3)((ushort)(psVar1 + 1) & 0x3fff) + 0x70000) & 0x80) != 0) {
            DAT_00f7d6 = DAT_00f7d6 | 1;
            DAT_00f7d8 = DAT_00f7d8 | uVar3;
            bVar5 = true;
          }
          sVar7 = *psVar1;
          *(short *)(sVar6 * 2 + -0x1872) = sVar7;
          if (sVar7 != 0) {
            *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 0xfaff;
            *(undefined1 *)((uint3)(sVar7 + 0xbU & 0x3fff) + 0x70000) = 4;
            *(undefined1 *)((uint3)(sVar2 + 0xee17U & 0x3fff) + 0x70000) =
                 *(undefined1 *)(sVar7 + 3);
            *(undefined2 *)((uint3)(sVar2 + 0xee18U & 0x3fff) + 0x70000) =
                 *(undefined2 *)(sVar7 + 4);
            *(undefined2 *)((uint3)(sVar2 + 0xee1aU & 0x3fff) + 0x70000) =
                 *(undefined2 *)(sVar7 + 6);
            *(undefined2 *)((uint3)(sVar2 + 0xee1cU & 0x3fff) + 0x70000) =
                 *(undefined2 *)(sVar7 + 8);
            *(undefined1 *)((uint3)(sVar2 + 0xee1eU & 0x3fff) + 0x70000) =
                 *(undefined1 *)(sVar7 + 10);
            if ((*(byte *)((uint3)(sVar7 + 2U & 0x3fff) + 0x70000) & 1) != 0) {
              *(undefined2 *)((uint3)(sVar2 + 0xee12U & 0x3fff) + 0x70000) =
                   *(undefined2 *)(sVar7 + 0xc);
              *(undefined2 *)((uint3)(sVar2 + 0xee14U & 0x3fff) + 0x70000) =
                   *(undefined2 *)(sVar7 + 0xe);
            }
            *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 0xe7ff;
          }
        }
      }
    }
  }
  if (bVar5) {
    DAT_00f7d4 = 0;
    v_sched_evt_overrun =
         v_sched_evt_overrun & 0xefff | v_sched_evt_overrun & 0x1000 | v_sched_evt_pend & 0x1000;
    v_sched_evt_pend = v_sched_evt_pend & 0xefff | v_sched_evt_enable & 0x1000;
  }
  return;
}


/* ---- disassembly ----
0a2176  scxt 0xfe10,#0xf34c
0a217a  nop
0a217c  bclr r6.0x1
0a217e  LAB_0a217e: movbz r2,0xee02
0a2182  jmpr cc_EQ,0x0a225a
0a2184  cmp r2,#0x1
0a2186  jmpr cc_NE,0x0a21aa
0a2188  mov r0,0xee00
0a218c  bcmp r6.0x0,0xff10.0x0
0a2190  jmpr cc_NN,0x0a217e
0a2192  bset r6.0x1
0a2194  bmov r6.0x0,r0.0xf
0a2198  jmpr cc_NN,0x0a21a2
0a219a  movb RL1,#0x4
0a219c  orb 0xf7d6,RL1
0a21a0  jmpr cc_UC,0x0a217e
0a21a2  LAB_0a21a2: movb RL1,#0x8
0a21a4  orb 0xf7d6,RL1
0a21a8  jmpr cc_UC,0x0a217e
0a21aa  LAB_0a21aa: sub r2,#0x3
0a21ac  jmpr cc_NN,0x0a21b0
0a21ae  mov r2,#0xe
0a21b0  LAB_0a21b0: mov r3,r2
0a21b2  shl r3,#0x4
0a21b4  add r3,#0xee10
0a21b8  mov r0,#0xfffd
0a21bc  mov [r3],r0
0a21be  mov r4,#0x8000
0a21c2  shr r4,r2
0a21c4  movb RL0,[r3+#0x6]
0a21c8  jnb r0.0x3,0x0a224c
0a21cc  mov r0,r2
0a21ce  shl r0,#0x1
0a21d0  mov r5,[r0+#0xe78e]
0a21d4  jmpr cc_EQ,0x0a223e
0a21d6  movb RL1,#0x3
0a21d8  movb [r5+#0xb],RL1
0a21dc  movb RL1,[r5+#0x2]
0a21e0  jnb r1.0x7,0x0a21f0
0a21e4  movb RL1,#0x1
0a21e6  orb 0xf7d6,RL1
0a21ea  or 0xf7d8,r4
0a21ee  bset r6.0x1
0a21f0  LAB_0a21f0: mov r5,[r5]
0a21f2  mov [r0+#0xe78e],r5
0a21f6  jmpr cc_EQ,0x0a224a
0a21f8  mov r1,#0xfaff
0a21fc  mov [r3],r1
0a21fe  movb RL1,#0x4
0a2200  movb [r5+#0xb],RL1
0a2204  mov r1,r3
0a2206  add r1,#0x7
0a2208  mov r0,r5
0a220a  add r0,#0x3
0a220c  movb [r1],[r0+]
0a220e  add r1,#0x1
0a2210  mov [r1],[r0+]
0a2212  add r1,#0x2
0a2214  mov [r1],[r0+]
0a2216  caseD_41: add r1,#0x2
0a2218  mov [r1],[r0+]
0a221a  add r1,#0x2
0a221c  movb [r1],[r0+]
0a221e  movb RL1,[r5+#0x2]
0a2222  jnb r1.0x0,0x0a2236
0a2226  mov r1,[r0+#0x1]
0a222a  mov [r3+#0x2],r1
0a222e  mov r1,[r0+#0x3]
0a2232  mov [r3+#0x4],r1
0a2236  LAB_0a2236: mov r1,#0xe7ff
0a223a  mov [r3],r1
0a223c  jmpr cc_UC,0x0a224a
0a223e  LAB_0a223e: movb RL1,#0x1
0a2240  orb 0xf7d6,RL1
0a2244  or 0xf7d8,r4
0a2248  bset r6.0x1
0a224a  LAB_0a224a: jmpr cc_UC,0x0a217e
0a224c  LAB_0a224c: movb RL1,#0x2
0a224e  orb 0xf7d6,RL1
0a2252  or 0xf7da,r4
0a2256  bset r6.0x1
0a2258  jmpr cc_UC,0x0a217e
0a225a  LAB_0a225a: jnb r6.0x1,0x0a226c
0a225e  movb RL0,#0x0
0a2260  movb 0xf7d4,RL0
0a2264  bor 0xfdf8.0xc,0xfdf4.0xc
0a2268  bmov 0xfdf4.0xc,0xfdf6.0xc
0a226c  LAB_0a226c: pop 0xfe10
0a226e  reti
*/
