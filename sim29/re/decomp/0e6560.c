// nvm_blk0_default_init @ 0e6560  (1 bytes)

/* GAP function (init callback for EEPROM block 0 at 0x909AE): initializes 20-byte EEPROM block 0
   RAM at 0xD7D0 on corrupt/virgin EEPROM */

undefined2 nvm_blk0_default_init(void)

{
  ushort uVar1;
  undefined2 in_r5;
  
  uVar1 = DAT_00fdf8;
  if (((uVar1 & 0x200) != 0) &&
     (in_r5 = uRam0f0218, *(char *)((uint3)(uRam0f0216 & 0x3fff) + 0xf0000) != 'j')) {
    uVar1 = DAT_00fd0a;
    DAT_00fd0a = uVar1 | 0x100;
    return uRam0f0218;
  }
  uVar1 = DAT_00fd0a;
  DAT_00fd0a = uVar1 | 0x200;
  return in_r5;
}


/* ---- disassembly ----
*/
