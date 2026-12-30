// air_pi_int_filter @ 0c8824  (32 bytes)

/* 10 ms (0c8d38): PT1-filters area PI integral 0xD080 -> 0xD082 (cal 0xF18C9) */

void air_pi_int_filter(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  uVar2 = v_air_pi_int;
  DAT_00d09a = uVar2;
  uVar1 = v_air_pi_int_filt;
  uVar2 = v_air_pi_int;
  uVar2 = lib_lerp_s16(uVar1,uVar2,(ushort)DAT_0f18c9 << 8);
  v_air_pi_int_filt = uVar2;
  return;
}


/* ---- disassembly ----
0c8824  mov r4,0xd080
0c8828  mov 0xd09a,r4
0c882c  mov r12,0xd082
0c8830  mov r13,0xd080
0c8834  movbz r14,0x18c9
0c8838  shl r14,#0x8
0c883a  calls 0x0985e2
0c883e  mov 0xd082,r4
0c8842  rets
*/
