// nvm_diag_check_wrap @ 0cdb80  (16 bytes)

/* Called by 0cd912/0cdac4: calls diag_runtime_check_wrap (09f35e) and returns status in PSW.USR0 */

void nvm_diag_check_wrap(void)

{
  ushort uVar1;
  
  diag_runtime_check_wrap();
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0cdb80  calls 0x09f35e
0cdb84  jnb 0xff10.0x6,0x0cdb8c
0cdb88  bset 0xff10.0x6
0cdb8a  rets
0cdb8c  LAB_0cdb8c: bclr 0xff10.0x6
0cdb8e  rets
*/
