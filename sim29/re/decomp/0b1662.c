// obd_dtc_trip_clr_one @ 0b1662  (148 bytes)

/* Clear bit 6 (pending/trip latch) of single DTC status word at 0x9231C[R12] when OBD active
   (0xFD36.0 && !0xFD38.1) and MIL/eval permits */

void obd_dtc_trip_clr_one(short param_1)

{
  ushort uVar1;
  byte bVar2;
  ushort local_8;
  
  uVar1 = v_obd_dc_mil_flags;
  if ((((uVar1 & 1) != 0) && (uVar1 = v_ign_flags_a, (uVar1 & 2) == 0)) &&
     (local_8 = *(ushort *)
                 ((uint3)(*(ushort *)((uint3)(param_1 * 10 + 0x631cU & 0x3fff) + 0xf0000) & 0x3fff)
                 + 0xf0000), (local_8 & 0x20) != 0)) {
    if ((local_8 & 0x80) == 0) {
      if ((local_8 & 0x100) == 0) {
        local_8 = local_8 & 0xffbf;
      }
    }
    else {
      bVar2 = obd_slot_find_by_id(param_1);
      uVar1 = *(ushort *)((uint3)((ushort)bVar2 * 10 + 0xc3ee & 0x3fff) + 0xf0000);
      if ((uVar1 & 0x800) == 0) {
        local_8 = local_8 & 0xffbf;
      }
      else if ((uVar1 & 0x80) != 0) {
        local_8 = local_8 & 0xffbf;
      }
    }
    *(ushort *)((uint3)(*(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231c) & 0x3fff) + 0xf0000) =
         local_8;
  }
  return;
}


/* ---- disassembly ----
0b1662  mov [-r0],r9
0b1664  mov [-r0],r6
0b1666  sub r0,#0x4
0b1668  mov r9,r12
0b166a  jnb 0xfd36.0x0,0x0b16ee
0b166e  jb 0xfd38.0x1,0x0b16ee
0b1672  mov r4,#0x631c
0b1676  mov r5,r9
0b1678  shl r5,#0x2
0b167a  add r5,r9
0b167c  shl r5,#0x1
0b167e  add r4,r5
0b1680  mov r5,[r4]
0b1682  mov [r0],[r5]
0b1684  mov r4,[r0]
0b1686  jnb r4.0x5,0x0b16ee
0b168a  mov r2,[r0]
0b168c  jnb r2.0x7,0x0b16d2
0b1690  mov r12,r9
0b1692  calls 0x0b04e2
0b1696  movb RL6,RL4
0b1698  mov r4,#0xc3ee
0b169c  movbz r5,RL6
0b169e  mov r2,r5
0b16a0  shl r2,#0x2
0b16a2  add r2,r5
0b16a4  shl r2,#0x1
0b16a6  add r4,r2
0b16a8  mov r5,[r4]
0b16aa  mov [r0+#0x2],r5
0b16ae  mov r4,[r0+#0x2]
0b16b2  jnb r4.0xb,0x0b16c8
0b16b6  mov r2,[r0+#0x2]
0b16ba  jnb r2.0x7,0x0b16e0
0b16be  mov r3,[r0]
0b16c0  and r3,#0xffbf
0b16c4  mov [r0],r3
0b16c6  jmpr cc_UC,0x0b16e0
0b16c8  LAB_0b16c8: mov r4,[r0]
0b16ca  and r4,#0xffbf
0b16ce  mov [r0],r4
0b16d0  jmpr cc_UC,0x0b16e0
0b16d2  LAB_0b16d2: mov r4,[r0]
0b16d4  jb r4.0x8,0x0b16e0
0b16d8  mov r5,[r0]
0b16da  and r5,#0xffbf
0b16de  mov [r0],r5
0b16e0  LAB_0b16e0: mov r4,r9
0b16e2  shl r4,#0x2
0b16e4  add r4,r9
0b16e6  shl r4,#0x1
0b16e8  mov r5,[r4+#0x631c]
0b16ec  mov [r5],[r0]
0b16ee  LAB_0b16ee: add r0,#0x4
0b16f0  mov r6,[r0+]
0b16f2  mov r9,[r0+]
0b16f4  rets
*/
