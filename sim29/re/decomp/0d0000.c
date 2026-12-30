// sens_pedal_kl15_init @ 0d0000  (8 bytes)

/* KL15 init (0ddb62): clears brake-override ramp flags 0xFD60.3..5 */

void sens_pedal_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_pedal_flags_a;
  v_pedal_flags_a = uVar1 & 0xfff7;
  uVar1 = v_pedal_flags_a;
  v_pedal_flags_a = uVar1 & 0xffef;
  uVar1 = v_pedal_flags_a;
  v_pedal_flags_a = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
0d0000  bclr 0xfd60.0x3
0d0002  bclr 0xfd60.0x4
0d0004  bclr 0xfd60.0x5
0d0006  rets
*/
