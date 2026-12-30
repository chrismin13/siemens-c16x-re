// can2_hw_start @ 0e3530  (18 bytes)

/* CAN2 HW start: calls can2_hw_init 0e3542, clears 0xFDA8.13, enables ESFR XP1IC (0xF18E) = 0x4C
   (ILVL 3, GLVL 0, IE=1) */

void can2_hw_start(void)

{
  ushort uVar1;
  
  can2_hw_init();
  uVar1 = DAT_00fda8;
  DAT_00fda8 = uVar1 & 0xdfff;
  CC11IC = 0xc;
  uVar1 = CC11IC;
  CC11IC = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0e3530  calls 0x0e3542
0e3534  bclr 0xfda8.0xd
0e3536  extr #0x1
0e3538  mov 0xff8e,#0xc
0e353c  extr #0x1
0e353e  bset 0xff8e.0x6
0e3540  rets
*/
