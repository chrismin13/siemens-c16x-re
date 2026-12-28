// can_hw_start @ 099584  (14 bytes)

/* CAN1 controller on: sets the hardware up (can_hw_init 099592), then interrupt register XP0IC =
   0x0A (level 2, group 2) and enable (099584). Only caller: code 0x28 of can_drv_process 098d9a */

void can_hw_start(void)

{
  can_hw_init();
  XP0IC = 10;
  CC7IC = CC7IC | 0x40;
  return;
}


/* ---- disassembly ----
099584  calls 0x099592
099588  extr #0x2
09958a  mov 0xf186,#0xa
09958e  bset 0xff86.0x6
099590  rets
*/
