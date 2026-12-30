// nvm_eeprom_set_notify @ 0e97b0  (10 bytes)

/* Sets completion-notify flag 0xFD90.1 and target block copy index 0xE3BD=R12 for EEPROM write
   completion callback (0x909D2) */

void nvm_eeprom_set_notify(undefined1 param_1)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd90;
  DAT_00fd90 = uVar1 | 2;
  DAT_00e3bd = param_1;
  return;
}


/* ---- disassembly ----
0e97b0  bset 0xfd90.0x1
0e97b2  mov r4,r12
0e97b4  movb 0xe3bd,RL4
0e97b8  rets
*/
