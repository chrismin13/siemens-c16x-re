// thr_safety_pin_kl15_init @ 0cced2  (18 bytes)

/* KL15 init (0ddb62): enables safety pin (0e6fb6), sets 0xFD92.14/0xFD5A.8, clears
   0xFDAA.15/0xFDCA.4/0xFD5A.7/.9 */

void thr_safety_pin_kl15_init(void)

{
  ushort uVar1;
  
  io_safety_pin_enable();
  uVar1 = DAT_00fd92;
  DAT_00fd92 = uVar1 | 0x4000;
  uVar1 = v_mon_state_flags;
  v_mon_state_flags = uVar1 | 0x100;
  uVar1 = DAT_00fdaa;
  DAT_00fdaa = uVar1 & 0x7fff;
  uVar1 = Ram00fdca;
  Ram00fdca = uVar1 & 0xffef;
  uVar1 = v_mon_state_flags;
  v_mon_state_flags = uVar1 & 0xfdff;
  uVar1 = v_mon_state_flags;
  v_mon_state_flags = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0cced2  calls 0x0e6fb6
0cced6  bset 0xfd92.0xe
0cced8  bset 0xfd5a.0x8
0cceda  bclr 0xfdaa.0xf
0ccedc  bclr 0xfdca.0x4
0ccede  bclr 0xfd5a.0x9
0ccee0  bclr 0xfd5a.0x7
0ccee2  rets
*/
