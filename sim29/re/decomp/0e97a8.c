// nvm_eeprom_verify_task @ 0e97a8  (8 bytes)

/* Task 0x01 (Q3, every 60 s): calls nvm_eeprom_sm_event(8) 0e97ba to trigger background EEPROM CRC
   verification */

void nvm_eeprom_verify_task(void)

{
  nvm_eeprom_sm_event(8);
  return;
}


/* ---- disassembly ----
0e97a8  mov r12,#0x8
0e97aa  calls 0x0e97ba
0e97ae  rets
*/
