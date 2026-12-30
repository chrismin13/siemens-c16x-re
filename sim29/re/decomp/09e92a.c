// alt_temp_boot_init @ 09e92a  (64 bytes)

/* Boot init (0dd90c) for ambient/battery thermal model: loads 0xE438/A/C from NVM battery temp
   0xC296, initializes 0xE446 from IAT 0xE311, refreshes 0xE02F via 09eeae */

void alt_temp_boot_init(void)

{
  short sVar1;
  undefined2 uVar2;
  byte bVar3;
  
  bVar3 = v_iat;
  sVar1 = (ushort)bVar3 * 0xc1 + 0x1f2;
  DAT_00e446 = sVar1;
  uVar2 = v_nvm_batt_temp_u16;
  DAT_00e43a = uVar2;
  DAT_00e43e = sVar1;
  uVar2 = DAT_00e446;
  DAT_00e440 = uVar2;
  uVar2 = v_nvm_batt_temp_u16;
  DAT_00e43c = uVar2;
  uVar2 = v_nvm_batt_temp_u16;
  DAT_00e438 = uVar2;
  amb_temp_u16_to_u8();
  return;
}


/* ---- disassembly ----
09e92a  movbz r4,0xe311
09e92e  mov r5,#0xc1
09e932  mul r4,r5
09e934  mov r4,0xfe0e
09e938  add r4,#0x1f2
09e93c  mov 0xe446,r4
09e940  mov r2,0xc296
09e944  mov 0xe43a,r2
09e948  mov 0xe43e,r4
09e94c  mov r3,0xe446
09e950  mov 0xe440,r3
09e954  mov r1,0xc296
09e958  mov 0xe43c,r1
09e95c  mov r2,0xc296
09e960  mov 0xe438,r2
09e964  calls 0x09eeae
09e968  rets
*/
