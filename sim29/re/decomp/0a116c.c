// kwp_sec_boot_init @ 0a116c  (66 bytes)

/* Boot init (0dd90c) for KWP2000 $27 SecurityAccess lockout: if invalid-key marker 0xD52E or EEPROM
   0x003EC0 != 0xFF, sets lockout 0xFD06.15 and 10 s timer 0xF830=10 */

void kwp_sec_boot_init(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 auStack_2 [2];
  
  cVar1 = v_kwp_sec_lock_ram;
  if (cVar1 == -1) {
    if (DAT_003ec0 != -1) {
      nvm_eeprom_write_field(0xd52e,auStack_2,1);
      uVar2 = v_kwp_flags;
      v_kwp_flags = uVar2 | 0x8000;
      DAT_00f830 = 10;
    }
  }
  else {
    uVar2 = v_kwp_flags;
    v_kwp_flags = uVar2 | 0x8000;
    DAT_00f830 = 10;
  }
  return;
}


/* ---- disassembly ----
0a116c  sub r0,#0x2
0a116e  movb RL4,0xd52e
0a1172  cmpb RL4,#0xff
0a1176  jmpr cc_EQ,0x0a1182
0a1178  bset 0xfd06.0xf
0a117a  mov r4,#0xa
0a117c  mov 0xf830,r4
0a1180  jmpr cc_UC,0x0a11aa
0a1182  LAB_0a1182: extp 0x0, #0x1
0a1186  movb RL4,0x3ec0
0a118a  cmpb RL4,#0xff
0a118e  jmpr cc_EQ,0x0a11aa
0a1190  movb RL5,#0xa5
0a1194  movb [r0],RL5
0a1196  mov r12,#0xd52e
0a119a  mov r13,r0
0a119c  mov r14,#0x1
0a119e  calls 0x09aad2
0a11a2  bset 0xfd06.0xf
0a11a4  mov r4,#0xa
0a11a6  mov 0xf830,r4
0a11aa  LAB_0a11aa: add r0,#0x2
0a11ac  rets
*/
