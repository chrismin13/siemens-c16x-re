// can2_isr @ 0ea91c  (256 bytes)

/* vec 0x41 XP1IC (bank 0xFBA8): CAN2 (0xEE00) OSEK-style ISR; TX queue 0xD50C, status 0xFB3E..44,
   raises OS event 8 (0xFD00.8); S75 0a2176 */

void can2_isr(void)

{
  short *psVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  ushort uVar6;
  undefined2 uVar7;
  bool bVar8;
  short sVar9;
  short sVar10;
  ushort unaff_r6;
  ushort uVar11;
  
  uVar11 = unaff_r6 & 0xfffd;
  bVar8 = false;
  while( true ) {
    bVar5 = C2IR;
    uVar4 = (ushort)bVar5;
    if (uVar4 == 0) break;
    if (uVar4 == 1) {
      uVar4 = C2CSR;
      uVar7 = PSW;
      if ((bool)((byte)uVar11 & 1 ^ (byte)uVar7 & 1)) {
        DAT_00fb3e = 0;
        uVar3 = uVar11 & 1;
        uVar11 = uVar4 >> 0xf;
        bVar8 = true;
        if (uVar3 == 1) {
          bVar5 = DAT_00fb40;
          DAT_00fb40 = bVar5 | 4;
        }
        else {
          bVar5 = DAT_00fb40;
          DAT_00fb40 = bVar5 | 8;
        }
      }
    }
    else {
      DAT_00fb3e = 0;
      sVar9 = uVar4 - 3;
      if (sVar9 < 0) {
        sVar9 = 0xe;
      }
      uVar3 = 0x8000 >> sVar9;
      sVar2 = sVar9 * 0x10;
      uVar4 = sVar2 + 0xee10;
      *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0xfffd;
      if ((*(byte *)((uint3)(sVar2 + 0xee16U & 0x3fff) + 0xf0000) & 8) == 0) {
        bVar5 = DAT_00fb40;
        DAT_00fb40 = bVar5 | 2;
        uVar4 = DAT_00fb44;
        DAT_00fb44 = uVar4 | uVar3;
        bVar8 = true;
      }
      else {
        psVar1 = *(short **)(sVar9 * 2 + -0x2af4);
        if (psVar1 == (short *)0x0) {
          bVar5 = DAT_00fb40;
          DAT_00fb40 = bVar5 | 1;
          uVar4 = DAT_00fb42;
          DAT_00fb42 = uVar4 | uVar3;
          bVar8 = true;
        }
        else {
          *(undefined1 *)((uint3)((short)psVar1 + 0xbU & 0x3fff) + 0xf0000) = 3;
          if ((*(byte *)((uint3)((ushort)(psVar1 + 1) & 0x3fff) + 0xf0000) & 0x80) != 0) {
            bVar5 = DAT_00fb40;
            DAT_00fb40 = bVar5 | 1;
            uVar6 = DAT_00fb42;
            DAT_00fb42 = uVar6 | uVar3;
            bVar8 = true;
          }
          sVar10 = *psVar1;
          *(short *)(sVar9 * 2 + -0x2af4) = sVar10;
          if (sVar10 != 0) {
            *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0xfaff;
            *(undefined1 *)((uint3)(sVar10 + 0xbU & 0x3fff) + 0xf0000) = 4;
            *(undefined1 *)((uint3)(sVar2 + 0xee17U & 0x3fff) + 0xf0000) =
                 *(undefined1 *)(sVar10 + 3);
            *(undefined2 *)((uint3)(sVar2 + 0xee18U & 0x3fff) + 0xf0000) =
                 *(undefined2 *)(sVar10 + 4);
            *(undefined2 *)((uint3)(sVar2 + 0xee1aU & 0x3fff) + 0xf0000) =
                 *(undefined2 *)(sVar10 + 6);
            *(undefined2 *)((uint3)(sVar2 + 0xee1cU & 0x3fff) + 0xf0000) =
                 *(undefined2 *)(sVar10 + 8);
            *(undefined1 *)((uint3)(sVar2 + 0xee1eU & 0x3fff) + 0xf0000) =
                 *(undefined1 *)(sVar10 + 10);
            if ((*(byte *)((uint3)(sVar10 + 2U & 0x3fff) + 0xf0000) & 1) != 0) {
              *(undefined2 *)((uint3)(sVar2 + 0xee12U & 0x3fff) + 0xf0000) =
                   *(undefined2 *)(sVar10 + 0xc);
              *(undefined2 *)((uint3)(sVar2 + 0xee14U & 0x3fff) + 0xf0000) =
                   *(undefined2 *)(sVar10 + 0xe);
            }
            *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0xe7ff;
          }
        }
      }
    }
  }
  if (bVar8) {
    uVar4 = v_sched_evt_ovf;
    uVar11 = v_os_event_pend;
    uVar3 = v_sched_evt_ovf;
    v_sched_evt_ovf = uVar3 & 0xfeff | uVar4 & 0x100 | uVar11 & 0x100;
    uVar7 = v_os_event_pend;
    uVar4 = v_sched_evt_en;
    uVar11 = v_os_event_pend;
    v_os_event_pend = uVar11 & 0xfeff | uVar4 & 0x100;
  }
  return;
}


/* ---- disassembly ----
0ea91c  scxt 0xfe10,#0xfba8
0ea920  nop
0ea922  bclr r6.0x1
0ea924  LAB_0ea924: movbz r2,0xee02
0ea928  jmpr cc_EQ,0x0eaa0c
0ea92a  cmp r2,#0x1
0ea92c  jmpr cc_NE,0x0ea956
0ea92e  mov r0,0xee00
0ea932  bcmp r6.0x0,0xff10.0x0
0ea936  jmpr cc_NN,0x0ea924
0ea938  bset r6.0x1
0ea93a  movb RL1,#0x0
0ea93c  movb 0xfb3e,RL1
0ea940  bmov r6.0x0,r0.0xf
0ea944  jmpr cc_NN,0x0ea94e
0ea946  movb RL1,#0x4
0ea948  orb 0xfb40,RL1
0ea94c  jmpr cc_UC,0x0ea924
0ea94e  LAB_0ea94e: movb RL1,#0x8
0ea950  orb 0xfb40,RL1
0ea954  jmpr cc_UC,0x0ea924
0ea956  LAB_0ea956: movb RL0,#0x0
0ea958  movb 0xfb3e,RL0
0ea95c  sub r2,#0x3
0ea95e  jmpr cc_NN,0x0ea962
0ea960  mov r2,#0xe
0ea962  LAB_0ea962: mov r4,#0x8000
0ea966  shr r4,r2
0ea968  mov r3,r2
0ea96a  shl r3,#0x4
0ea96c  add r3,#0xee10
0ea970  mov r0,#0xfffd
0ea974  mov [r3],r0
0ea976  movb RL0,[r3+#0x6]
0ea97a  jnb r0.0x3,0x0ea9fe
0ea97e  mov r0,r2
0ea980  shl r0,#0x1
0ea982  mov r5,[r0+#0xd50c]
0ea986  jmpr cc_EQ,0x0ea9f0
0ea988  movb RL1,#0x3
0ea98a  movb [r5+#0xb],RL1
0ea98e  movb RL1,[r5+#0x2]
0ea992  jnb r1.0x7,0x0ea9a2
0ea996  movb RL1,#0x1
0ea998  orb 0xfb40,RL1
0ea99c  or 0xfb42,r4
0ea9a0  bset r6.0x1
0ea9a2  LAB_0ea9a2: mov r5,[r5]
0ea9a4  mov [r0+#0xd50c],r5
0ea9a8  jmpr cc_EQ,0x0ea9fc
0ea9aa  mov r1,#0xfaff
0ea9ae  mov [r3],r1
0ea9b0  movb RL1,#0x4
0ea9b2  movb [r5+#0xb],RL1
0ea9b6  mov r1,r3
0ea9b8  add r1,#0x7
0ea9ba  mov r0,r5
0ea9bc  add r0,#0x3
0ea9be  movb [r1],[r0+]
0ea9c0  add r1,#0x1
0ea9c2  mov [r1],[r0+]
0ea9c4  add r1,#0x2
0ea9c6  mov [r1],[r0+]
0ea9c8  add r1,#0x2
0ea9ca  mov [r1],[r0+]
0ea9cc  add r1,#0x2
0ea9ce  movb [r1],[r0+]
0ea9d0  movb RL1,[r5+#0x2]
0ea9d4  jnb r1.0x0,0x0ea9e8
0ea9d8  mov r1,[r0+#0x1]
0ea9dc  mov [r3+#0x2],r1
0ea9e0  mov r1,[r0+#0x3]
0ea9e4  mov [r3+#0x4],r1
0ea9e8  LAB_0ea9e8: mov r1,#0xe7ff
0ea9ec  mov [r3],r1
0ea9ee  jmpr cc_UC,0x0ea9fc
0ea9f0  LAB_0ea9f0: movb RL1,#0x1
0ea9f2  orb 0xfb40,RL1
0ea9f6  or 0xfb42,r4
0ea9fa  bset r6.0x1
0ea9fc  LAB_0ea9fc: jmpr cc_UC,0x0ea924
0ea9fe  LAB_0ea9fe: movb RL1,#0x2
0eaa00  orb 0xfb40,RL1
0eaa04  or 0xfb44,r4
0eaa08  bset r6.0x1
0eaa0a  jmpr cc_UC,0x0ea924
0eaa0c  LAB_0eaa0c: jnb r6.0x1,0x0eaa18
0eaa10  bor 0xfd04.0x8,0xfd00.0x8
0eaa14  bmov 0xfd00.0x8,0xfd02.0x8
0eaa18  LAB_0eaa18: pop 0xfe10
0eaa1a  reti
*/
