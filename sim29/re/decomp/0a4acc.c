// ccp_task_07_crk_daq @ 0a4acc  (28 bytes)

/* Task 0x07 (crank-sync CCP DAQ): sends DAQ list 0xE2C3 via 0a4a26; if incomplete sets pending bit
   0x8000>>list in DPP2 0xB84E */

void ccp_task_07_crk_daq(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  
  uVar1 = DAT_00e2c3;
  cVar3 = ccp_daq_list_send(uVar1);
  if (cVar3 == '\0') {
    bVar2 = DAT_00e2c3;
    DAT_0ff84e = DAT_0ff84e | 0x8000U >> (ushort)bVar2;
  }
  return;
}


/* ---- disassembly ----
0a4acc  movbz r12,0xe2c3
0a4ad0  calls 0x0a4a26
0a4ad4  cmpb RL4,#0x0
0a4ad6  jmpr cc_NE,0x0a4ae6
0a4ad8  movbz r4,0xe2c3
0a4adc  mov r5,#0x8000
0a4ae0  shr r5,r4
0a4ae2  or 0xb84e,r5
0a4ae6  LAB_0a4ae6: rets
*/
