// nvm_eeprom_write_task @ 0e976a  (6 bytes)

/* Task 0x00 (Q3, queued by 0e96fe during 10 ms EEPROM write-cycle wait): invokes nvm_eeprom_task
   0e8e9e */

void nvm_eeprom_write_task(void)

{
  nvm_eeprom_task();
  return;
}


/* ---- disassembly ----
0e976a  calls 0x0e8e9e
0e976e  rets
*/
