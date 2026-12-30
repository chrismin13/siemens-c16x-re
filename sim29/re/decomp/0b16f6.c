// obd_dtc_trip_clr_all @ 0b16f6  (158 bytes)

/* Scan all 127 DTC descriptors (0x9231C[0..0x7E]) and clear bit 6 when permitted and !0xFD38.1 */

void obd_dtc_trip_clr_all(void)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  ushort local_8;
  
  uVar3 = v_ign_flags_a;
  if ((uVar3 & 2) == 0) {
    uVar3 = 0;
    do {
      local_8 = *(ushort *)
                 ((uint3)(*(ushort *)((uint3)(uVar3 * 10 + 0x631c & 0x3fff) + 0xf0000) & 0x3fff) +
                 0xf0000);
      if (((local_8 & 0x40) != 0) && ((local_8 & 0x20) != 0)) {
        if ((local_8 & 0x80) == 0) {
          if ((local_8 & 0x100) == 0) {
            local_8 = local_8 & 0xffbf;
          }
        }
        else {
          bVar2 = obd_slot_find_by_id(uVar3);
          uVar1 = *(ushort *)((uint3)((ushort)bVar2 * 10 + 0xc3ee & 0x3fff) + 0xf0000);
          if ((uVar1 & 0x800) == 0) {
            local_8 = local_8 & 0xffbf;
          }
          else if ((uVar1 & 0x80) != 0) {
            local_8 = local_8 & 0xffbf;
          }
        }
        *(ushort *)((uint3)(*(ushort *)((uint3)(uVar3 * 10) + 0x9231c) & 0x3fff) + 0xf0000) =
             local_8;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x7f);
  }
  return;
}


/* ---- disassembly ----
0b16f6  mov [-r0],r9
0b16f8  mov [-r0],r6
0b16fa  sub r0,#0x4
0b16fc  jb 0xfd38.0x1,0x0b178c
0b1700  mov r9,#0x0
0b1702  LAB_0b1702: mov r4,#0x631c
0b1706  mov r5,r9
0b1708  shl r5,#0x2
0b170a  add r5,r9
0b170c  shl r5,#0x1
0b170e  add r4,r5
0b1710  mov r5,[r4]
0b1712  mov [r0],[r5]
0b1714  mov r4,[r0]
0b1716  jnb r4.0x6,0x0b1784
0b171a  mov r2,[r0]
0b171c  jnb r2.0x5,0x0b1784
0b1720  mov r3,[r0]
0b1722  jnb r3.0x7,0x0b1768
0b1726  mov r12,r9
0b1728  calls 0x0b04e2
0b172c  movb RL6,RL4
0b172e  mov r4,#0xc3ee
0b1732  movbz r5,RL6
0b1734  mov r2,r5
0b1736  shl r2,#0x2
0b1738  add r2,r5
0b173a  shl r2,#0x1
0b173c  add r4,r2
0b173e  mov r5,[r4]
0b1740  mov [r0+#0x2],r5
0b1744  mov r4,[r0+#0x2]
0b1748  jnb r4.0xb,0x0b175e
0b174c  mov r2,[r0+#0x2]
0b1750  jnb r2.0x7,0x0b1776
0b1754  mov r3,[r0]
0b1756  and r3,#0xffbf
0b175a  mov [r0],r3
0b175c  jmpr cc_UC,0x0b1776
0b175e  LAB_0b175e: mov r4,[r0]
0b1760  and r4,#0xffbf
0b1764  mov [r0],r4
0b1766  jmpr cc_UC,0x0b1776
0b1768  LAB_0b1768: mov r4,[r0]
0b176a  jb r4.0x8,0x0b1776
0b176e  mov r5,[r0]
0b1770  and r5,#0xffbf
0b1774  mov [r0],r5
0b1776  LAB_0b1776: mov r4,r9
0b1778  shl r4,#0x2
0b177a  add r4,r9
0b177c  shl r4,#0x1
0b177e  mov r5,[r4+#0x631c]
0b1782  mov [r5],[r0]
0b1784  LAB_0b1784: add r9,#0x1
0b1786  cmp r9,#0x7f
0b178a  jmpr cc_C,0x0b1702
0b178c  LAB_0b178c: add r0,#0x4
0b178e  mov r6,[r0+]
0b1790  mov r9,[r0+]
0b1792  rets
*/
