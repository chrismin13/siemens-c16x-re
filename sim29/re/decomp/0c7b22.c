// lam_o2_up_exh_delay_100ms @ 0c7b22  (30 bytes)

/* 100 ms Q3 (0d2a86): looks up exhaust gas transport delay 0xE253 from 8x8 map 0x9341E (0xFC8F2,
   RPM x air charge) */

void lam_o2_up_exh_delay_100ms(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar2 = v_eng_state_flags;
  if (((uVar2 & 0x100) == 0) && (uVar2 = v_eng_state_flags, (uVar2 & 0x8000) != 0)) {
    uVar3 = v_rpm_u8;
    uVar1 = v_air_charge;
    uVar3 = lib_map2d_u8_x8y16(0x741e,uVar3,uVar1);
    DAT_00e253 = uVar3;
  }
  return;
}


/* ---- disassembly ----
0c7b22  jb 0xfd30.0x8,0x0c7b3e
0c7b26  jnb 0xfd30.0xf,0x0c7b3e
0c7b2a  mov r12,#0x741e
0c7b2e  movbz r13,0xe2c0
0c7b32  mov r14,0xd046
0c7b36  calls 0x097a54
0c7b3a  movb 0xe253,RL4
0c7b3e  LAB_0c7b3e: rets
*/
