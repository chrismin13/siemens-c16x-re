// obd_fault_get_symptom @ 0b7460  (36 bytes)

/* entry +2 symptom of fault id, 0 if not stored (verified) */

undefined1 obd_fault_get_symptom(undefined1 param_1)

{
  byte bVar1;
  undefined1 uVar2;
  
  bVar1 = obd_fault_find_slot(param_1);
  if (bVar1 < v_flt_count) {
    uVar2 = *(undefined1 *)(&DAT_00d1fc + (uint3)bVar1 * 0x10);
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


/* ---- disassembly ----
0b7460  mov [-r0],r6
0b7462  mov r1,r12
0b7464  movbz r12,RL1
0b7466  calls 0x0b7412
0b746a  movb RL6,RL4
0b746c  cmpb RL6,0xc81a
0b7470  jmpr cc_NC,0x0b747c
0b7472  movbz r6,RL6
0b7474  shl r6,#0x5
0b7476  movb RL4,[r6+#0xd1fc]
0b747a  jmpr cc_UC,0x0b7480
0b747c  LAB_0b747c: movb RL4,0xff1c
0b7480  LAB_0b7480: mov r6,[r0+]
0b7482  rets
*/
