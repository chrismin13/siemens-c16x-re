// sys_qovf_cnt_100ms @ 0ac5ba  (78 bytes)

/* 100 ms sensor task (0x26): when 0xF2263!=0, increments saturating counter 0xC2C4 on Q1/Q2/Q3
   queue overflow flags 0xFD96.6..8 */

void sys_qovf_cnt_100ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  if (DAT_0f2263 != '\0') {
    uVar1 = DAT_00fd96;
    if ((uVar1 & 0x40) != 0) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 & 0xffbf;
      uVar2 = DAT_00c2c4;
      uVar2 = lib_add_sat_u16(uVar2,1);
      DAT_00c2c4 = uVar2;
    }
    uVar1 = DAT_00fd96;
    if ((uVar1 & 0x80) != 0) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 & 0xff7f;
      uVar2 = DAT_00c2c4;
      uVar2 = lib_add_sat_u16(uVar2,1);
      DAT_00c2c4 = uVar2;
    }
    uVar1 = DAT_00fd96;
    if ((uVar1 & 0x100) != 0) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 & 0xfeff;
      if (DAT_0f22a2 != '\0') {
        uVar2 = DAT_00c2c4;
        uVar2 = lib_add_sat_u16(uVar2,1);
        DAT_00c2c4 = uVar2;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0ac5ba  movb RL4,0x2263
0ac5be  cmpb RL4,#0x0
0ac5c0  jmpr cc_EQ,0x0ac606
0ac5c2  jnb 0xfd96.0x6,0x0ac5d6
0ac5c6  bclr 0xfd96.0x6
0ac5c8  mov r12,0xc2c4
0ac5cc  mov r13,#0x1
0ac5ce  calls 0x09854e
0ac5d2  mov 0xc2c4,r4
0ac5d6  LAB_0ac5d6: jnb 0xfd96.0x7,0x0ac5ea
0ac5da  bclr 0xfd96.0x7
0ac5dc  mov r12,0xc2c4
0ac5e0  mov r13,#0x1
0ac5e2  calls 0x09854e
0ac5e6  mov 0xc2c4,r4
0ac5ea  LAB_0ac5ea: jnb 0xfd96.0x8,0x0ac606
0ac5ee  bclr 0xfd96.0x8
0ac5f0  movb RL4,0x22a2
0ac5f4  cmpb RL4,#0x0
0ac5f6  jmpr cc_EQ,0x0ac606
0ac5f8  mov r12,0xc2c4
0ac5fc  mov r13,#0x1
0ac5fe  calls 0x09854e
0ac602  mov 0xc2c4,r4
0ac606  LAB_0ac606: rets
*/
