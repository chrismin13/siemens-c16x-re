// sens_pedal_kickdn_kl15_init @ 0d03ce  (6 bytes)

/* KL15 init (0ddb62): clears AT kickdown flags 0xFD60.6/.7 */

void sens_pedal_kickdn_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_pedal_flags_a;
  v_pedal_flags_a = uVar1 & 0xffbf;
  uVar1 = v_pedal_flags_a;
  v_pedal_flags_a = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0d03ce  bclr 0xfd60.0x6
0d03d0  bclr 0xfd60.0x7
0d03d2  rets
*/
