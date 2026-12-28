// obd_simcond_sync_state @ 0c978c  (212 bytes)

/* merges status bits of the 3 misfire sub-records (0xE1FA/E212/E22A) or fuel-system record (0xE242)
   into main v_flt_id_state[id] */

void obd_simcond_sync_state(byte param_1)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  byte bVar6;
  
  if (param_1 < 6) {
    uVar3 = (ushort)*(byte *)((uint3)param_1 + 0x91fa2) * 2 + 0xe24e;
    bVar5 = *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000);
    if (param_1 < 4) {
      uVar4 = (ushort)param_1 * 6;
      bVar1 = *(byte *)((uint3)uVar4 + 0xe1fe);
      bVar2 = *(byte *)((uint3)uVar4 + 0xe216);
      bVar6 = *(byte *)((uint3)uVar4 + 0xe22e) & 3;
      if (bVar6 < (bVar2 & 3)) {
        bVar6 = bVar2 & 3;
      }
      if (bVar6 <= (bVar1 & 3)) {
        bVar6 = bVar1 & 3;
      }
      if ((bVar5 & 3) != bVar6) {
        bVar1 = bVar1 | bVar2 | *(byte *)((uint3)uVar4 + 0xe22e);
        if ((v_idle_revlim_flags & 0x8000) == 0) {
          bVar5 = bVar5 & 0x20 | bVar6 | bVar1 & 4 | bVar1 & 8 | bVar1 & 0x10 | bVar1 & 0x40;
        }
        else {
          bVar5 = bVar5 & 0xa0 | bVar6 | bVar1 & 4 | bVar1 & 8 | bVar1 & 0x10 | bVar1 & 0x40 | 0x80;
        }
      }
    }
    else if ((v_idle_revlim_flags & 0x8000) == 0) {
      bVar5 = (&DAT_00e246)[(ushort)(byte)(param_1 - 4) * 6] & 0x7f;
    }
    else {
      bVar5 = (&DAT_00e246)[(ushort)(byte)(param_1 - 4) * 6] | 0x80;
    }
    *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) = bVar5 | 0x20;
  }
  return;
}


/* ---- disassembly ----
0c978c  mov [-r0],r7
0c978e  mov [-r0],r6
0c9790  mov r2,r12
0c9792  movbz r12,RL2
0c9794  cmp r12,#0x6
0c9796  jmpa cc_SGE,0x0c985a
0c979a  movbz r12,RL2
0c979c  movb RL1,[r12+#0x9fa2]
0c97a0  mov r13,#0xe24e
0c97a4  movbz r12,RL1
0c97a6  shl r12,#0x1
0c97a8  add r13,r12
0c97aa  movb RL1,[r13]
0c97ac  cmpb RL2,#0x4
0c97ae  jmpa cc_NC,0x0c982e
0c97b2  movbz r12,RL2
0c97b4  mov r14,r12
0c97b6  shl r12,#0x2
0c97b8  sub r12,r14
0c97ba  shl r12,#0x1
0c97bc  movb RL3,[r12+#0xe1fe]
0c97c0  movb RL6,[r12+#0xe216]
0c97c4  movb RL7,[r12+#0xe22e]
0c97c8  movb RL2,RL7
0c97ca  andb RL2,#0x3
0c97cc  movb RL4,RL6
0c97ce  and r4,#0x3
0c97d0  movbz r12,RL2
0c97d2  cmp r4,r12
0c97d4  jmpr cc_SLE,0x0c97da
0c97d6  movb RL2,RL6
0c97d8  andb RL2,#0x3
0c97da  LAB_0c97da: movb RL4,RL3
0c97dc  and r4,#0x3
0c97de  movbz r12,RL2
0c97e0  cmp r4,r12
0c97e2  jmpr cc_SLT,0x0c97e8
0c97e4  movb RL2,RL3
0c97e6  andb RL2,#0x3
0c97e8  LAB_0c97e8: movb RL4,RL1
0c97ea  and r4,#0x3
0c97ec  movbz r12,RL2
0c97ee  cmp r4,r12
0c97f0  jmpr cc_EQ,0x0c9856
0c97f2  andb RL1,#0xfc
0c97f6  orb RL1,RL2
0c97f8  movb RL2,RL3
0c97fa  orb RL2,RL6
0c97fc  orb RL2,RL7
0c97fe  movb RL6,RL2
0c9800  andb RL6,#0x4
0c9802  bclr r1.0x2
0c9804  orb RL1,RL6
0c9806  movb RL6,RL2
0c9808  andb RL6,#0x8
0c980c  bclr r1.0x3
0c980e  orb RL1,RL6
0c9810  movb RL6,RL2
0c9812  andb RL6,#0x10
0c9816  bclr r1.0x4
0c9818  orb RL1,RL6
0c981a  andb RL2,#0x40
0c981e  bclr r1.0x6
0c9820  orb RL1,RL2
0c9822  jnb 0xfd5e.0xf,0x0c982a
0c9826  bset r1.0x7
0c9828  jmpr cc_UC,0x0c9856
0c982a  LAB_0c982a: bclr r1.0x7
0c982c  jmpr cc_UC,0x0c9856
0c982e  LAB_0c982e: subb RL2,#0x4
0c9830  jnb 0xfd5e.0xf,0x0c9846
0c9834  movbz r12,RL2
0c9836  mov r14,r12
0c9838  shl r14,#0x2
0c983a  sub r14,r12
0c983c  shl r14,#0x1
0c983e  movb RL1,[r14+#0xe246]
0c9842  bset r1.0x7
0c9844  jmpr cc_UC,0x0c9856
0c9846  LAB_0c9846: movbz r12,RL2
0c9848  mov r14,r12
0c984a  shl r14,#0x2
0c984c  sub r14,r12
0c984e  shl r14,#0x1
0c9850  movb RL1,[r14+#0xe246]
0c9854  bclr r1.0x7
0c9856  LAB_0c9856: bset r1.0x5
0c9858  movb [r13],RL1
0c985a  LAB_0c985a: mov r6,[r0+]
0c985c  mov r7,[r0+]
0c985e  ret
*/
