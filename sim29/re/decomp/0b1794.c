// obd_dtc_trip_arm_all @ 0b1794  (32 bytes)

/* Set bit 6 on all 127 DTC status words (0x9231C[0..0x7E]) at driving-cycle / init boundary */

void obd_dtc_trip_arm_all(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  do {
    uVar1 = *(ushort *)((uint3)(uVar2 * 10) + 0x9231c);
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xffbf | 0x40;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x7f);
  return;
}


/* ---- disassembly ----
0b1794  mov r12,#0x0
0b1796  LAB_0b1796: mov r4,r12
0b1798  shl r4,#0x2
0b179a  add r4,r12
0b179c  shl r4,#0x1
0b179e  mov r5,[r4+#0x631c]
0b17a2  mov r4,[r5]
0b17a4  bfldl r4,#0x40,#0x40
0b17a8  mov [r5],r4
0b17aa  add r12,#0x1
0b17ac  cmp r12,#0x7f
0b17b0  jmpr cc_C,0x0b1796
0b17b2  rets
*/
