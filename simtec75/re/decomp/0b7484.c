// obd_fault_get_entry_ptr @ 0b7484  (38 bytes)

/* &entry[+6] (debounce counter) of fault id, or 0xFF1C (verified) */

short obd_fault_get_entry_ptr(undefined1 param_1)

{
  byte bVar1;
  short sVar2;
  
  bVar1 = obd_fault_find_slot(param_1);
  if (bVar1 < v_flt_count) {
    sVar2 = (ushort)bVar1 * 0x20 + -0x2e00;
  }
  else {
    sVar2 = -0xe4;
  }
  return sVar2;
}


/* ---- disassembly ----
0b7484  mov [-r0],r6
0b7486  mov r1,r12
0b7488  movbz r12,RL1
0b748a  calls 0x0b7412
0b748e  movb RL6,RL4
0b7490  cmpb RL6,0xc81a
0b7494  jmpr cc_NC,0x0b74a2
0b7496  mov r4,#0xd200
0b749a  movbz r6,RL6
0b749c  shl r6,#0x5
0b749e  add r4,r6
0b74a0  jmpr cc_UC,0x0b74a6
0b74a2  LAB_0b74a2: mov r4,#0xff1c
0b74a6  LAB_0b74a6: mov r6,[r0+]
0b74a8  rets
*/
