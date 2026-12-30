// can_hw_start @ 0e57b0  (16 bytes)

/* CAN1 HW start: calls can_hw_init 0e57c0, sets ESFR XP0IC (0xF186) = 0x47 (ILVL 1, GLVL 3, IE=1)
   (S75 099584) */

void can_hw_start(void)

{
  ushort uVar1;
  
  can_hw_init();
  CC7IC = 7;
  uVar1 = CC7IC;
  CC7IC = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0e57b0  calls 0x0e57c0
0e57b4  extr #0x1
0e57b6  mov 0xff86,#0x7
0e57ba  extr #0x1
0e57bc  bset 0xff86.0x6
0e57be  rets
*/
