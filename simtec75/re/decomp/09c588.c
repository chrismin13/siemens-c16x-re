// ccp_crm_build @ 09c588  (104 bytes)

/* Builds the 8-byte answer of the CCP measuring protocol at 0xF9E4 (copy of 0xF9DA..0xF9E1) plus
   length and object 5, as a request 0x26 at 0xFB60; the caller 09c15c hands it to the CAN2 driver
    */

void ccp_crm_build(void)

{
  DAT_00fb60 = 0x26;
  DAT_00fb62 = 5;
  DAT_00fb64 = 0xf9e4;
  DAT_00f9e4 = 0;
  DAT_00f9e6 = 1;
  DAT_00f9e7 = v_ccp_crm;
  DAT_00f9e8 = DAT_00f9db;
  DAT_00f9e9 = DAT_00f9dc;
  DAT_00f9ea = DAT_00f9dd;
  DAT_00f9eb = DAT_00f9de;
  DAT_00f9ec = DAT_00f9df;
  DAT_00f9ed = DAT_00f9e0;
  DAT_00f9ee = DAT_00f9e1;
  DAT_00f9ef = 5;
  return;
}


/* ---- disassembly ----
09c588  movb RL1,#0x26
09c58c  movb 0xfb60,RL1
09c590  movb RL2,#0x5
09c592  movb 0xfb62,RL2
09c596  mov r12,#0xf9e4
09c59a  mov 0xfb64,r12
09c59e  mov r13,#0x0
09c5a0  mov 0xf9e4,r13
09c5a4  movb RL3,#0x1
09c5a6  movb 0xf9e6,RL3
09c5aa  movb RL4,0xf9da
09c5ae  movb 0xf9e7,RL4
09c5b2  movb RL5,0xf9db
09c5b6  movb 0xf9e8,RL5
09c5ba  movb RL1,0xf9dc
09c5be  movb 0xf9e9,RL1
09c5c2  movb RL1,0xf9dd
09c5c6  movb 0xf9ea,RL1
09c5ca  movb RL1,0xf9de
09c5ce  movb 0xf9eb,RL1
09c5d2  movb RL1,0xf9df
09c5d6  movb 0xf9ec,RL1
09c5da  movb RL1,0xf9e0
09c5de  movb 0xf9ed,RL1
09c5e2  movb RL1,0xf9e1
09c5e6  movb 0xf9ee,RL1
09c5ea  movb 0xf9ef,RL2
09c5ee  rets
*/
