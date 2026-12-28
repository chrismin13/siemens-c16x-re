// can_hw_stop @ 09979a  (20 bytes)

/* CAN1 (0xEF00): XP0IC.IE off, CSR.INIT=1 (offline), F7EE=0 (last function of the CAN1 driver
   module) */

void can_hw_stop(void)

{
  CC7IC = CC7IC & 0xffbf;
  DAT_072f00 = DAT_072f00 | 1;
  DAT_00f7ee = 0;
  return;
}


/* ---- disassembly ----
09979a  extr #0x1
09979c  bclr 0xff86.0x6
09979e  mov r12,#0xef00
0997a2  mov r13,[r12]
0997a4  bset r13.0x0
0997a6  mov [r12],r13
0997a8  movb 0xf7ee,0xff1c
0997ac  rets
*/
