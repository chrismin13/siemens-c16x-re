// obd_simcond_mil_sync @ 0b17cc  (96 bytes)

/* Sync MIL-active bit (0xC3EE[idx].11) into 10-byte similar-conditions record R12 (+7 bit 3) and
   reload heal counter 0xF191B for DTC R13 */

void obd_simcond_mil_sync(short param_1,short param_2)

{
  byte bVar1;
  
  if ((*(ushort *)((uint3)(*(ushort *)((uint3)(ushort)(param_2 * 10) + 0x9231c) & 0x3fff) + 0xf0000)
      & 0x80) != 0) {
    bVar1 = obd_slot_find_by_id(param_2);
    if ((*(ushort *)((int3)&DAT_00c3ee + (uint3)((ushort)bVar1 * 10)) & 0x800) == 0) {
      *(byte *)((uint3)(param_1 + 7U & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(param_1 + 7U & 0x3fff) + 0xf0000) & 0xf7;
    }
    else {
      *(byte *)((uint3)(param_1 + 7U & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(param_1 + 7U & 0x3fff) + 0xf0000) | 8;
      *(undefined1 *)((uint3)(param_1 + 6U & 0x3fff) + 0xf0000) = DAT_0f191b;
    }
  }
  return;
}


/* ---- disassembly ----
0b17cc  mov [-r0],r9
0b17ce  mov [-r0],r8
0b17d0  mov [-r0],r6
0b17d2  mov r8,r13
0b17d4  mov r9,r12
0b17d6  mov r4,r8
0b17d8  shl r4,#0x2
0b17da  add r4,r8
0b17dc  shl r4,#0x1
0b17de  mov r5,[r4+#0x631c]
0b17e2  mov r4,[r5]
0b17e4  jnb r4.0x7,0x0b1824
0b17e8  mov r12,r8
0b17ea  calls 0x0b04e2
0b17ee  movb RL6,RL4
0b17f0  movbz r4,RL6
0b17f2  mov r5,r4
0b17f4  shl r5,#0x2
0b17f6  add r5,r4
0b17f8  shl r5,#0x1
0b17fa  mov r4,[r5+#0xc3ee]
0b17fe  jb r4.0xb,0x0b1810
0b1802  mov r4,r9
0b1804  add r4,#0x7
0b1806  movb RL5,[r4]
0b1808  andb RL5,#0xf7
0b180c  movb [r4],RL5
0b180e  jmpr cc_UC,0x0b1824
0b1810  LAB_0b1810: mov r4,r9
0b1812  add r4,#0x7
0b1814  movb RL5,[r4]
0b1816  orb RL5,#0x8
0b181a  movb [r4],RL5
0b181c  movb RL4,0x191b
0b1820  movb [r9+#0x6],RL4
0b1824  LAB_0b1824: mov r6,[r0+]
0b1826  mov r8,[r0+]
0b1828  mov r9,[r0+]
0b182a  rets
*/
