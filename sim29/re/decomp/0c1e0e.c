// knk_load_enable_chk @ 0c1e0e  (26 bytes)

/* Compares load 0xE254 against 1D RPM threshold map 0x71E0 (0xF59CC) -> sets/clears knock-enable
   flag 0xFD46.13 */

void knk_load_enable_chk(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  byte bVar4;
  
  uVar2 = v_rpm_u8;
  bVar4 = lib_step1d_u8_x8(0x71e0,uVar2);
  bVar1 = v_air_load_u8;
  if (bVar1 <= bVar4) {
    uVar3 = v_knk_flags_a;
    v_knk_flags_a = uVar3 & 0xdfff;
    return;
  }
  uVar3 = v_knk_flags_a;
  v_knk_flags_a = uVar3 | 0x2000;
  return;
}


/* ---- disassembly ----
0c1e0e  mov r12,#0x71e0
0c1e12  movbz r13,0xe2c0
0c1e16  calls 0x09836c
0c1e1a  cmpb RL4,0xe254
0c1e1e  jmpr cc_NC,0x0c1e24
0c1e20  bset 0xfd46.0xd
0c1e22  ret
0c1e24  LAB_0c1e24: bclr 0xfd46.0xd
0c1e26  ret
*/
