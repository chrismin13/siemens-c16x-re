// can_arb_to_id @ 0997d6  (76 bytes)

/* Turns the arbitration registers of a CAN1 message object back into the CAN identifier (R12/R13 =
   register words, result R4/R5): 11-bit = (low byte x 8) or (upper three bits), 0997d6. Used by
   ISO-TP to see whose frame arrived (09882e). There is also a 29-bit branch (R14 bit 2), every
   message of this ECU has 11 bits. CORRECTS can_id_to_arb: the direction is register to identifier
    */

undefined4 can_arb_to_id(ushort param_1,ushort param_2,ushort param_3)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = (param_1 & 0xff) << 3 | param_1 >> 0xd;
  sVar1 = 0;
  if ((param_3 & 4) != 0) {
    sVar1 = uVar2 << 2;
    uVar2 = ((param_1 & 0x1f00) >> 8) << 0xd | (param_2 & 0xff) << 5 | param_2 >> 0xb;
  }
  return CONCAT22(sVar1,uVar2);
}


/* ---- disassembly ----
0997d6  mov [-r0],r8
0997d8  mov r1,r12
0997da  and r1,#0xff
0997de  shl r1,#0x3
0997e0  mov r2,r12
0997e2  and r2,#0xe000
0997e6  shr r2,#0xd
0997e8  or r1,r2
0997ea  mov r15,r1
0997ec  mov r8,#0x0
0997ee  jnb r14.0x2,0x09981a
0997f2  mov r8,r15
0997f4  shl r8,#0x2
0997f6  mov r15,0xff1c
0997fa  and r12,#0x1f00
0997fe  shr r12,#0x8
099800  shl r12,#0xd
099802  mov r14,r13
099804  and r14,#0xff
099808  shl r14,#0x5
09980a  or r12,r14
09980c  and r13,#0xf800
099810  shr r13,#0xb
099812  or r12,r13
099814  mov r13,#0x0
099816  or r15,r12
099818  or r8,r13
09981a  LAB_09981a: mov r4,r15
09981c  mov r5,r8
09981e  mov r8,[r0+]
099820  rets
*/
