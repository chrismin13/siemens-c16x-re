// obd_fault_get_status @ 0b743c  (36 bytes)

/* entry +4 status of fault id, or 0 */

undefined1 obd_fault_get_status(undefined1 param_1)

{
  byte bVar1;
  undefined1 uVar2;
  
  bVar1 = obd_fault_find_slot(param_1);
  if (bVar1 < v_flt_count) {
    uVar2 = (&DAT_00d1fe)[(uint3)bVar1 * 0x20];
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


/* ---- disassembly ----
0b743c  mov [-r0],r6
0b743e  mov r1,r12
0b7440  movbz r12,RL1
0b7442  calls 0x0b7412
0b7446  movb RL6,RL4
0b7448  cmpb RL6,0xc81a
0b744c  jmpr cc_NC,0x0b7458
0b744e  movbz r6,RL6
0b7450  shl r6,#0x5
0b7452  movb RL4,[r6+#0xd1fe]
0b7456  jmpr cc_UC,0x0b745c
0b7458  LAB_0b7458: movb RL4,0xff1c
0b745c  LAB_0b745c: mov r6,[r0+]
0b745e  rets
*/
