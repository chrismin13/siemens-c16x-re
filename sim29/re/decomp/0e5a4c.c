// can_decode_id @ 0e5a4c  (90 bytes)

/* Decode C167 CAN UAR (R12), LAR (R13), MCFG (R14) into 11-bit standard or 29-bit extended CAN ID
   in R4:R5 (exact match to S75 can_decode_id) */

undefined4 can_decode_id(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  short sVar2;
  
  uVar1 = (param_1 & 0xff) << 3 | param_1 >> 0xd;
  sVar2 = 0;
  if ((param_3 & 4) != 0) {
    sVar2 = uVar1 << 2;
    uVar1 = ((param_1 & 0x1f00) >> 8) << 0xd | (param_2 & 0xff) << 5 | param_2 >> 0xb;
  }
  return CONCAT22(sVar2,uVar1);
}


/* ---- disassembly ----
0e5a4c  mov [-r0],r9
0e5a4e  mov [-r0],r8
0e5a50  mov r4,#0xff
0e5a54  and r4,r12
0e5a56  shl r4,#0x3
0e5a58  mov r5,#0xe000
0e5a5c  and r5,r12
0e5a5e  shr r5,#0xd
0e5a60  or r4,r5
0e5a62  mov r5,#0x0
0e5a64  mov r8,r4
0e5a66  mov r9,r5
0e5a68  mov r4,#0x4
0e5a6a  and r4,r14
0e5a6c  cmp r4,#0x0
0e5a6e  jmpr cc_EQ,0x0e5a9c
0e5a70  mov r9,r8
0e5a72  shl r9,#0x2
0e5a74  mov r8,0xff1c
0e5a78  mov r4,#0x1f00
0e5a7c  and r4,r12
0e5a7e  shr r4,#0x8
0e5a80  shl r4,#0xd
0e5a82  mov r5,#0xff
0e5a86  and r5,r13
0e5a88  shl r5,#0x5
0e5a8a  or r4,r5
0e5a8c  mov r5,#0xf800
0e5a90  and r5,r13
0e5a92  shr r5,#0xb
0e5a94  or r4,r5
0e5a96  mov r5,#0x0
0e5a98  or r8,r4
0e5a9a  or r9,r5
0e5a9c  LAB_0e5a9c: mov r4,r8
0e5a9e  mov r5,r9
0e5aa0  mov r8,[r0+]
0e5aa2  mov r9,[r0+]
0e5aa4  rets
*/
